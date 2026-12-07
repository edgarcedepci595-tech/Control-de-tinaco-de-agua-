
/********************************************************/
/*          Programacion para Mecatronicos              */
/* Nombre:    Edgar Carrero                             */
/* Matricula: 2026-0267                                 */
/* Seccion:   Miercoles C3 2026                         */
/* Practica:  Proyecto Final                           */
/* Fecha:     07/12/2026                                */
/* Link Practica: Pendiente                             */
/********************************************************/

#include <stdio.h>
#include "control.h"
#include "sensor.h"
/*!
 * @brief Funcion principal del sistema de control.
 * @param No recibe parametros.
 * @return 0 si finaliza correctamente.
 * Pass/Fail criteria: Control correcto de la bomba.
 */
int main(void)
{
    Sistema sistema;

    // Inicializa el estado del sistema.
    inicializar_sistema(&sistema);

    
    printf("\n========================================\n");
    printf(" SIMULACION DINAMICA DEL TINACO\n");
    printf("========================================\n");

    inicializar_sistema(&sistema);

    // Simula 35 ciclos de llenado y consumo.
    for (int i = 1; i <= 35; i++)
    {
        double nivel = sensor_avanzar(
            sistema.nivel, sistema.bomba);

        control_automatico(&sistema, nivel, 0);

        printf("Ciclo %02d | Nivel: %5.1f%% | Bomba: %s\n",
               i,
               sistema.nivel,
               sistema.bomba ? "ENCENDIDA" : "APAGADA");
    }


    printf("\nPrueba finalizada.\n");

    return 0;
}
