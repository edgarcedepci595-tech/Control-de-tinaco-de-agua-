/********************************************************/
/* Programacion para Mecatronicos - ITLA                */
/* Nombre: Edgar Carrero                                */
/* Matricula: 2026-0267                                  */
/* Seccion: Miercoles C3 2026                            */
/* Practica: Proyecto Final                             */
/* Fecha: 09/12/2026                                    */
/* Link Practica:                                       */
/* https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua- */
/********************************************************/
#include <stdio.h>
#include <string.h>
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
 * @brief Ejecuta el menu, el control y el almacenamiento del sistema.
 * @return 0 al terminar normalmente, 1 ante error de almacenamiento.
 * Pass/Fail criteria: Control seguro y registros persistentes.
 */
int main(void)
{
    Sistema sistema;
    sqlite3 *db = NULL;
    int automatico = 1, opcion = -1, error = 0;
    char entrada[80], extra;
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
        puts("11. Consultar estadisticas\n0. Salir");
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
        if (sscanf(entrada, "%d %c", &opcion, &extra) != 1) opcion = -1;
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
