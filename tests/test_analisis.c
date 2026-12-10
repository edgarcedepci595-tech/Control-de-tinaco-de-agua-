/* Programacion para Mecatronicos - ITLA
 * Nombre: Edgar Carrero | Matricula: 2026-0267
 * Seccion: Miercoles C3 2026 | Practica: Proyecto Final
 * Fecha: 10/12/2026
 * Link Practica: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Borrador de ampliacion con asistencia de IA; revisar antes de entregar.
 */
#include "analisis.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
/*!
 * @brief Prueba orden, empate, busqueda, recursividad y matriz.
 * @return 0 al aprobar.
 */
int main(void)
{
    Medicion v[] = {{30,20,{1,0}}, {10,90,{1,1}}, {20,90,{0,0}}, {40,0,{0,1}}};
    unsigned m[2][2];
    ordenar_nivel(v, 4);
    assert(v[0].id == 10 && v[1].id == 20 && v[3].id == 40);
    ordenar_id(v, 4);
    assert(v[0].id == 10 && v[3].id == 40);
    assert(buscar_id(v,4,20) == &v[1]);
    assert(buscar_id(v,4,99) == NULL);
    assert(buscar_id(v,0,10) == NULL);
    assert(fabs(suma_rec(v,4)-200.0) < 1e-9);
    assert(suma_rec(v,0) == 0.0);
    contar_estados(v,4,m);
    assert(m[0][0] == 1 && m[0][1] == 1 && m[1][0] == 1 && m[1][1] == 1);
    puts("Pruebas de analisis: 8 comprobaciones correctas.");
    return 0;
}
