
# Sistema de análisis de muestras de agua

**Estudiante:** Omar David Guzman Guerrero  
**Matrícula:** 2024-1884  
**Asignatura:** Programación para Mecatrónicos  
**Período:** C3-2026  
**Lenguaje:** C11

Aplicación de consola desarrollada en lenguaje C para registrar, administrar y analizar muestras de agua procedentes de distintas fuentes. El sistema permite almacenar resultados de laboratorio, compararlos con criterios de referencia, generar diagnósticos y producir informes.

## 1. Descripción del proyecto

El sistema permite gestionar muestras provenientes de ríos, lagos, pozos, cisternas y sistemas de agua potable.

Cada muestra puede contener resultados de parámetros fisicoquímicos, químicos y microbiológicos. Estos resultados se comparan con criterios de referencia previamente definidos para identificar valores dentro o fuera de los límites establecidos, parámetros sin referencia y datos pendientes de análisis.

Los resultados son introducidos a partir de mediciones realizadas externamente. El programa no realiza mediciones físicas ni sustituye los análisis de laboratorio.

## 2. Funcionalidades

- Registro, consulta, búsqueda y eliminación de muestras.
- Administración de resultados de análisis.
- Manejo de parámetros analizados, no analizados y no aplicables.
- Evaluación de resultados mediante criterios de referencia.
- Clasificación del diagnóstico general de cada muestra.
- Generación de informes en archivos.
- Almacenamiento y recuperación de información mediante archivos CSV.
- Ejecución de pruebas unitarias.
- Evaluación automatizada de casos de prueba definidos en archivos JSON.

## 3. Parámetros evaluados

El sistema contempla 22 parámetros distribuidos en tres grupos:

**Fisicoquímicos**
- Temperatura.
- pH.
- Turbidez.
- Oxígeno disuelto.
- Conductividad.
- Sólidos disueltos totales (TDS).

**Químicos**
- Calcio.
- Magnesio.
- Hierro.
- Cobre.
- Mercurio.
- Plomo.
- Arsénico.
- Aluminio.
- Cloro residual.
- Nitratos.
- Sulfatos.

**Microbiológicos**
- Escherichia coli (E. coli).
- Coliformes.
- Enterococos.
- Cianobacterias.
- Microcistinas.

## 4. Estructura del proyecto

```text
sistema-analisis-muestras-agua/
│
├── docs/
│   ├── arquitectura.md
│   └── propuesta/
│       └── Propuesta.pdf
│
├── src/
│   ├── main.c
│   ├── tipos.h
│   ├── muestras.c
│   ├── muestras.h
│   ├── analisis.c
│   ├── analisis.h
│   ├── diagnostico.c
│   ├── diagnostico.h
│   ├── informes.c
│   ├── informes.h
│   ├── almacenamiento.c
│   └── almacenamiento.h
│
├── tests/
│   ├── ejecutar_pruebas.c
│   ├── evaluar.py
│   ├── json/
│   │   ├── caso_01.json
│   │   ├── caso_02.json
│   │   ├── ...
│   │   └── caso_10.json
│   │
│   └── unitarias/
│       ├── prueba_tipos.c
│       ├── prueba_muestras.c
│       ├── prueba_analisis.c
│       ├── prueba_diagnostico.c
│       ├── prueba_informes.c
│       └── prueba_almacenamiento.c
│
└── README.md
```

## 5. Tecnologías y conceptos utilizados

- Lenguaje C estándar C11.
- Compilador GCC.
- Python 3 para automatización de pruebas.
- Archivos JSON para definir casos de prueba.
- Archivos CSV para almacenamiento de información.

Se aplicaron conceptos de programación como:

- Variables, constantes y operadores.
- Estructuras condicionales y ciclos.
- Funciones y modularización.
- Arreglos y matrices.
- Estructuras (`struct`) y enumeraciones (`enum`).
- Punteros.
- Búsqueda y ordenamiento.
- Manejo de archivos.
- Validación de datos y control de errores.

## 6. Compilación y ejecución

Se requiere GCC con soporte para C11.

