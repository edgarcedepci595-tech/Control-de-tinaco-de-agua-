
# Sistema Automatizado de Control y Monitoreo del Nivel de Agua

## Información académica

- Institución: Instituto Tecnológico de Las Américas (ITLA)
- Asignatura: Programación para Mecatrónicos
- Estudiante: Edgar Carrero
- Matrícula: 2026-0267
- Profesor: Wilkins Cedano
- Sección: Miércoles C3 2026
- Actividad: Proyecto Final

## Descripción del proyecto

Sistema desarrollado en lenguaje C para simular, controlar y
monitorear el nivel de agua de un tinaco mediante una bomba.

El programa dispone de funcionamiento automático y manual,
protecciones de seguridad, simulación dinámica y almacenamiento
permanente de mediciones mediante SQLite.

## Objetivos

- Automatizar el control del nivel de agua.
- Simular el llenado y consumo del tinaco.
- Prevenir desbordamientos.
- Detectar fallos del sensor.
- Almacenar mediciones y eventos.
- Consultar historiales y estadísticas.

## Funcionamiento automático

| Nivel de agua | Estado de la bomba |
|---|---|
| Menor al 20 % | Encendida |
| Desde 20 % hasta menos de 90 % | Conserva su estado anterior |
| Igual o superior al 90 % | Apagada |
| Fallo del sensor | Apagada por seguridad |

El sistema utiliza un control por histéresis para evitar
encendidos y apagados frecuentes de la bomba.

## Funcionamiento manual

El usuario puede encender y apagar la bomba desde el menú.

Las protecciones permanecen activas incluso en modo manual,
impidiendo el encendido cuando existe un fallo del sensor
o se alcanza el límite máximo establecido.

## Parámetros de simulación

- Nivel inicial: 50 %.
- Entrada de agua: 8 puntos porcentuales por ciclo.
- Consumo: 3 puntos porcentuales por ciclo.
- Incremento neto con bomba encendida: 5 puntos por ciclo.
- Capacidad mínima: 0 %.
- Capacidad máxima: 100 %.

## Tecnologías utilizadas

- Lenguaje C.
- GCC.
- GNU Make.
- SQLite.
- Visual Studio Code.
- MSYS2.
- Git.
- GitHub.

## Estructura del proyecto

    Control-Nivel-Agua/
    |-- src/
    |   |-- main.c
    |   |-- control.c
    |   |-- control.h
    |   |-- sensor.c
    |   |-- sensor.h
    |   |-- datos.c
    |   |-- datos.h
    |-- lib/
    |   |-- sqlite/
    |       |-- sqlite3.c
    |       |-- sqlite3.h
    |-- Makefile
    |-- README.md
    |-- .gitignore

## Compilación en Windows

    mingw32-make

## Ejecución

    mingw32-make run

## Limpiar archivos compilados

    mingw32-make clean

## Menú principal

1. Consultar estado.
2. Activar modo automático.
3. Activar modo manual.
4. Encender bomba.
5. Apagar bomba.
6. Avanzar un ciclo.
7. Simular 35 ciclos.
8. Simular fallo del sensor.
9. Restablecer sensor.
10. Consultar historial.
11. Consultar estadísticas.
0. Salir.

## Base de datos

El programa genera automáticamente el archivo tinaco.db.

La base de datos almacena:

- Fecha y hora.
- Nivel de agua.
- Estado de la bomba.
- Modo de funcionamiento.
- Eventos.
- Alertas.

Los registros permanecen almacenados después de cerrar
el programa.

## Resultados de las pruebas

En una simulación de 35 ciclos se obtuvieron los siguientes
resultados:

| Indicador | Resultado |
|---|---|
| Mediciones válidas | 35 |
| Nivel mínimo | 17 % |
| Nivel máximo | 92 % |
| Nivel promedio | 54.29 % |
| Mediciones con bomba encendida | 15 |

También se verificaron el control manual, el apagado ante
fallos, el bloqueo de seguridad y la persistencia de datos.

## Limitaciones

El proyecto utiliza un sensor simulado y no controla
componentes físicos.

Cada ciclo representa un paso de simulación, no una unidad
de tiempo real.

El nivel inicial se restablece al iniciar el programa,
aunque el historial permanece almacenado.

## Uso de inteligencia artificial

Se utilizó ChatGPT como herramienta de asistencia para
la generación y revisión del código

## Github

https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-

## Quien lo hizo

Edgar Yosmar Carrero Peguero - 2026-0267

