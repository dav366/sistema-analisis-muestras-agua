#ifndef DIAGNOSTICO_H
#define DIAGNOSTICO_H

#include "tipos.h"

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Declaraciones del módulo de diagnóstico.
 * ============================================================ */


/* ============================================================
 *  1. ESTADOS DE EVALUACIÓN
 * ============================================================ */

typedef enum {
    PARAMETRO_DENTRO_REFERENCIA,
    PARAMETRO_FUERA_REFERENCIA,
    PARAMETRO_SIN_REFERENCIA,
    PARAMETRO_NO_ANALIZADO,
    PARAMETRO_NO_APLICA
} EstadoDiagnosticoParametro;


typedef enum {
    DIAGNOSTICO_COMPLETO,
    DIAGNOSTICO_INCOMPLETO,
    DIAGNOSTICO_FUERA_REFERENCIA
} EstadoDiagnosticoGeneral;


typedef enum {
    DIAGNOSTICO_OK,
    DIAGNOSTICO_ERROR_ARGUMENTO,
    DIAGNOSTICO_CRITERIO_INVALIDO,
    DIAGNOSTICO_CRITERIOS_DUPLICADOS,
    DIAGNOSTICO_RESULTADO_INVALIDO
} EstadoOperacionDiagnostico;


/* ============================================================
 *  2. ESTRUCTURAS DE RESULTADOS
 * ============================================================ */

typedef struct {
    Parametro parametro;
    double valor;
    EstadoDiagnosticoParametro estado;
} EvaluacionParametro;


typedef struct {
    EstadoDiagnosticoGeneral estado;

    int dentro_referencia;
    int fuera_referencia;
    int sin_referencia;
    int no_analizados;
    int no_aplicables;

    int total_evaluados;
} InformeDiagnostico;


/* ============================================================
 *  3. DECLARACIONES DE FUNCIONES
 * ============================================================ */

int diagnostico_criterio_valido(
    const CriterioReferencia *criterio
);

const CriterioReferencia *diagnostico_buscar_criterio(
    const CriterioReferencia criterios[],
    int cantidad,
    Parametro parametro
);

EstadoOperacionDiagnostico diagnostico_evaluar_parametro(
    const ResultadoAnalisis *resultado,
    const CriterioReferencia criterios[],
    int cantidad_criterios,
    EvaluacionParametro *evaluacion
);

EstadoOperacionDiagnostico diagnostico_evaluar_muestra(
    const AnalisisMuestra *analisis,
    const CriterioReferencia criterios[],
    int cantidad_criterios,
    InformeDiagnostico *informe
);

const char *diagnostico_parametro_texto(
    EstadoDiagnosticoParametro estado
);

const char *diagnostico_general_texto(
    EstadoDiagnosticoGeneral estado
);

const char *diagnostico_error_texto(
    EstadoOperacionDiagnostico estado
);

#endif /* DIAGNOSTICO_H */