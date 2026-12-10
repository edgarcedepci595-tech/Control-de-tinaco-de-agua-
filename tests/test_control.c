/* ITLA - Programacion para Mecatronicos
 * Edgar Carrero | 2026-0267 | Miercoles C3 2026 | Proyecto Final
 * 10/12/2026 | https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Pruebas propuestas con asistencia de IA; revisar antes de entregar.
 */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "control.h"
#include "sensor.h"

/** @brief Comprueba histeresis, fallos, limites y simulacion.
 * @return 0 si las doce comprobaciones pasan. */
int main(void)
{
    Sistema s;
    inicializar_sistema(&s);
    assert(s.nivel == 50.0 && s.bomba == 0 && s.fallo_sensor == 0);
    control_automatico(&s, 20.0, 0);
    assert(s.bomba == 0);
    control_automatico(&s, 19.0, 0);
    assert(s.bomba == 1);
    control_automatico(&s, 20.0, 0);
    assert(s.bomba == 1);
    control_automatico(&s, 89.0, 0);
    assert(s.bomba == 1);
    control_automatico(&s, 90.0, 0);
    assert(s.bomba == 0);
    control_manual(&s, 90.0, 0, 1);
    assert(s.bomba == 0);
    control_manual(&s, 50.0, 0, 1);
    assert(s.bomba == 1);
    control_automatico(&s, NAN, 0);
    assert(s.fallo_sensor == 1 && s.bomba == 0 && s.nivel == 50.0);
    control_manual(&s, 50.0, 1, 1);
    assert(s.fallo_sensor == 1 && s.bomba == 0);
    control_automatico(&s, 101.0, 0);
    assert(s.fallo_sensor == 1 && s.bomba == 0 && s.nivel == 50.0);
    assert(sensor_avanzar(99.0, 1) == 100.0 && sensor_avanzar(1.0, 0) == 0.0
           && sensor_avanzar(50.0, 1) == 55.0 && sensor_avanzar(50.0, 0) == 47.0);
    puts("Pruebas de control: 12 comprobaciones correctas.");
    return 0;
}
