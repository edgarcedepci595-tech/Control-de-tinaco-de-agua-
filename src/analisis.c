/* Programacion para Mecatronicos - ITLA
 * Nombre: Edgar Carrero | Matricula: 2026-0267
 * Seccion: Miercoles C3 2026 | Practica: Proyecto Final
 * Fecha: 10/12/2026
 * Link Practica: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Borrador de ampliacion con asistencia de IA; revisar antes de entregar.
 */
#include "analisis.h"
#include <stdio.h>
#include <time.h>

/*!
 * @brief Insercion ascendente por ID.
 * @param v Vector.
 * @param n Cantidad.
 * @return Nada.
 */
void ordenar_id(Medicion v[], size_t n)
{
    for (size_t i = 1; i < n; ++i) {
        Medicion actual = v[i];
        size_t j = i;
        while (j > 0 && v[j-1].id > actual.id) {
            v[j] = v[j-1];
            --j;
        }
        v[j] = actual;
    }
}

/*!
 * @brief Insercion descendente por nivel, empate por ID.
 * @param v Vector.
 * @param n Cantidad.
 * @return Nada.
 */
void ordenar_nivel(Medicion v[], size_t n)
{
    for (size_t i = 1; i < n; ++i) {
        Medicion actual = v[i];
        size_t j = i;
        while (j > 0 && (v[j-1].nivel < actual.nivel ||
               (v[j-1].nivel == actual.nivel && v[j-1].id > actual.id))) {
            v[j] = v[j-1];
            --j;
        }
        v[j] = actual;
    }
}

/*!
 * @brief Busqueda binaria sobre IDs ordenados.
 * @param v Vector.
 * @param n Cantidad.
 * @param id ID buscado.
 * @return Puntero al registro o NULL.
 */
const Medicion *buscar_id(const Medicion v[], size_t n, sqlite3_int64 id)
{
    size_t inicio = 0, fin = n;
    // Intervalo semiabierto [inicio, fin): evita indices negativos.
    while (inicio < fin) {
        size_t medio = inicio + (fin - inicio) / 2;
        if (v[medio].id == id) return &v[medio];
        if (v[medio].id < id) inicio = medio + 1;
        else fin = medio;
    }
    return NULL;
}

/*!
 * @brief Suma recursiva de niveles.
 * @param v Vector.
 * @param n Cantidad.
 * @return Suma.
 */
double suma_rec(const Medicion v[], size_t n)
{
    // Caso base: un vector vacio suma cero.
    if (n == 0) return 0.0;
    return v[n-1].nivel + suma_rec(v, n-1);
}

/*!
 * @brief Agrupa por modo y bomba.
 * @param v Vector.
 * @param n Cantidad.
 * @param matriz Matriz 2x2.
 * @return Nada.
 */
void contar_estados(const Medicion v[], size_t n, unsigned matriz[2][2])
{
    for (size_t i = 0; i < 2; ++i)
        for (size_t j = 0; j < 2; ++j) matriz[i][j] = 0;
    for (size_t i = 0; i < n; ++i)
        ++matriz[v[i].estado.automatico != 0][v[i].estado.bomba != 0];
}

/*!
 * @brief Carga la ventana reciente de mediciones validas.
 * @param db Conexion.
 * @param v Vector.
 * @param n Cantidad de salida.
 * @return 0 exito, 1 error.
 */
