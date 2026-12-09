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
#ifndef DATOS_H
#define DATOS_H
#include "sqlite3.h"
#include "control.h"

int datos_abrir(sqlite3 **db);
int datos_registrar(sqlite3 *db, const Sistema *sistema,
                    int automatico, const char *evento);
int datos_historial(sqlite3 *db);
int datos_estadisticas(sqlite3 *db);
void datos_cerrar(sqlite3 *db);
#endif
