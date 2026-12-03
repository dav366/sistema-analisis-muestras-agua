
#ifndef MUESTRAS_H
#define MUESTRAS_H

#include "tipos.h"

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Declaraciones del módulo de administración de muestras.
 * ============================================================ */

/* ============================================================
 *  1. CONSTANTES
 * ============================================================ */
#define MAX_MUESTRAS 100

/* ============================================================
 *  2. ESTADOS DE OPERACIÓN
 * ============================================================ */
typedef enum {
    MUESTRAS_OK,
    MUESTRAS_ERROR_ARGUMENTO,
    MUESTRAS_DATOS_INVALIDOS,
    MUESTRAS_LIMITE_ALCANZADO,
    MUESTRAS_CODIGO_DUPLICADO,
    MUESTRAS_NO_ENCONTRADA
} EstadoMuestras;

/* ============================================================
 *  3. DECLARACIONES DE FUNCIONES
 * ============================================================ */

/* Registra una nueva muestra si sus datos son válidos. */
EstadoMuestras muestras_registrar(
    Muestra muestras[],
    int *cantidad,
    const Muestra *nueva
);

/* Busca una muestra mediante su código identificador. */
const Muestra *muestras_buscar(
    const Muestra muestras[],
    int cantidad,
    const char *codigo
);

/* Elimina una muestra y reorganiza el arreglo. */
EstadoMuestras muestras_eliminar(
    Muestra muestras[],
    int *cantidad,
    const char *codigo
);

#endif /* MUESTRAS_H */
