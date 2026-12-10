# Sistema automatizado de control y monitoreo del nivel de agua

## Información académica

- Institución: Instituto Tecnológico de Las Américas (ITLA)
- Asignatura: Programación para Mecatrónicos
- Estudiante: Edgar Yosmar Carrero Peguero (Edgar Carrero)
- Matrícula: 2026-0267
- Profesor: Wilkins Cedano
- Sección: Miércoles C3 2026
- Actividad: Proyecto final
- Repositorio: https://github.com/edgarcedepci595-tech/Control-de-tinaco-de-agua-
- Rama ampliada: `ampliacion-final`; versión original conservada: `main` (`8d638b2`).

## Descripción y alcance

Simulación en C11 del nivel de agua de un tinaco y del control de una bomba. El programa combina control automático y manual, protección frente a lecturas inválidas, persistencia en SQLite, análisis de mediciones en C y demostraciones locales de HTTP y MQTT. No controla equipos físicos. La ampliación conserva la lógica de la propuesta original; la autorización académica de la simulación y de las ampliaciones debe corresponder al docente.

## Algoritmo de control

| Condición | Acción |
|---|---|
| Fallo o lectura inválida (no finita o fuera de 0–100 %) | Apagar bomba y conservar última lectura válida |
| Nivel menor al 20 % en automático | Encender bomba |
| Nivel desde 20 % hasta menos de 90 % en automático | Conservar estado anterior |
| Nivel igual o superior al 90 % | Apagar bomba, incluso en manual |

```mermaid
flowchart TD
    A[Obtener lectura simulada] --> B{Lectura inválida o fallo?}
    B -- Sí --> C[Apagar bomba y señalar fallo]
    B -- No --> D[Actualizar nivel]
    D --> E{Nivel >= 90%?}
    E -- Sí --> F[Apagar bomba]
    E -- No --> G{Modo automático?}
    G -- No --> H[Aplicar orden manual]
    G -- Sí --> I{Nivel menor al 20%?}
    I -- Sí --> J[Encender bomba]
    I -- No --> K[Conservar estado]
    C --> L[Registrar evento o medición según operación]
    F --> L
    H --> L
    J --> L
    K --> L
```

El sistema inicia a 50 %. Cada ciclo agrega 8 puntos porcentuales si la bomba está encendida y resta 3 por consumo. El nivel queda limitado a 0–100 %. La histéresis evita cambios frecuentes de estado. Debido al muestreo discreto, el nivel puede pasar de 87 % a 92 % antes de apagar la bomba. En modo manual las protecciones siguen activas.

## Requisitos y ejecución

Windows: GCC y GNU Make de MSYS2 UCRT64, `pkg-config` y libcurl con soporte MQTT. SQLite está incluido en `lib/sqlite/`. Python 3 y Eclipse Mosquitto son opcionales para las demostraciones de red. Git sirve para control de versiones, no para ejecutar el binario.

Verificar dependencias desde PowerShell con el entorno UCRT64 en PATH:

```powershell
gcc --version
mingw32-make --version
pkg-config --modversion libcurl
pkg-config --cflags --libs libcurl
& "C:\msys64\ucrt64\bin\curl.exe" --version
```

Compilar, ejecutar y probar:

```powershell
mingw32-make clean
mingw32-make
mingw32-make test
mingw32-make run
```

En Linux, con GCC, GNU Make, pkg-config y encabezados/biblioteca de libcurl instalados, utilizar `make clean`, `make`, `make test` y `make run`. Para MQTT, comprobar que el libcurl utilizado admita ese protocolo. La limpieza no elimina la base de datos. El archivo `tinaco.db` se crea en el directorio de ejecución.

## Organización modular

| Archivo | Responsabilidad |
|---|---|
| `src/main.c` | Menú, validación de entrada, coordinación de módulos |
| `src/control.c`, `.h` | Estado, histéresis y protecciones automáticas/manuales |
| `src/sensor.c`, `.h` | Simulación de llenado y consumo |
| `src/datos.c`, `.h` | SQLite, mediciones, eventos, historial y estadísticas |
| `src/analisis.c`, `.h` | Vector de registros, estructura anidada, matriz 2x2, recursividad, ordenamiento por inserción y búsqueda binaria |
| `src/notas.c`, `.h` | CRUD de observaciones y auditoría transaccional |
| `src/red.c`, `.h` | HTTP GET/POST y callback de respuesta |
| `src/mqtt.c`, `.h` | Publicación y suscripción MQTT con libcurl |
| `lib/sqlite/` | Biblioteca SQLite de terceros incluida como código fuente |
| `tests/` | Pruebas de control, análisis y notas, y servidor HTTP local |
| `Makefile` | Compilación reproducible y ejecución de pruebas |

## Menú principal

| Opción | Función |
|---|---|
| 1 | Consultar estado |
| 2 | Activar modo automático |
| 3 | Activar modo manual |
| 4 | Encender bomba (modo manual) |
| 5 | Apagar bomba (modo manual) |
| 6 | Avanzar un ciclo |
| 7 | Simular 35 ciclos |
| 8 | Simular fallo del sensor |
| 9 | Restablecer sensor |
| 10 | Consultar historial (hasta 20 eventos recientes) |
| 11 | Consultar estadísticas de mediciones válidas |
| 12 | Analizar hasta 100 mediciones válidas recientes en C |
| 13 | Buscar medición por ID: búsqueda binaria y consulta SQL de respaldo |
| 14 | Crear, consultar, editar y eliminar observaciones |
| 15 | Consultar configuración HTTP informativa |
| 16 | Enviar estado HTTP |
| 17 | Publicar estado MQTT |
| 18 | Escuchar mensajes MQTT hasta 15 segundos |
| 0 | Salir y apagar la bomba simulada |

