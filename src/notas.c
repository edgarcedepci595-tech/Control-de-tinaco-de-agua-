/* Programacion para Mecatronicos - ITLA
 * Nombre: Edgar Carrero | Matricula: 2026-0267
 * Seccion: Miercoles C3 2026 | Practica: Proyecto Final
 * Fecha: 10/12/2026
 * Link Practica: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Ampliacion didactica con asistencia de IA; revisar antes de entregar.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include "notas.h"

/*!
 * @brief Escribe mensajes de error con argumentos variables.
 * @param formato Cadena de formato seguida de los argumentos correspondientes.
 * @return Nada.
 */
static void aviso(const char *formato, ...)
{
    va_list argumentos;
    va_start(argumentos, formato);
    fputs("[NOTAS] ", stderr);
    vfprintf(stderr, formato, argumentos);
    va_end(argumentos);
    fputc('\n', stderr);
}

/*!
 * @brief Ejecuta SQL fijo e informa errores.
 * @param db Conexion abierta.
 * @param sql Sentencia fija sin entrada del usuario.
 * @return 0 exito, 1 error.
 */
static int ejecutar(sqlite3 *db, const char *sql)
{
    if (sqlite3_exec(db, sql, NULL, NULL, NULL) == SQLITE_OK) return 0;
    aviso("Error SQL: %s", sqlite3_errmsg(db));
    return 1;
}

/*!
 * @brief Crea tablas auxiliares sin cambiar el historial original.
 * @param db Conexion abierta.
 * @return 0 exito, 1 error.
 */
int notas_preparar(sqlite3 *db)
{
    return ejecutar(db,
        "CREATE TABLE IF NOT EXISTS notas ("
        "medicion_id INTEGER PRIMARY KEY REFERENCES registros(id),"
        "texto TEXT NOT NULL CHECK(length(texto) BETWEEN 1 AND 200));"
        "CREATE TABLE IF NOT EXISTS auditoria_notas ("
        "id INTEGER PRIMARY KEY, medicion_id INTEGER NOT NULL,"
        "accion TEXT NOT NULL CHECK(accion IN ('CREAR','EDITAR','BORRAR')),"
        "fecha TEXT NOT NULL DEFAULT (datetime('now','localtime')));");
}

/*!
 * @brief Inserta, modifica o elimina una nota y guarda el evento de auditoria.
 * @param db Conexion abierta.
 * @param accion Operacion solicitada.
 * @param id Identificador de una medicion valida.
 * @param texto Contenido nuevo o NULL al borrar.
 * @return 0 exito, 1 error SQL, 2 operacion no aplicable.
 */
int notas_cambiar(sqlite3 *db, AccionNota accion, sqlite3_int64 id, const char *texto)
{
    sqlite3_stmt *st = NULL;
    const char *sql, *nombre;
    int rc;
    int resultado = 1;
    if (id <= 0) return 2;
    if (accion != NOTA_BORRAR) {
        if (!texto || !*texto || strlen(texto) > NOTA_MAX) return 2;
        const char *p = texto;
        while (isspace((unsigned char)*p)) ++p;
        if (!*p) return 2;
    }
    switch (accion) {
    case NOTA_CREAR:
        sql = "INSERT INTO notas(medicion_id,texto) "
              "SELECT id,?2 FROM registros WHERE id=?1 AND evento='MEDICION' "
              "AND fallo=0 AND nivel IS NOT NULL AND NOT EXISTS "
              "(SELECT 1 FROM notas WHERE medicion_id=?1);";
        nombre = "CREAR"; break;
    case NOTA_EDITAR:
        sql = "UPDATE notas SET texto=?2 WHERE medicion_id=?1;";
        nombre = "EDITAR"; break;
    case NOTA_BORRAR:
        sql = "DELETE FROM notas WHERE medicion_id=?1;";
        nombre = "BORRAR"; break;
    default: return 2;
    }
    // Una transaccion agrupa el cambio y la auditoria: ambos o ninguno.
    if (ejecutar(db, "BEGIN IMMEDIATE;")) return 1;
    rc = sqlite3_prepare_v2(db, sql, -1, &st, NULL);
    if (rc == SQLITE_OK) rc = sqlite3_bind_int64(st, 1, id);
    if (rc == SQLITE_OK && accion != NOTA_BORRAR)
        rc = sqlite3_bind_text(st, 2, texto, -1, SQLITE_TRANSIENT);
    if (rc == SQLITE_OK) rc = sqlite3_step(st);
    if (rc != SQLITE_DONE) goto error;
    sqlite3_finalize(st); st = NULL;
    // Una fila no encontrada no debe crear una auditoria falsa.
    if (sqlite3_changes(db) != 1) { resultado = 2; goto revertir; }
    rc = sqlite3_prepare_v2(db,
        "INSERT INTO auditoria_notas(medicion_id,accion) VALUES(?,?);", -1, &st, NULL);
    if (rc == SQLITE_OK) rc = sqlite3_bind_int64(st, 1, id);
    if (rc == SQLITE_OK) rc = sqlite3_bind_text(st, 2, nombre, -1, SQLITE_STATIC);
    if (rc == SQLITE_OK) rc = sqlite3_step(st);
    if (rc != SQLITE_DONE) goto error;
    sqlite3_finalize(st); st = NULL;
    if (ejecutar(db, "COMMIT;")) goto revertir;
    return 0;
error:
    aviso("Cambio de nota %lld: %s", (long long)id, sqlite3_errmsg(db));
    sqlite3_finalize(st);
revertir:
    if (!sqlite3_get_autocommit(db) && ejecutar(db, "ROLLBACK;")) return 1;
    return resultado;
}

