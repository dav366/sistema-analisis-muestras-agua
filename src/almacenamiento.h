
#ifndef ALMACENAMIENTO_H
#define ALMACENAMIENTO_H

#include "tipos.h"
#include "muestras.h"

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Declaraciones del módulo de almacenamiento persistente.
 * ============================================================ */

/* ============================================================
 *  1. CONSTANTES
 * ============================================================ */

#define ARCHIVO_MUESTRAS "data/muestras.csv"
#define ARCHIVO_RESULTADOS "data/resultados.csv"

/* ============================================================
 *  2. ESTADOS DE OPERACIÓN
 * ============================================================ */

typedef enum {
    ALMACENAMIENTO_OK,
    ALMACENAMIENTO_ERROR_ARGUMENTO,
    ALMACENAMIENTO_ERROR_APERTURA,
    ALMACENAMIENTO_ERROR_LECTURA,
    ALMACENAMIENTO_ERROR_ESCRITURA,
    ALMACENAMIENTO_FORMATO_INVALIDO,
    ALMACENAMIENTO_DATOS_INVALIDOS
} EstadoAlmacenamiento;

/* ============================================================
 *  3. DECLARACIONES DE FUNCIONES
 * ============================================================ */

/* Guarda las muestras y sus respectivos resultados en CSV. */
EstadoAlmacenamiento almacenamiento_guardar(
    const Muestra muestras[],
    const AnalisisMuestra analisis[],
    int cantidad
);

/* Recupera las muestras y sus resultados desde los archivos CSV. */
EstadoAlmacenamiento almacenamiento_cargar(
    Muestra muestras[],
    AnalisisMuestra analisis[],
    int *cantidad
);

/* Devuelve una descripción del estado de almacenamiento. */
const char *almacenamiento_estado_texto(
    EstadoAlmacenamiento estado
);

#endif /* ALMACENAMIENTO_H */
