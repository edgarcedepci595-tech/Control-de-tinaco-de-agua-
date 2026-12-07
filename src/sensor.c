
/********************************************************/
/* Programacion para Mecatronicos                       */
/* Nombre: Edgar Carrero                                 */
/* Matricula: 2026-0267                                  */
/* Seccion: Miercoles C3 2026                            */
/* Practica: Proyecto Final                             */
/* Fecha: 07/12/2026                                     */
/* Link Practica:                                       */
/* https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua- */
/********************************************************/

#include "sensor.h"

/*!
 * @brief Simula el llenado y consumo de agua.
 * @param nivel Nivel actual del tinaco.
 * @param bomba Estado de la bomba.
 * @return Nuevo nivel de agua.
 * Pass/Fail criteria: Nivel entre 0% y 100%.
 */
double sensor_avanzar(double nivel, int bomba)
{
    // Agrega agua si la bomba esta encendida.
    if (bomba)
    {
        nivel += ENTRADA_AGUA;
    }

    // Simula el consumo de agua.
    nivel -= CONSUMO_AGUA;

    // Evita superar la capacidad del tinaco.
    if (nivel > 100.0)
    {
        nivel = 100.0;
    }

    // Evita niveles negativos.
    if (nivel < 0.0)
    {
        nivel = 0.0;
    }

    return nivel;
}
