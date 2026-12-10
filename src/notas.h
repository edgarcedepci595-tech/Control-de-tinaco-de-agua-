/* Programacion para Mecatronicos - ITLA
 * Nombre: Edgar Carrero | Matricula: 2026-0267
 * Seccion: Miercoles C3 2026 | Practica: Proyecto Final
 * Fecha: 10/12/2026
 * Link Practica: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Ampliacion didactica con asistencia de IA; revisar antes de entregar.
 */
#ifndef NOTAS_H
#define NOTAS_H
#include "sqlite3.h"
#define NOTA_MAX 200

typedef enum { NOTA_CREAR = 1, NOTA_EDITAR = 2, NOTA_BORRAR = 3 } AccionNota;
/*!
 * @brief Crea las tablas auxiliares de observaciones y auditoria.
 * @param db Conexion abierta.
 * @return 0 exito, 1 error.
 */
int notas_preparar(sqlite3 *db);
/*!
 * @brief Aplica un cambio y registra su auditoria de forma atomica.
 * @param db Conexion abierta.
 * @param accion Operacion solicitada.
 * @param id Identificador de la medicion.
 * @param texto Observacion (NULL al borrar).
 * @return 0 exito, 1 error SQL, 2 cambio no aplicable.
 */
int notas_cambiar(sqlite3 *db, AccionNota accion, sqlite3_int64 id, const char *texto);
/*!
 * @brief Lista las observaciones actuales.
 * @param db Conexion abierta.
 * @return 0 exito, 1 error.
 */
int notas_listar(sqlite3 *db);
/*!
 * @brief Ejecuta el submenu de observaciones.
 * @param db Conexion abierta.
 * @return 0 salida normal, 1 error SQL.
 */
int notas_menu(sqlite3 *db);
#endif
