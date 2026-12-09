

/********************************************************/
/* Programacion para Mecatronicos                       */
/* Nombre: Edgar Carrero                                */
/* Matricula: 2026-0267                                  */
/* Seccion: Miercoles C3 2026                            */
/* Practica: Proyecto Final                             */
/* Fecha: 09/12/2026                                    */
/* Link Practica:                                       */
/* https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua- */
/********************************************************/

#ifndef CONTROL_H
#define CONTROL_H

#define NIVEL_MINIMO 20.0
#define NIVEL_MAXIMO 90.0

typedef struct
{
    double nivel;
    int bomba;
    int fallo_sensor;
} Sistema;

void inicializar_sistema(Sistema *sistema);

void control_automatico(Sistema *sistema,
                        double nivel,
                        int fallo);

void control_manual(Sistema *sistema,
                    double nivel,
                    int fallo,
                    int encender);

#endif
