/* Programacion para Mecatronicos - ITLA
 * Nombre: Edgar Carrero | Matricula: 2026-0267
 * Seccion: Miercoles C3 2026 | Practica: Proyecto Final
 * Fecha: 10/12/2026
 * Link Practica: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Borrador de ampliacion con asistencia de IA; revisar antes de entregar.
 */
#ifndef ANALISIS_H
#define ANALISIS_H
#include "sqlite3.h"
#include <stddef.h>
#define MAX_MEDICIONES 100

typedef struct {
    int automatico;
    int bomba;
} EstadoMedicion;

typedef struct {
    sqlite3_int64 id;
    double nivel;
    EstadoMedicion estado;
} Medicion;

/*!
 * @brief Ordena por id ascendente.
 * @param v Vector.
 * @param n Cantidad.
 * @return Nada.
 */
void ordenar_id(Medicion v[], size_t n);
/*!
 * @brief Ordena por nivel descendente.
 * @param v Vector.
 * @param n Cantidad.
 * @return Nada.
 */
void ordenar_nivel(Medicion v[], size_t n);
/*!
 * @brief Busca en un vector ordenado por id.
 * @param v Vector.
 * @param n Cantidad.
 * @param id ID buscado.
 * @return Puntero o NULL.
 */
const Medicion *buscar_id(const Medicion v[], size_t n, sqlite3_int64 id);
/*!
 * @brief Suma niveles recursivamente.
 * @param v Vector.
 * @param n Cantidad.
 * @return Suma.
 */
double suma_rec(const Medicion v[], size_t n);
/*!
 * @brief Cuenta modos y estados.
 * @param v Vector.
 * @param n Cantidad.
 * @param matriz Matriz 2x2 de salida.
 * @return Nada.
 */
void contar_estados(const Medicion v[], size_t n, unsigned matriz[2][2]);
/*!
 * @brief Lee hasta 100 mediciones validas recientes.
 * @param db Conexion.
 * @param v Vector de capacidad MAX_MEDICIONES.
 * @param n Cantidad leida.
 * @return 0 exito, 1 error.
 */
int cargar_mediciones(sqlite3 *db, Medicion v[MAX_MEDICIONES], size_t *n);
/*!
 * @brief Presenta informe local.
 * @param db Conexion.
 * @return 0 exito, 1 error.
 */
int informe_mediciones(sqlite3 *db);
/*!
 * @brief Busca ID en todas las mediciones validas por SQL.
 * @param db Conexion.
 * @param id ID buscado.
 * @return 0 exito, 1 error.
 */
int consultar_medicion(sqlite3 *db, sqlite3_int64 id);
#endif
