/********************************************************/
/* Programacion para Mecatronicos - ITLA                */
/* Nombre: Edgar Carrero                                */
/* Matricula: 2026-0267                                  */
/* Seccion: Miercoles C3 2026                            */
/* Practica: Proyecto Final                             */
/* Fecha: 10/12/2026                                    */
/* Link Practica:                                       */
/* https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua- */
/********************************************************/
/* Ampliacion propuesta con asistencia de IA, pendiente de revision. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "analisis.h"
#include "notas.h"
#include "red.h"
#include "mqtt.h"
#include "control.h"
#include "sensor.h"
#include "datos.h"

/*!
 * @brief Muestra el estado del tinaco y las alertas.
 * @param sistema Estado del tinaco.
 * @param automatico Modo actual.
 * @return No retorna ningun valor.
 */
static void mostrar_estado(const Sistema *sistema, int automatico)
{
    printf("\nNivel de agua: %.1f%%\n", sistema->nivel);
    printf("Bomba: %s\n", sistema->bomba ? "ENCENDIDA" : "APAGADA");
    printf("Modo: %s\n", automatico ? "AUTOMATICO" : "MANUAL");
    printf("Sensor: %s\n", sistema->fallo_sensor ? "FALLO" : "NORMAL");
    if (sistema->fallo_sensor)
        puts("ALERTA: Fallo del sensor. Se muestra la ultima lectura valida.");
    else if (sistema->nivel < NIVEL_MINIMO) puts("ALERTA: Nivel bajo de agua.");
    else if (sistema->nivel >= NIVEL_MAXIMO) puts("AVISO: Nivel maximo alcanzado.");
}

/*!
 * @brief Avanza los ciclos y guarda cada medicion.
 * @param db Conexion SQLite.
 * @param sistema Estado del tinaco.
 * @param automatico Modo actual.
 * @param cantidad Cantidad de ciclos a ejecutar.
 * @return 0 si termina, 1 si falla el almacenamiento.
 */
static int simular_ciclos(sqlite3 *db, Sistema *sistema,
                          int automatico, int cantidad)
{
    if (sistema->fallo_sensor)
    {
        puts("Restablezca el sensor primero.");
        return 0;
    }
    for (int i = 1; i <= cantidad; ++i)
    {
        // Primero se simula el cambio fisico y luego se aplica el control.
        double nivel = sensor_avanzar(sistema->nivel, sistema->bomba);
        if (automatico) control_automatico(sistema, nivel, 0);
        else control_manual(sistema, nivel, 0, sistema->bomba);
        if (datos_registrar(db, sistema, automatico, "MEDICION") != 0)
            return 1;
        printf("Ciclo %02d | Nivel: %5.1f%% | Bomba: %s\n", i,
            sistema->nivel, sistema->bomba ? "ENCENDIDA" : "APAGADA");
    }
    return 0;
}

/*!
 * @brief Convierte una entrada a entero con validacion de rango.
 * @param entrada Cadena ingresada.
 * @param valor Puntero al resultado.
 * @return 1 si es valida, 0 si falla.
 */
static int leer_entero(const char *entrada, long long *valor)
{
    char *fin;
    errno = 0;
    long long n = strtoll(entrada, &fin, 10);
    if (fin == entrada || errno == ERANGE) return 0;
    while (isspace((unsigned char)*fin)) ++fin;
    if (*fin) return 0;
    *valor = n;
    return 1;
}

/*!
 * @brief Ejecuta el menu y almacenamiento.
 * @return 0 exito, 1 error.
 */
