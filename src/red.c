/* Programacion para Mecatronicos - ITLA
 * Nombre: Edgar Carrero | Matricula: 2026-0267
 * Seccion: Miercoles C3 2026 | Practica: Proyecto Final
 * Fecha: 10/12/2026
 * Link Practica: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Borrador con asistencia de IA; revisar antes de entregar.
 */
#include "red.h"
#include <curl/curl.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#define BASE_URL "http://127.0.0.1:8765"

typedef struct {
    char texto[4096];
    size_t usados;
} Respuesta;

/** @brief Callback que acumula fragmentos de respuesta HTTP.
 * @param datos Bytes recibidos.
 * @param tam Tamano de cada elemento.
 * @param cantidad Numero de elementos.
 * @param usuario Puntero al buffer de respuesta.
 * @return Bytes aceptados, o 0 ante desbordamiento. */
static size_t recibir(char *datos, size_t tam, size_t cantidad, void *usuario)
{
    Respuesta *r = usuario;
    if (tam != 0 && cantidad > SIZE_MAX / tam) return 0;
    size_t bytes = tam * cantidad;
    // Reserva un byte para el terminador de la cadena.
    if (bytes > sizeof r->texto - 1 - r->usados) return 0;
    memcpy(r->texto + r->usados, datos, bytes);
    r->usados += bytes;
    r->texto[r->usados] = '\0';
    return bytes;
}

/** @brief Ejecuta GET o POST con libcurl y valida ambos niveles de error.
 * @param url Direccion local.
 * @param cuerpo JSON para POST; NULL para GET.
 * @return 0 si HTTP 2xx, 1 ante error. */
static int solicitud(const char *url, const char *cuerpo)
{
    Respuesta respuesta = {{0}, 0};
    long estado = 0;
    int error = 1;
    struct curl_slist *cabeceras = NULL;
    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK) {
        puts("No se pudo inicializar libcurl."); return 1;
    }
    CURL *curl = curl_easy_init();
    if (!curl) { curl_global_cleanup(); return 1; }
    // Conexion local sin proxy, con limites de tiempo y respuesta acotada.
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_NOPROXY, "*");
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, 2000L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 5000L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, recibir);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &respuesta);
    if (cuerpo) {
        cabeceras = curl_slist_append(NULL, "Content-Type: application/json");
        if (!cabeceras) goto limpiar;
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, cabeceras);
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, cuerpo);
    }
    CURLcode rc = curl_easy_perform(curl);
    if (rc != CURLE_OK) {
        printf("Error de red: %s\n", curl_easy_strerror(rc));
        goto limpiar;
    }
    if (curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &estado) != CURLE_OK) goto limpiar;
    printf("HTTP %ld | %s\n", estado, respuesta.texto);
    // Una transferencia exitosa no garantiza una respuesta HTTP exitosa.
    if (estado >= 200 && estado < 300) error = 0;
limpiar:
    curl_easy_cleanup(curl);
    curl_slist_free_all(cabeceras);
    curl_global_cleanup();
    return error;
}

/** @brief Consulta los limites informativos del servidor local.
 * @return 0 exito, 1 error. */
int red_configuracion(void)
{
    return solicitud(BASE_URL "/api/config", NULL);
}

/** @brief Serializa y envia una lectura simulada (null si falla el sensor).
 * @param sistema Estado actual.
 * @param automatico Modo actual.
 * @return 0 exito, 1 error. */
int red_enviar(const Sistema *sistema, int automatico)
{
    char nivel[40], json[256];
    if (sistema->fallo_sensor || !isfinite(sistema->nivel) ||
        sistema->nivel < 0 || sistema->nivel > 100) strcpy(nivel, "null");
    else snprintf(nivel, sizeof nivel, "%.2f", sistema->nivel);
    int n = snprintf(json, sizeof json,
        "{\"nivel\":%s,\"bomba\":%d,\"automatico\":%d,\"fallo_sensor\":%d}",
        nivel, sistema->bomba ? 1 : 0, automatico ? 1 : 0,
        sistema->fallo_sensor ? 1 : 0);
    if (n < 0 || (size_t)n >= sizeof json) return 1;
    return solicitud(BASE_URL "/api/mediciones", json);
}
