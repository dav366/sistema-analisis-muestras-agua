# Arquitectura del sistema de análisis de muestras de agua

## 1. Descripción general

El sistema de análisis de muestras de agua será una aplicación de consola desarrollada principalmente en lenguaje C. Su finalidad será registrar muestras procedentes de diferentes fuentes, almacenar los resultados de sus análisis, evaluar los parámetros registrados y generar informes.

El programa estará organizado mediante módulos independientes, con responsabilidades específicas para facilitar su desarrollo, mantenimiento y ampliación.

## 2. Arquitectura modular

El programa estará compuesto por los siguientes módulos:

| Módulo | Responsabilidad |
|---|---|
| main | Controlar el flujo principal y los menús. |
| muestras | Registrar, modificar, consultar y buscar muestras. |
| analisis | Gestionar los resultados fisicoquímicos, químicos y microbiológicos. |
| diagnostico | Evaluar los resultados utilizando criterios de referencia. |
| informes | Presentar y generar informes de análisis. |
| almacenamiento | Guardar, recuperar y actualizar los registros. |
| utilidades | Proporcionar funciones auxiliares y validaciones. |

Cada módulo tendrá un archivo de implementación `.c` y su correspondiente archivo de cabecera `.h`, cuando corresponda.

## 3. Organización de los datos

La información se organizará mediante estructuras (`struct`) que representarán las muestras, sus resultados y los criterios de evaluación.

Se distinguirán los parámetros analizados de aquellos que no hayan sido registrados. Los datos ausentes no serán interpretados como valores iguales a cero.

Los resultados estarán organizados en tres grupos:

- Análisis fisicoquímico general.
- Análisis de composición química.
- Análisis microbiológico.

Los módulos químicos y microbiológicos permitirán registrar componentes individuales o conjuntos de componentes.

## 4. Almacenamiento de información

El sistema conservará los registros entre ejecuciones mediante archivos CSV.

Se utilizarán inicialmente dos archivos:

- `muestras.csv`: información general e identificación de las muestras.
- `resultados.csv`: parámetros analizados, valores, unidades y estados de los resultados.

El módulo de almacenamiento será responsable de las operaciones de lectura y escritura.

Los archivos de datos reales permanecerán fuera del control de versiones de Git.

## 5. Diagnóstico de resultados

El módulo de diagnóstico comparará los resultados registrados con criterios de referencia documentados.

Se identificarán resultados dentro de los criterios, resultados que requieran revisión, parámetros no analizados y análisis incompletos.

La evaluación considerará el origen y el uso previsto del agua. El programa no declarará que una muestra es potable cuando no disponga de las pruebas y referencias normativas necesarias.

## 6. Pruebas automatizadas

El proyecto incorporará pruebas automatizadas mediante archivos JSON y un programa ejecutor desarrollado en Python.

Los archivos JSON contendrán los datos de entrada y los resultados esperados para diferentes escenarios de prueba.

El programa `evaluar.py` ejecutará el programa compilado en C, proporcionará los datos correspondientes y verificará las respuestas obtenidas.

Las pruebas abarcarán el registro de muestras, los módulos de análisis, los diagnósticos y el almacenamiento.

Python tendrá únicamente la función de automatizar y evaluar las pruebas. La lógica principal del sistema permanecerá implementada en C.

## 7. Tecnologías y conceptos de programación

El desarrollo utilizará principalmente:

- Lenguaje C para la implementación del sistema.
- Archivos CSV para la persistencia de los registros.
- JSON para definir los casos de prueba.
- Python para automatizar la ejecución de pruebas.
- Git y GitHub para el control de versiones.

Se aplicarán variables, constantes, operadores, condiciones, ciclos, funciones, arreglos, matrices, estructuras, apuntadores, búsquedas y ordenamientos.

## 8. Organización del desarrollo

El proyecto se desarrollará progresivamente, comenzando por la definición de las estructuras de datos y los módulos principales.

Cada etapa incluirá comprobaciones y pruebas antes de continuar. Se realizarán commits periódicos para conservar un historial organizado de los avances y facilitar el seguimiento del desarrollo.
