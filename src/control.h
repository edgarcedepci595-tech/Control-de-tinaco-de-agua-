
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