int cargar_mediciones(sqlite3 *db, Medicion v[MAX_MEDICIONES], size_t *n)
{
    sqlite3_stmt *st = NULL;
    *n = 0;
    int rc = sqlite3_prepare_v2(db,
        "SELECT id,nivel,bomba,modo='AUTOMATICO' FROM registros "
        "WHERE evento='MEDICION' AND fallo=0 AND nivel IS NOT NULL "
        "ORDER BY id DESC LIMIT ?;", -1, &st, NULL);
    if (rc == SQLITE_OK) rc = sqlite3_bind_int(st, 1, MAX_MEDICIONES);
    if (rc == SQLITE_OK) {
        while ((rc = sqlite3_step(st)) == SQLITE_ROW && *n < MAX_MEDICIONES) {
            v[*n].id = sqlite3_column_int64(st, 0);
            v[*n].nivel = sqlite3_column_double(st, 1);
            v[*n].estado.bomba = sqlite3_column_int(st, 2);
            v[*n].estado.automatico = sqlite3_column_int(st, 3);
            ++*n;
        }
    }
    if (rc != SQLITE_DONE) fprintf(stderr, "Error de analisis: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(st);
    return rc == SQLITE_DONE ? 0 : 1;
}

/*!
 * @brief Genera un informe de la ventana de mediciones.
 * @param db Conexion.
 * @return 0 exito, 1 error.
 */
int informe_mediciones(sqlite3 *db)
{
    Medicion v[MAX_MEDICIONES];
    size_t n;
    unsigned matriz[2][2];
    if (cargar_mediciones(db, v, &n)) return 1;
    if (!n) { puts("Sin mediciones validas."); return 0; }
    time_t ahora = time(NULL);
    struct tm *local = localtime(&ahora);
    char fecha[32];
    if (local && strftime(fecha, sizeof fecha, "%Y-%m-%d %H:%M:%S", local))
        printf("Informe generado: %s\n", fecha);
    contar_estados(v, n, matriz);
    ordenar_nivel(v, n);
    printf("\n--- ANALISIS EN C (ultimas %zu mediciones) ---\n", n);
    printf("Promedio recursivo: %.2f%%\n", suma_rec(v,n) / (double)n);
    printf("Modo       OFF ON\nManual     %u %u\nAutomatico %u %u\n",
        matriz[0][0], matriz[0][1], matriz[1][0], matriz[1][1]);
    puts("Cinco niveles mas altos (ordenados en C):");
    for (size_t i = 0; i < n && i < 5; ++i)
        printf("ID %lld | %.2f%%\n", (long long)v[i].id, v[i].nivel);
    return 0;
}

/*!
 * @brief Busca primero por algoritmo binario y despues por SQL fuera de la ventana.
 * @param db Conexion.
 * @param id ID.
 * @return 0 exito, 1 error.
 */
int consultar_medicion(sqlite3 *db, sqlite3_int64 id)
{
    Medicion v[MAX_MEDICIONES];
    size_t n;
    if (cargar_mediciones(db, v, &n)) return 1;
    ordenar_id(v, n);
    const Medicion *m = buscar_id(v, n, id);
    if (m) {
        printf("Busqueda binaria: ID %lld | Nivel %.2f%% | Bomba %s\n",
            (long long)m->id, m->nivel, m->estado.bomba ? "ON" : "OFF");
        return 0;
    }
    // Fuera de la ventana reciente, consultar todo el historial persistente.
    sqlite3_stmt *st = NULL;
    int rc = sqlite3_prepare_v2(db, "SELECT nivel,bomba FROM registros WHERE id=? "
        "AND evento='MEDICION' AND fallo=0 AND nivel IS NOT NULL;", -1, &st, NULL);
    if (rc == SQLITE_OK) rc = sqlite3_bind_int64(st, 1, id);
    if (rc == SQLITE_OK) rc = sqlite3_step(st);
    if (rc == SQLITE_ROW)
        printf("Historial SQL: ID %lld | Nivel %.2f%% | Bomba %s\n", (long long)id,
            sqlite3_column_double(st, 0), sqlite3_column_int(st, 1) ? "ON" : "OFF");
    else if (rc == SQLITE_DONE) puts("No se encontro una medicion valida con ese ID.");
    else fprintf(stderr, "Error de consulta: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(st);
    return (rc == SQLITE_ROW || rc == SQLITE_DONE) ? 0 : 1;
}
