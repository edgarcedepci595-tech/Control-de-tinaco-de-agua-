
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

    printf("========================================\n");
    printf(" SISTEMA DE CONTROL DE AGUA - ITLA\n");
    printf("========================================\n");
    printf("Estudiante: Edgar Carrero\n");
    printf("Matricula: 2026-0267\n\n");

    // Niveles utilizados para probar el controlador.
    double niveles[] = {50, 15, 20, 45, 75, 90, 95, 50, 10};

    int cantidad = sizeof(niveles) / sizeof(niveles[0]);

    // Recorre las mediciones simuladas.
    for (int i = 0; i < cantidad; i++)
    {
        control_automatico(&sistema, niveles[i], 0);

        printf("Nivel: %5.1f%% | Bomba: %s\n",
               sistema.nivel,
               sistema.bomba ? "ENCENDIDA" : "APAGADA");
    }

    // Simula una falla del sensor.
    control_automatico(&sistema, 10, 1);

    printf("\nALERTA: Fallo del sensor\n");
    printf("Bomba: %s\n",
           sistema.bomba ? "ENCENDIDA" : "APAGADA");

    printf("\nPrueba finalizada.\n");

    return 0;
}
