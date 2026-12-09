
/********************************************************/
/*          Programacion para Mecatronicos                                           */
/* Nombre:    Edgar Carrero                                                          */
/* Matricula: 2026-0267                                                              */
/* Seccion:   Miercoles C3 2026                                                      */
/* Practica:  Proyecto Final                                                         */
/* Fecha:     07/12/2026                                                             */
/* Link Practica: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua- */
/********************************************************/

#include <math.h>
#include "control.h"

/*!
 * @brief Inicializa el sistema de control de agua.
 * @param sistema Puntero a la estructura del sistema.
 * @return No retorna ningun valor.
 * Pass/Fail criteria: Nivel inicial de 50% y bomba apagada.
 */
void inicializar_sistema(Sistema *sistema)
{
    sistema->nivel = 50.0;
    sistema->bomba = 0;
    sistema->fallo_sensor = 0;
}

/*!
 * @brief Controla automaticamente la bomba de agua.
 * @param sistema Estado actual del sistema.
 * @param nivel Porcentaje de agua en el tanque.
 * @param fallo Indicador de fallo del sensor.
 * @return No retorna ningun valor.
 * Pass/Fail criteria: Respetar los limites y la seguridad.
 */
void control_automatico(Sistema *sistema,
                        double nivel,
                        int fallo)
{
    // Verifica si existe un fallo o una lectura invalida.
    if (fallo || !isfinite(nivel) ||
        nivel < 0.0 || nivel > 100.0)
    {
        sistema->fallo_sensor = 1;
        sistema->bomba = 0;
        return;
    }

    // Actualiza el nivel de agua.
    sistema->nivel = nivel;
    sistema->fallo_sensor = 0;

    // Enciende la bomba si el nivel es inferior al 20%.
    if (nivel < NIVEL_MINIMO)
    {
        sistema->bomba = 1;
    }

    // Apaga la bomba cuando alcanza el 90%.
    else if (nivel >= NIVEL_MAXIMO)
    {
        sistema->bomba = 0;
    }

    // Entre ambos limites conserva el estado anterior.
}

/*!
 * @brief Controla manualmente la bomba de agua.
 * @param sistema Estado actual del sistema.
 * @param nivel Nivel de agua del tinaco.
 * @param fallo Indicador de fallo del sensor.
 * @param encender Orden de encendido o apagado.
 * @return No retorna ningun valor.
 * Pass/Fail criteria: Respetar las protecciones.
 */
void control_manual(Sistema *sistema,
                    double nivel,
                    int fallo,
                    int encender)
{
    // Verifica que la lectura sea valida.
    if (fallo || !isfinite(nivel) ||
        nivel < 0.0 || nivel > 100.0)
    {
        sistema->fallo_sensor = 1;
        sistema->bomba = 0;
        return;
    }

    sistema->nivel = nivel;
    sistema->fallo_sensor = 0;

    // Proteccion contra desbordamientos.
    if (nivel >= NIVEL_MAXIMO)
    {
        sistema->bomba = 0;
    }
    else
    {
        // Ejecuta la orden manual del usuario.
        sistema->bomba = encender ? 1 : 0;
    }
}
