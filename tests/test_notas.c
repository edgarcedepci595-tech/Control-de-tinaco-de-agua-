/* Programacion para Mecatronicos - ITLA
 * Nombre: Edgar Carrero | Matricula: 2026-0267
 * Seccion: Miercoles C3 2026 | Practica: Proyecto Final
 * Fecha: 10/12/2026
 * Link Practica: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Pruebas propuestas con asistencia de IA.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "notas.h"

/*!
 * @brief Consulta un valor entero para comprobar resultados.
 * @param db Conexion de pruebas.
 * @param sql Consulta SELECT fija.
 * @return Valor de la primera columna.
 */
static int valor(sqlite3 *db, const char *sql)
{
    sqlite3_stmt *st = NULL;
    assert(sqlite3_prepare_v2(db,sql,-1,&st,NULL)==SQLITE_OK);
    assert(sqlite3_step(st)==SQLITE_ROW);
    int n=sqlite3_column_int(st,0);
    sqlite3_finalize(st);
    return n;
}

/*!
 * @brief Prueba CRUD, validacion y rollback en una base temporal.
 * @return 0 si pasan las pruebas.
 */
int main(void)
{
    sqlite3 *db = NULL;
    assert(sqlite3_open(":memory:",&db)==SQLITE_OK);
    assert(sqlite3_exec(db,"CREATE TABLE registros(id INTEGER PRIMARY KEY,nivel REAL,evento TEXT,fallo INTEGER);"
        "INSERT INTO registros VALUES(12,17,'MEDICION',0),(13,NULL,'FALLO SENSOR',1);",NULL,NULL,NULL)==SQLITE_OK);
    assert(notas_preparar(db)==0);
    assert(notas_preparar(db)==0);
    assert(notas_cambiar(db,NOTA_CREAR,12,"Nivel bajo")==0);
    assert(valor(db,"SELECT COUNT(*) FROM notas;")==1);
    assert(notas_cambiar(db,NOTA_CREAR,12,"Duplicado")==2);
    assert(notas_cambiar(db,NOTA_CREAR,13,"Sensor")==2);
    assert(notas_cambiar(db,NOTA_CREAR,99,"No existe")==2);
    assert(notas_cambiar(db,NOTA_EDITAR,12,"Revision de O'Brien")==0);
    assert(valor(db,"SELECT COUNT(*) FROM notas WHERE texto='Revision de O''Brien';")==1);
    assert(notas_listar(db)==0);
    // Provoca un error en el segundo paso para comprobar que el primero se revierte.
    assert(sqlite3_exec(db,"CREATE TRIGGER fallo_auditoria BEFORE INSERT ON auditoria_notas "
        "BEGIN SELECT RAISE(ABORT,'fallo simulado'); END;",NULL,NULL,NULL)==SQLITE_OK);
    assert(notas_cambiar(db,NOTA_EDITAR,12,"No debe guardarse")==1);
    assert(valor(db,"SELECT COUNT(*) FROM notas WHERE texto='Revision de O''Brien';")==1);
    assert(sqlite3_get_autocommit(db));
    assert(sqlite3_exec(db,"DROP TRIGGER fallo_auditoria;",NULL,NULL,NULL)==SQLITE_OK);
    assert(notas_cambiar(db,NOTA_BORRAR,12,NULL)==0);
    assert(valor(db,"SELECT COUNT(*) FROM notas;")==0);
    assert(valor(db,"SELECT COUNT(*) FROM registros;")==2);
    assert(valor(db,"SELECT COUNT(*) FROM auditoria_notas;")==3);
    assert(notas_cambiar(db,NOTA_BORRAR,12,NULL)==2);
    sqlite3_close(db);
    puts("Pruebas de notas: CRUD, validacion y rollback correctos.");
    return 0;
}
