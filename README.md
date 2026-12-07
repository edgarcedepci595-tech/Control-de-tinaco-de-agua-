
# Sistema de Control de Tinaco de Agua

## Datos del estudiante

- Nombre: Edgar Carrero
- Matricula: 2026-0267
- Asignatura: Programacion para Mecatronicos
- Profesor: Wilkins Cedano
- Seccion: Miercoles C3 2026
- Institucion: ITLA

## Descripcion del proyecto

Sistema automatizado desarrollado en lenguaje C
para simular el control y monitoreo del nivel
de agua de un tinaco.

## Funcionamiento

- Nivel inferior al 20%: encender la bomba.
- Nivel entre 20% y 90%: mantener su estado.
- Nivel igual o superior al 90%: apagar la bomba.
- Fallo del sensor: apagar la bomba por seguridad.

## Herramientas

- Lenguaje C11.
- Visual Studio Code.
- Compilador GCC.
- SQLite.
- Git y GitHub.

## Estado del desarrollo

- Control automatico implementado y probado.
- Compilacion sin errores ni advertencias.
- Control manual pendiente.
- Sensor dinamico pendiente.
- Registro de mediciones en SQLite pendiente.

## Compilacion inicial

gcc -std=c11 -Wall -Wextra src/main.c src/control.c -o control_agua.exe

## Asistencia de IA

Se utiliza ChatGPT como herramienta de apoyo
para la programacio.