int main(void)
{
    Sistema sistema;
    sqlite3 *db = NULL;
    int automatico = 1, opcion = -1, error = 0;
    char entrada[80];
    long long numero;
    inicializar_sistema(&sistema);
    if (datos_abrir(&db) != 0) return 1;
    puts("Base de datos tinaco.db conectada.");
    error = datos_registrar(db, &sistema, automatico, "INICIO");

    while (!error && opcion != 0)
    {
        const char *evento = NULL;
        puts("\n========================================");
        puts(" SISTEMA DE CONTROL DE TINACO - ITLA");
        puts("========================================");
        mostrar_estado(&sistema, automatico);
        puts("\n1. Consultar estado\n2. Activar modo automatico\n3. Activar modo manual");
        puts("4. Encender bomba\n5. Apagar bomba\n6. Avanzar un ciclo\n7. Simular 35 ciclos");
        puts("8. Simular fallo del sensor\n9. Restablecer sensor\n10. Consultar historial");
        puts("11. Consultar estadisticas\n12. Analisis de mediciones en C\n13. Buscar medicion por ID\n14. Observaciones de mediciones (CRUD)\n15. Consultar configuracion HTTP\n16. Enviar estado HTTP\n17. Publicar estado MQTT\n18. Escuchar mensajes MQTT\n0. Salir");
        printf("\nSeleccione una opcion: ");
        fflush(stdout);
        if (!fgets(entrada, sizeof entrada, stdin)) break;
        // Descarta entradas demasiado largas antes de leer la siguiente opcion.
        if (!strchr(entrada, '\n') && !feof(stdin))
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            puts("Entrada demasiado larga.");
            continue;
        }
        if (!leer_entero(entrada, &numero) || numero < 0 || numero > INT_MAX) opcion = -1;
        else opcion = (int)numero;
        switch (opcion)
        {
            case 1: mostrar_estado(&sistema, automatico); break;
            case 2:
                automatico = 1;
                control_automatico(&sistema, sistema.nivel, sistema.fallo_sensor);
                puts("Modo automatico activado."); evento = "MODO AUTOMATICO"; break;
            case 3:
                automatico = 0;
                puts("Modo manual activado."); evento = "MODO MANUAL"; break;
            case 4:
                if (automatico) puts("Active primero el modo manual.");
                else
                {
                    control_manual(&sistema, sistema.nivel, sistema.fallo_sensor, 1);
                    puts(sistema.bomba ? "Bomba encendida." : "Encendido bloqueado por seguridad.");
                    evento = sistema.bomba ? "ENCENDIDO MANUAL" : "ENCENDIDO BLOQUEADO";
                }
                break;
            case 5:
                if (automatico) puts("Active primero el modo manual.");
                else
                {
                    control_manual(&sistema, sistema.nivel, sistema.fallo_sensor, 0);
                    puts("Bomba apagada."); evento = "APAGADO MANUAL";
                }
                break;
            case 6: error = simular_ciclos(db, &sistema, automatico, 1); break;
            case 7: error = simular_ciclos(db, &sistema, automatico, 35); break;
            case 8:
                sistema.fallo_sensor = 1; sistema.bomba = 0;
                puts("ALERTA: Fallo del sensor. Bomba apagada por seguridad.");
                evento = "FALLO SENSOR"; break;
            case 9:
                sistema.fallo_sensor = 0;
                if (automatico) control_automatico(&sistema, sistema.nivel, 0);
                puts("Sensor restablecido."); evento = "SENSOR RESTABLECIDO"; break;
            case 10: error = datos_historial(db); break;
            case 11: error = datos_estadisticas(db); break;
            case 12: error = informe_mediciones(db); break;
            case 13:
                printf("ID positivo de medicion: ");
                fflush(stdout);
                if (!fgets(entrada, sizeof entrada, stdin)) { opcion = 0; break; }
                if (!strchr(entrada, '\n') && !feof(stdin)) {
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF) {}
                    puts("Entrada demasiado larga."); break;
                }
                if (!leer_entero(entrada, &numero) || numero <= 0)
                    puts("ID invalido.");
                else error = consultar_medicion(db, (sqlite3_int64)numero);
                break;
            case 14: error = notas_menu(db); break;
            case 15:
                if (red_configuracion()) puts("Consulta fallida; control local disponible.");
                break;
            case 16:
                if (red_enviar(&sistema, automatico)) puts("Envio fallido; control local disponible.");
                else puts("Estado enviado al servidor local.");
                break;
            case 17:
                if (mqtt_publicar(&sistema, automatico)) puts("Publicacion fallida; control local disponible.");
                break;
            case 18:
                if (mqtt_suscribir()) puts("Control local disponible.");
                break;
            case 0: break;
            default: puts("Opcion no valida."); break;
        }
        if (!error && evento) error = datos_registrar(db, &sistema, automatico, evento);
    }
    // Apagado seguro de la bomba simulada antes de cerrar la conexion.
    sistema.bomba = 0;
    if (!error) error = datos_registrar(db, &sistema, automatico, "CIERRE");
    datos_cerrar(db);
    puts(error ? "Sistema detenido por error de base de datos." : "Sistema finalizado.");
    return error ? 1 : 0;
}
