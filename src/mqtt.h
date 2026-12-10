/* ITLA - Programacion para Mecatronicos
 * Edgar Carrero | 2026-0267 | Miercoles C3 2026 | Proyecto Final
 * 10/12/2026 | https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
 * Ampliacion con asistencia de IA, pendiente de revision.
 */
#ifndef TINACO_MQTT_H
#define TINACO_MQTT_H
#include "control.h"
/** @brief Publica el estado simulado en MQTT QoS 0.
 * @param sistema Estado del tinaco.
 * @param automatico Modo actual.
 * @return 0 si se envio, 1 si falla. */
int mqtt_publicar(const Sistema *sistema, int automatico);
/** @brief Escucha un mensaje de diagnostico durante un maximo de 15 segundos.
 * @return 0 si recibe un mensaje valido, 1 si no. */
int mqtt_suscribir(void);
#endif