/*!
 * @brief Consulta las notas asociadas a mediciones.
 * @param db Conexion abierta.
 * @return 0 exito, 1 error.
 */
int notas_listar(sqlite3 *db)
{
    sqlite3_stmt *st = NULL;
    int rc = sqlite3_prepare_v2(db,
        "SELECT n.medicion_id,r.nivel,n.texto FROM notas n "
        "JOIN registros r ON r.id=n.medicion_id ORDER BY n.medicion_id;", -1, &st, NULL);
    int filas = 0;
    if (rc == SQLITE_OK) {
        puts("\n--- OBSERVACIONES ---");
        while ((rc = sqlite3_step(st)) == SQLITE_ROW) {
            printf("ID %lld | %.2f%% | %s\n", (long long)sqlite3_column_int64(st,0),
                sqlite3_column_double(st,1), (const char *)sqlite3_column_text(st,2));
            ++filas;
        }
        if (!filas && rc == SQLITE_DONE) puts("No hay observaciones.");
    }
    if (rc != SQLITE_DONE) aviso("Error de consulta: %s", sqlite3_errmsg(db));
    sqlite3_finalize(st);
    return rc == SQLITE_DONE ? 0 : 1;
}

/*!
 * @brief Lee una linea y descarta el exceso de caracteres.
 * @param buf Destino.
 * @param cap Capacidad del destino.
 * @return 1 linea valida, 0 entrada larga, -1 fin de entrada.
 */
static int linea(char *buf, int cap)
{
    if (!fgets(buf, cap, stdin)) return -1;
    char *fin = strchr(buf, '\n');
    if (fin) { *fin = '\0'; return 1; }
    if (feof(stdin)) return 1;
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
    puts("Entrada demasiado larga.");
    return 0;
}

/*!
 * @brief Convierte una cadena a entero sin aceptar tokens adicionales.
 * @param s Cadena de entrada.
 * @param n Puntero al resultado.
 * @return 1 valido, 0 invalido.
 */
static int entero(const char *s, long long *n)
{
    char *fin;
    errno = 0;
    long long v = strtoll(s, &fin, 10);
    if (fin == s || errno == ERANGE) return 0;
    while (isspace((unsigned char)*fin)) ++fin;
    if (*fin) return 0;
    *n = v;
    return 1;
}

/*!
 * @brief Permite administrar notas sin modificar las mediciones.
 * @param db Conexion abierta.
 * @return 0 salida normal, 1 error SQL.
 */
int notas_menu(sqlite3 *db)
{
    char buf[NOTA_MAX + 2];
    long long op, id;
    if (notas_preparar(db)) return 1;
    for (;;) {
        puts("\n--- OBSERVACIONES DE MEDICIONES ---\n1. Crear\n2. Consultar\n3. Editar\n4. Eliminar\n0. Volver");
        printf("Opcion: "); fflush(stdout);
        int leido = linea(buf, sizeof buf);
        if (leido < 0) return 0;
        if (!leido || !entero(buf, &op) || op < 0 || op > 4) {
            puts("Opcion invalida."); continue;
        }
        if (!op) return 0;
        if (op == 2) { if (notas_listar(db)) return 1; continue; }
        printf("ID de medicion: "); fflush(stdout);
        leido = linea(buf, sizeof buf);
        if (leido < 0) return 0;
        if (!leido || !entero(buf, &id) || id <= 0) { puts("ID invalido."); continue; }
        const char *texto = NULL;
        AccionNota accion = op == 1 ? NOTA_CREAR : op == 3 ? NOTA_EDITAR : NOTA_BORRAR;
        if (accion == NOTA_BORRAR) {
            printf("Eliminar solo la observacion? (S/N): "); fflush(stdout);
            leido = linea(buf, sizeof buf);
            if (leido < 0) return 0;
            if (!leido || strlen(buf) != 1 || toupper((unsigned char)buf[0]) != 'S') {
                puts("Operacion cancelada."); continue;
            }
        } else {
            printf("Observacion (maximo %d bytes): ", NOTA_MAX); fflush(stdout);
            leido = linea(buf, sizeof buf);
            if (leido < 0) return 0;
            if (!leido) continue;
            texto = buf;
        }
        int rc = notas_cambiar(db, accion, (sqlite3_int64)id, texto);
        if (rc == 1) return 1;
        if (rc == 2) puts("Cambio no aplicado: revise el ID, el texto o si ya existe una nota.");
        else puts("Operacion confirmada.");
    }
}
