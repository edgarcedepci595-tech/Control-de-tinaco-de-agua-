/* Programacion para Mecatronicos - ITLA
 * Nombre: Edgar Carrero | Matricula: 2026-0267
 * Seccion: Miercoles C3 2026 | Practica: Proyecto Final
 * Fecha: 10/12/2026
 * Link Practica: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Borrador con asistencia de IA; revisar antes de entregar.
 */
#ifndef RED_H
#define RED_H
#include "control.h"

/** @brief Consulta configuracion local sin modificar limites de seguridad.
 * @return 0 si tiene exito, 1 ante error. */
int red_configuracion(void);
/** @brief Envia el estado simulado al servidor local.
 * @param sistema Estado actual.
 * @param automatico 1 automatico, 0 manual.
 * @return 0 si tiene exito, 1 ante error. */
int red_enviar(const Sistema *sistema, int automatico);
#endif
