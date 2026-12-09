/********************************************************/
/* Programacion para Mecatronicos - ITLA                */
/* Nombre: Edgar Carrero                                */
/* Matricula: 2026-0267                                  */
/* Seccion: Miercoles C3 2026                            */
/* Practica: Proyecto Final                             */
/* Fecha: 09/12/2026                                    */
/* Link Practica:                                       */
/* https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua- */
/********************************************************/
#include <stdio.h>
#include "datos.h"

/*!
 * @brief Abre la base de datos y crea la tabla de registros.
 * @param db Direccion del puntero de conexion.
 * @return 0 si tiene exito, 1 si falla.
 * Pass/Fail criteria: Conexion y tabla disponibles.
 */
int datos_abrir(sqlite3 **db)
{
    const char *sql =
        "CREATE TABLE IF NOT EXISTS registros ("
        "id INTEGER PRIMARY KEY, "
        "fecha TEXT NOT NULL DEFAULT (datetime('now','localtime')), "
        "nivel REAL CHECK(nivel BETWEEN 0 AND 100), "
        "bomba INTEGER NOT NULL CHECK(bomba IN (0,1)), "
        "modo TEXT NOT NULL, "
        "fallo INTEGER NOT NULL CHECK(fallo IN (0,1)), "
        "evento TEXT NOT NULL, alerta TEXT NOT NULL);";

    if (sqlite3_open("tinaco.db", db) != SQLITE_OK ||
        sqlite3_busy_timeout(*db, 2000) != SQLITE_OK ||
        sqlite3_exec(*db, sql, NULL, NULL, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Error al abrir SQLite: %s\n",
                *db ? sqlite3_errmsg(*db) : "sin conexion");
        sqlite3_close(*db);
        *db = NULL;
        return 1;
    }
    return 0;
}

/*!
 * @brief Guarda una medicion o evento mediante SQL parametrizado.
 * @param db Conexion SQLite abierta.
 * @param sistema Estado actual del tinaco.
 * @param automatico 1 para automatico, 0 para manual.
 * @param evento Descripcion del evento.
 * @return 0 si se guarda, 1 si falla.
 * Pass/Fail criteria: Una fila guardada sin datos invalidos.
 */
int datos_registrar(sqlite3 *db, const Sistema *sistema,
                    int automatico, const char *evento)
{
    sqlite3_stmt *stmt = NULL;
    const char *sql = "INSERT INTO registros "
        "(nivel,bomba,modo,fallo,evento,alerta) VALUES (?,?,?,?,?,?);";
    const char *alerta = "NORMAL";
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    // Una lectura con fallo no es una medicion valida.
    if (sistema->fallo_sensor) alerta = "FALLO SENSOR";
    else if (sistema->nivel < NIVEL_MINIMO) alerta = "NIVEL BAJO";
    else if (sistema->nivel >= NIVEL_MAXIMO) alerta = "NIVEL MAXIMO";

    if (rc == SQLITE_OK)
        rc = sistema->fallo_sensor ? sqlite3_bind_null(stmt, 1) :
             sqlite3_bind_double(stmt, 1, sistema->nivel);
    if (rc == SQLITE_OK) rc = sqlite3_bind_int(stmt, 2, sistema->bomba);
    if (rc == SQLITE_OK) rc = sqlite3_bind_text(stmt, 3,
        automatico ? "AUTOMATICO" : "MANUAL", -1, SQLITE_STATIC);
    if (rc == SQLITE_OK) rc = sqlite3_bind_int(stmt, 4, sistema->fallo_sensor);
    if (rc == SQLITE_OK) rc = sqlite3_bind_text(stmt, 5, evento, -1, SQLITE_TRANSIENT);
    if (rc == SQLITE_OK) rc = sqlite3_bind_text(stmt, 6, alerta, -1, SQLITE_STATIC);
    if (rc == SQLITE_OK) rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE)
        fprintf(stderr, "Error al registrar: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE ? 0 : 1;
}

/*!
 * @brief Muestra los 20 registros mas recientes.
 * @param db Conexion SQLite abierta.
 * @return 0 si consulta correctamente, 1 si falla.
 */
int datos_historial(sqlite3 *db)
{
    sqlite3_stmt *stmt = NULL;
    int rc = sqlite3_prepare_v2(db,
        "SELECT id,fecha,nivel,bomba,modo,evento,alerta "
        "FROM registros ORDER BY id DESC LIMIT 20;", -1, &stmt, NULL);
    if (rc == SQLITE_OK)
    {
        printf("\n--- HISTORIAL (ultimos 20 registros) ---\n");
        printf("ID | Fecha | Nivel | Bomba | Modo | Evento | Alerta\n");
        int filas = 0;
        while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
        {
            ++filas;
            printf("%lld | %s | ", (long long)sqlite3_column_int64(stmt, 0),
                (const char *)sqlite3_column_text(stmt, 1));
            if (sqlite3_column_type(stmt, 2) == SQLITE_NULL)
                printf("N/D");
            else printf("%.1f%%", sqlite3_column_double(stmt, 2));
            printf(" | %s | %s | %s | %s\n",
                sqlite3_column_int(stmt, 3) ? "ON" : "OFF",
                (const char *)sqlite3_column_text(stmt, 4),
                (const char *)sqlite3_column_text(stmt, 5),
                (const char *)sqlite3_column_text(stmt, 6));
        }
        if (!filas && rc == SQLITE_DONE) puts("No hay registros.");
    }
    if (rc != SQLITE_DONE) fprintf(stderr, "Error de historial: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE ? 0 : 1;
}

/*!
 * @brief Calcula estadisticas de las mediciones validas de todos los ciclos.
 * @param db Conexion SQLite abierta.
 * @return 0 si consulta correctamente, 1 si falla.
 */
int datos_estadisticas(sqlite3 *db)
{
    sqlite3_stmt *stmt = NULL;
    // Excluye eventos de menu y lecturas invalidas para no sesgar el promedio.
    int rc = sqlite3_prepare_v2(db,
        "SELECT COUNT(*), MIN(nivel), MAX(nivel), AVG(nivel), "
        "COALESCE(SUM(bomba),0) FROM registros "
        "WHERE evento='MEDICION' AND fallo=0 AND nivel IS NOT NULL;",
        -1, &stmt, NULL);
    if (rc == SQLITE_OK) rc = sqlite3_step(stmt);
    if (rc == SQLITE_ROW)
    {
        long long n = (long long)sqlite3_column_int64(stmt, 0);
        printf("\n--- ESTADISTICAS DE MEDICIONES ---\n");
        printf("Mediciones validas: %lld\n", n);
        if (n > 0)
        {
            printf("Nivel minimo: %.2f%%\n", sqlite3_column_double(stmt, 1));
            printf("Nivel maximo: %.2f%%\n", sqlite3_column_double(stmt, 2));
            printf("Nivel promedio: %.2f%%\n", sqlite3_column_double(stmt, 3));
            printf("Mediciones con bomba encendida: %lld\n",
                (long long)sqlite3_column_int64(stmt, 4));
        }
        else puts("Sin mediciones validas todavia.");
    }
    else fprintf(stderr, "Error de estadisticas: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc == SQLITE_ROW ? 0 : 1;
}

/*!
 * @brief Cierra la conexion SQLite.
 * @param db Conexion abierta.
 * @return No retorna ningun valor.
 */
void datos_cerrar(sqlite3 *db)
{
    sqlite3_close(db);
}