Desde el directorio principal del proyecto, ejecutar:

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 \
src/main.c src/muestras.c src/analisis.c \
src/diagnostico.c src/informes.c src/almacenamiento.c \
-o /tmp/sistema_agua -lm
```

Para iniciar el programa:

```bash
/tmp/sistema_agua
```

## 7. Pruebas unitarias

El proyecto contiene seis pruebas unitarias independientes para verificar el funcionamiento de sus módulos.

Para compilar y ejecutar todas las pruebas:

```bash
for archivo in tests/unitarias/*.c; do
    nombre=$(basename "$archivo" .c)

    echo "============================================"
    echo "Ejecutando: $nombre"
    echo "============================================"

    gcc -Wall -Wextra -Wpedantic -std=c11 \
        "$archivo" \
        src/muestras.c \
        src/analisis.c \
        src/diagnostico.c \
        src/informes.c \
        src/almacenamiento.c \
        -o "/tmp/$nombre" -lm || break

    "/tmp/$nombre" || break
done
```

**Resultados obtenidos:**

| Módulo | Pruebas correctas |
|---|---:|
| Almacenamiento | 29 |
| Análisis | 18 |
| Diagnóstico | 22 |
| Informes | 35 |
| Muestras | 9 |
| Tipos | Verificación correcta |

**Total: 113 pruebas aprobadas y 0 fallidas**, además de la verificación satisfactoria de las estructuras de datos.

## 8. Pruebas automatizadas con JSON y Python

El proyecto incorpora diez casos de prueba definidos en archivos JSON. Estos permiten verificar diferentes situaciones, como:

- Resultados dentro de los criterios de referencia.
- Valores inferiores y superiores a los límites.
- Combinaciones de resultados correctos e incorrectos.
- Parámetros no analizados.
- Parámetros no aplicables.
- Parámetros sin criterios de referencia.
- Evaluaciones fisicoquímicas, químicas y microbiológicas.

Para ejecutar la evaluación automatizada:

```bash
python3 tests/evaluar.py
```

El script Python prepara los datos, ejecuta el programa de pruebas desarrollado en C y compara los resultados obtenidos con los valores esperados.

**Resultado obtenido:**
- Casos ejecutados: 10.
- Aprobados: 10.
- Fallidos: 0.

La lógica de análisis y diagnóstico permanece implementada en C. Python se utiliza exclusivamente para automatizar la ejecución y evaluación de los casos.

## 9. Consideraciones

Los criterios utilizados en los casos de prueba son simulados y sirven para verificar el funcionamiento del programa. No representan necesariamente límites establecidos por una normativa oficial.

El diagnóstico generado es una herramienta de apoyo para interpretar los resultados registrados. No constituye una certificación sanitaria ni garantiza por sí solo la potabilidad del agua.

## 10. Historial de commits

- `05753c9` | 01/12/2026 23:32 | Preparando la estructura inicial del proyecto
- `cbe5fe1` | 01/12/2026 23:42 | Creando .gitkeep
- `d43b8fa` | 01/12/2026 23:45 | Incorporando la propuesta inicial del proyecto
- `7e5c23e` | 01/12/2026 23:45 | Eliminando el .gitkeep
- `8ee55c0` | 02/12/2026 18:04 | Documentando la arquitectura inicial del sistema
- `8f31e75` | 02/12/2026 18:28 | Definiendo las estructuras de datos del sistema
- `19b99d6` | 02/12/2026 19:56 | Verificando las estructuras de datos del sistema
- `7d4da65` | 02/12/2026 20:58 | Implementando la administración de muestras
- `e10c163` | 02/12/2026 21:51 | Implementando el módulo de análisis de resultados
- `ea62332` | 02/12/2026 23:03 | Corrigiendo la validación de muestras
- `0712418` | 03/12/2026 00:08 | Fortaleciendo las pruebas del módulo de análisis
- `b2e9051` | 03/12/2026 00:42 | Preparando la interfaz del módulo de almacenamiento
- `569ff28` | 03/12/2026 00:54 | Validando los datos del almacenamiento persistente
- `053f525` | 03/12/2026 03:25 | Implementando el almacenamiento persistente
- `88dddcb` | 04/12/2026 00:24 | Definiendo la interfaz del diagnóstico
- `fad9af5` | 04/12/2026 00:25 | Implementando el módulo de diagnóstico
- `4d330c0` | 04/12/2026 00:34 | Validando el módulo de diagnóstico
- `a963c52` | 04/12/2026 00:41 | Definiendo la interfaz del módulo de informes
- `477a325` | 04/12/2026 01:08 | Validando el módulo de informes
- `6623200` | 06/12/2026 15:50 | Preparando la estructura del programa principal
- `ffb4de1` | 06/12/2026 16:04 | Implementando el menú principal del sistema
- `95a3c73` | 06/12/2026 17:28 | Implementando la navegación de los submenús
- `8527279` | 06/12/2026 20:37 | Integrando los menús de diagnóstico e informes
- `31256b8` | 06/12/2026 22:22 | Incorporando ordenamiento alfabético de muestras
- `157eccb` | 06/12/2026 22:55 | Reorganizando las pruebas unitarias
- `aeef194` | 06/12/2026 22:57 | Implementando el ejecutor de pruebas automatizadas
- `492e7b5` | 06/12/2026 23:17 | Agregando casos de prueba automatizados
- `0b7d459` | 06/12/2026 23:36 | Implementando la evaluación automatizada con Python
- `6093d43` | 06/12/2026 23:37 | Normalizando los finales de línea del evaluador
- `6e1500a` | 06/12/2026 23:57 | Documentando el proyecto en el README