## SQLite y análisis de datos

`registros` conserva la fecha, nivel, bomba, modo, fallo, evento y alerta. Durante un fallo se almacena nivel NULL. El historial persiste al reiniciar; el estado inicial del tinaco no se recupera de la base de datos.

`notas` asocia una observación a una medición válida; `auditoria_notas` registra las operaciones. Se usan consultas preparadas, parámetros enlazados y transacciones BEGIN IMMEDIATE, COMMIT y ROLLBACK. El DELETE se aplica a observaciones, no a las mediciones.

El módulo de análisis utiliza un arreglo unidimensional de registros `Medicion` con estado anidado, una matriz de frecuencias por modo y bomba, suma recursiva con caso base n=0, inserción por nivel o ID y búsqueda binaria. La ventana de 100 mediciones limita la profundidad recursiva y el tamaño del arreglo. El promedio SQL abarca todo el historial válido; el promedio en C solo la ventana reciente, por lo que pueden diferir.

## Demostración HTTP local

En una terminal adicional:

```powershell
python tests/servidor_http.py
```

Usar la opción 15 para `GET http://127.0.0.1:8765/api/config` (HTTP 200), y la 16 para `POST /api/mediciones` (HTTP 201). Se transmite JSON con nivel, bomba, modo y fallo. Si el sensor falla, el nivel se envía como `null`. La configuración recibida no altera los umbrales locales. Detener el servidor y repetir la opción 16 para comprobar el manejo de errores. El servidor es un receptor de demostración: imprime mediciones y no constituye una base de datos remota.

## Demostración MQTT local

En otra terminal, iniciar Mosquitto en modo local:

```powershell
& "C:\Program Files\mosquitto\mosquitto.exe" -v -p 18883
```

Opción 17: publica JSON en `mqtt://127.0.0.1:18883/tinaco/estado`. Opción 18: escucha `tinaco/mensajes` durante un máximo de 15 segundos. Para probarla, preparar en una tercera terminal y ejecutar después de seleccionar 18:

```powershell
& "C:\msys64\ucrt64\bin\curl.exe" -d "Revision remota OK|" mqtt://127.0.0.1:18883/tinaco/mensajes
```

El delimitador `|` forma parte del protocolo de demostración, que acepta mensajes ASCII de hasta 200 bytes de contenido. Los mensajes recibidos son informativos y no ejecutan órdenes de control. MQTT utiliza QoS 0, sin confirmación de entrega al suscriptor. El broker y el servidor se usan exclusivamente en loopback; no se requieren credenciales ni acceso al servidor del docente.

## Pruebas y resultados

`make test` (o `mingw32-make test`) ejecuta tres programas de pruebas sin servidores de red. El mensaje de fallo simulado en las pruebas de notas es intencional y verifica ROLLBACK. Las pruebas de notas utilizan una base en memoria; no alteran el historial real.

Resultados observados en una base recién creada tras una simulación automática de 35 ciclos:

| Indicador | Resultado |
|---|---|
| Mediciones válidas | 35 |
| Nivel mínimo | 17 % |
| Nivel máximo | 92 % |
| Nivel promedio | 54.29 % |
| Mediciones con bomba encendida | 15 |
| Ciclo de encendido | 11 |
| Ciclo de apagado | 26 |
| Nivel final | 65 % |

En Windows se verificaron análisis, CRUD, rollback, HTTP 200/201, fallo de conexión, publicación y suscripción MQTT, y espera sin mensajes. La revisión de `f47140e` en Linux comprobó compilación limpia, pruebas de análisis/notas, simulación, HTTP local y continuidad de operación sin servidor o broker. Los resultados acumulados de una base usada anteriormente pueden ser distintos.

## Relación con la asignatura

Aplica tipos, operadores, condicionales, switch, ciclos, funciones, parámetros por valor y referencia, punteros, cadenas, arreglos de registros, matrices, estructuras anidadas, recursividad, ordenamiento, búsqueda y modularidad. Utiliza `stdio.h`, `stdlib.h`, `ctype.h`, `assert.h`, `stdarg.h`, `time.h`, `string.h` y `math.h`, además de SQLite y libcurl. El diagrama anterior documenta el algoritmo. No implementa clases u objetos nativos de C++, ni todas las variantes de cada tema; no se afirma una cobertura oficial del 100 %.

## Limitaciones

Simulación discreta, no control en tiempo real. No hay hardware, servidor externo, TLS, autenticación, reintentos automáticos ni cola persistente de publicaciones. Las solicitudes son síncronas y limitadas por tiempo; durante una espera el menú no procesa ciclos, pero vuelve al control local al terminar. No es un sistema de producción ni una implementación de seguridad industrial.

## Fuentes y asistencia

Materiales del curso: syllabus de Programming for Mechatronics; El lenguaje C: elementos básicos del lenguaje; tutorial interactivo SQLite en C con VS Code (CRUD); tutorial interactivo libcurl para Mecatrónica; prácticas de algoritmos y telemetría. SQLite es una dependencia de terceros incluida en `lib/sqlite/` y no código de autoría propia.

Se utilizó ChatGPT para asistencia en la generación, ampliación, revisión y documentación del código y de las pruebas. El estudiante debe comprender, verificar y explicar la implementación. El uso académico de esta versión ampliada está sujeto a las condiciones del profesor; la declaración de asistencia no sustituye su autorización.
