/* ITLA - Programacion para Mecatronicos
 * Edgar Carrero | 2026-0267 | Miercoles C3 2026 | Proyecto Final
 * 10/12/2026 | https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Ampliacion con asistencia de IA, pendiente de revision.
 */
#include "mqtt.h"
#include <curl/curl.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define BROKER "mqtt://127.0.0.1:18883/"
#define TEMA "tinaco/mensajes"
#define MAX_MENSAJE 200

typedef struct {
    unsigned char datos[2 + sizeof(TEMA) - 1 + MAX_MENSAJE + 1];
    size_t usados;
    int completo;
    int invalido;
} Recepcion;

/** @brief Acumula bytes MQTT y valida un mensaje ASCII terminado en '|'.
 * @param datos Bytes recibidos de libcurl (incluyen longitud y nombre del tema).
 * @param tam Tamano de elemento.
 * @param cantidad Cantidad de elementos.
 * @param usuario Buffer de recepcion.
 * @return Bytes consumidos, o 0 para finalizar la escucha. */
static size_t recibir_mqtt(char *datos, size_t tam, size_t cantidad, void *usuario)
{
    Recepcion *r = usuario;
    const size_t prefijo = 2 + strlen(TEMA);
    if (tam && cantidad > SIZE_MAX / tam) { r->invalido = 1; return 0; }
    size_t n = tam * cantidad;
    if (n > sizeof r->datos - r->usados) { r->invalido = 1; return 0; }
    memcpy(r->datos + r->usados, datos, n);
    r->usados += n;
    if (r->usados < 2) return n;
    size_t longitud = (size_t)r->datos[0] * 256 + r->datos[1];
    if (longitud != strlen(TEMA)) { r->invalido = 1; return 0; }
    if (r->usados < prefijo) return n;
    if (memcmp(r->datos + 2, TEMA, longitud) != 0) { r->invalido = 1; return 0; }
    for (size_t i = prefijo; i < r->usados; ++i) {
        unsigned char c = r->datos[i];
        if (c == '|') {
            // El protocolo de demostracion usa un delimitador de fin explicito.
            if (i == prefijo || i + 1 != r->usados) { r->invalido = 1; return 0; }
            r->datos[i] = '\0';
            r->completo = 1;
            return 0; // Cancelacion voluntaria al recibir el primer mensaje completo.
        }
        if (c < 32 || c > 126) { r->invalido = 1; return 0; }
    }
    return n;
}

/** @brief Configura una transferencia MQTT local y acotada.
 * @param url Direccion MQTT.
 * @param cuerpo JSON para publicar o NULL para suscribirse.
 * @param r Buffer para la suscripcion.
 * @return Codigo de libcurl. */
static CURLcode transferir(const char *url, const char *cuerpo, Recepcion *r)
{
    CURLcode rc = curl_global_init(CURL_GLOBAL_DEFAULT);
    if (rc != CURLE_OK) return rc;
    CURL *curl = curl_easy_init();
    if (!curl) { curl_global_cleanup(); return CURLE_FAILED_INIT; }
    // Cada transferencia tiene su propia conexion y libera sus recursos.
#define OPCION(k,v) do { rc = curl_easy_setopt(curl, k, v); if (rc != CURLE_OK) goto limpiar; } while (0)
    OPCION(CURLOPT_URL, url);
    OPCION(CURLOPT_NOPROXY, "*");
    OPCION(CURLOPT_CONNECTTIMEOUT_MS, 2000L);
    OPCION(CURLOPT_TIMEOUT_MS, cuerpo ? 5000L : 15000L);
    if (cuerpo) {
        OPCION(CURLOPT_POSTFIELDS, cuerpo);
        OPCION(CURLOPT_POSTFIELDSIZE, (long)strlen(cuerpo));
    } else {
        OPCION(CURLOPT_WRITEFUNCTION, recibir_mqtt);
        OPCION(CURLOPT_WRITEDATA, r);
    }
    rc = curl_easy_perform(curl);
limpiar:
#undef OPCION
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return rc;
}

int mqtt_publicar(const Sistema *sistema, int automatico)
{
    char nivel[40], json[256];
    if (sistema->fallo_sensor || !isfinite(sistema->nivel) ||
        sistema->nivel < 0 || sistema->nivel > 100) strcpy(nivel, "null");
    else snprintf(nivel, sizeof nivel, "%.2f", sistema->nivel);
    int n = snprintf(json, sizeof json,
        "{\"nivel\":%s,\"bomba\":%d,\"automatico\":%d,\"fallo_sensor\":%d}",
        nivel, sistema->bomba != 0, automatico != 0, sistema->fallo_sensor != 0);
    if (n < 0 || (size_t)n >= sizeof json) return 1;
    CURLcode rc = transferir(BROKER "tinaco/estado", json, NULL);
    if (rc != CURLE_OK) {
        printf("Error MQTT: %s\n", curl_easy_strerror(rc)); return 1;
    }
    printf("MQTT publicado (QoS 0): %s\n", json);
    return 0;
}

int mqtt_suscribir(void)
{
    Recepcion r = {{0}, 0, 0, 0};
    puts("Escuchando tinaco/mensajes durante un maximo de 15 segundos...");
    fflush(stdout);
    CURLcode rc = transferir(BROKER TEMA, NULL, &r);
    if (r.completo && !r.invalido && rc == CURLE_WRITE_ERROR) {
        printf("Mensaje MQTT recibido: %s\n", (char *)r.datos + 2 + strlen(TEMA));
        return 0;
    }
    if (r.invalido) puts("Mensaje MQTT invalido.");
    else if (rc == CURLE_OPERATION_TIMEDOUT) puts("MQTT: tiempo agotado sin mensaje completo.");
    else printf("MQTT: escucha finalizada sin mensaje completo (%s).\n", curl_easy_strerror(rc));
    return 1;
}
