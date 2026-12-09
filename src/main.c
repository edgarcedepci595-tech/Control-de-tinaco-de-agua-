
/********************************************************/
/* Programacion para Mecatronicos                       */
/* Nombre: Edgar Carrero                                */
/* Matricula: 2026-0267                                  */
/* Seccion: Miercoles C3 2026                            */
/* Practica: Proyecto Final                             */
/* Fecha: 09/12/2026                                    */
/* Link Practica:                                       */
/* https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua- */
/********************************************************/

#include <stdio.h>
#include "control.h"
#include "sensor.h"

/*!
 * @brief Muestra el estado actual del tinaco.
 * @param sistema Estado del sistema.
 * @param automatico Modo de funcionamiento.
 * @return No retorna ningun valor.
 */
void mostrar_estado(const Sistema *sistema,
                    int automatico)
{
    printf("\nNivel de agua: %.1f%%\n", sistema->nivel);

    printf("Bomba: %s\n",
           sistema->bomba ? "ENCENDIDA" : "APAGADA");

    printf("Modo: %s\n",
           automatico ? "AUTOMATICO" : "MANUAL");

    printf("Sensor: %s\n",
           sistema->fallo_sensor ? "FALLO" : "NORMAL");

    if (sistema->fallo_sensor)
        printf("ALERTA: Ultima lectura valida mostrada.\n");
    else if (sistema->nivel < NIVEL_MINIMO)
        printf("ALERTA: Nivel bajo de agua.\n");
    else if (sistema->nivel >= NIVEL_MAXIMO)
        printf("AVISO: Nivel maximo alcanzado.\n");
}

/*!
 * @brief Ejecuta ciclos de simulacion.
 * @param sistema Estado del tinaco.
 * @param automatico Modo de funcionamiento.
 * @param cantidad Cantidad de ciclos.
 * @return No retorna ningun valor.
 */
void simular_ciclos(Sistema *sistema,
                    int automatico,
                    int cantidad)
{
    if (sistema->fallo_sensor)
    {
        printf("Restablezca el sensor primero.\n");
        return;
    }

    for (int i = 1; i <= cantidad; i++)
    {
        double nivel = sensor_avanzar(
            sistema->nivel, sistema->bomba);

        if (automatico)
            control_automatico(sistema, nivel, 0);
        else
            control_manual(sistema, nivel, 0,
                           sistema->bomba);

        printf("Ciclo %02d | Nivel: %5.1f%% | Bomba: %s\n",
               i, sistema->nivel,
               sistema->bomba ? "ENCENDIDA" : "APAGADA");
    }
}

/*!
 * @brief Funcion principal del programa.
 * @return 0 si finaliza correctamente.
 */
int main(void)
{
    Sistema sistema;
    int automatico = 1;
    int opcion;
    char entrada[80];
    char extra;

    inicializar_sistema(&sistema);

    do
    {
        printf("\n========================================\n");
        printf(" SISTEMA DE CONTROL DE TINACO - ITLA\n");
        printf("========================================\n");

        mostrar_estado(&sistema, automatico);

        printf("\n1. Consultar estado\n");
        printf("2. Activar modo automatico\n");
        printf("3. Activar modo manual\n");
        printf("4. Encender bomba\n");
        printf("5. Apagar bomba\n");
        printf("6. Avanzar un ciclo\n");
        printf("7. Simular 35 ciclos\n");
        printf("8. Simular fallo del sensor\n");
        printf("9. Restablecer sensor\n");
        printf("0. Salir\n");

        printf("\nSeleccione una opcion: ");

        // Lee y valida la opcion introducida.
        if (!fgets(entrada, sizeof entrada, stdin))
            break;

        if (sscanf(entrada, "%d %c", &opcion, &extra) != 1)
            opcion = -1;

        switch (opcion)
        {
            case 1:
                mostrar_estado(&sistema, automatico);
                break;

            case 2:
                automatico = 1;
                control_automatico(&sistema,
                    sistema.nivel, sistema.fallo_sensor);
                printf("Modo automatico activado.\n");
                break;

            case 3:
                automatico = 0;
                printf("Modo manual activado.\n");
                break;

            case 4:
                if (automatico)
                {
                    printf("Active primero el modo manual.\n");
                }
                else
                {
                    control_manual(&sistema,
                        sistema.nivel,
                        sistema.fallo_sensor, 1);

                    if (sistema.bomba)
                        printf("Bomba encendida.\n");
                    else
                        printf("Encendido bloqueado por seguridad.\n");
                }
                break;

            case 5:
                if (automatico)
                    printf("Active primero el modo manual.\n");
                else
                {
                    control_manual(&sistema,
                        sistema.nivel,
                        sistema.fallo_sensor, 0);
                    printf("Bomba apagada.\n");
                }
                break;

            case 6:
                simular_ciclos(&sistema, automatico, 1);
                break;

            case 7:
                simular_ciclos(&sistema, automatico, 35);
                break;

            case 8:
                sistema.fallo_sensor = 1;
                sistema.bomba = 0;
                printf("ALERTA: Fallo del sensor.\n");
                printf("Bomba apagada por seguridad.\n");
                break;

            case 9:
                sistema.fallo_sensor = 0;

                if (automatico)
                    control_automatico(&sistema,
                                       sistema.nivel, 0);

                printf("Sensor restablecido.\n");
                break;

            case 0:
                sistema.bomba = 0;
                printf("Sistema finalizado.\n");
                break;

            default:
                printf("Opcion no valida.\n");
        }

    } while (opcion != 0);

    return 0;
}
