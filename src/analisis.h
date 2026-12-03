
#ifndef ANALISIS_H
#define ANALISIS_H

#include "tipos.h"

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Declaraciones del módulo de análisis de resultados.
 * ============================================================ */

/* ============================================================
 *  1. ESTADOS DE OPERACIÓN
 * ============================================================ */
typedef enum {
    ANALISIS_OK,
    ANALISIS_ERROR_ARGUMENTO,
    ANALISIS_PARAMETRO_INVALIDO,
    ANALISIS_VALOR_INVALIDO,
    ANALISIS_UNIDAD_INVALIDA
} EstadoAnalisis;

/* ============================================================
 *  2. DECLARACIONES DE FUNCIONES
 * ============================================================ */

/* Inicializa los resultados de todos los parámetros. */
void analisis_inicializar(AnalisisMuestra *analisis);

/* Registra o actualiza el resultado de un parámetro. */
EstadoAnalisis analisis_registrar_resultado(
    AnalisisMuestra *analisis,
    Parametro parametro,
    double valor,
    const char *unidad
);

/* Consulta el resultado correspondiente a un parámetro. */
const ResultadoAnalisis *analisis_consultar(
    const AnalisisMuestra *analisis,
    Parametro parametro
);

/* Marca un parámetro como no aplicable. */
EstadoAnalisis analisis_marcar_no_aplica(
    AnalisisMuestra *analisis,
    Parametro parametro
);

#endif /* ANALISIS_H */
