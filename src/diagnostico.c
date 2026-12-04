#include <math.h>
#include <string.h>

#include "diagnostico.h"

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Implementación del módulo de diagnóstico.
 * ============================================================ */


/* ============================================================
 *  1. FUNCIONES AUXILIARES
 * ============================================================ */

/* Comprueba que un identificador de parámetro sea válido. */
static int parametro_valido(Parametro parametro) {

    return parametro >= PARAM_TEMPERATURA &&
           parametro < TOTAL_PARAMETROS;
}


/* Comprueba que una referencia documental no esté vacía. */
static int fuente_valida(const char *fuente) {

    if (fuente == NULL || fuente[0] == '\0') {
        return 0;
    }

    for (const char *actual = fuente; *actual != '\0'; actual++) {
        if (*actual != ' ' && *actual != '\t' &&
            *actual != '\n' && *actual != '\r') {
            return 1;
        }
    }

    return 0;
}


/* Comprueba la validez de todos los criterios recibidos. */
static EstadoOperacionDiagnostico validar_criterios(
    const CriterioReferencia criterios[],
    int cantidad
) {

    if (cantidad < 0 || (cantidad > 0 && criterios == NULL)) {
        return DIAGNOSTICO_ERROR_ARGUMENTO;
    }

    for (int i = 0; i < cantidad; i++) {

        if (!diagnostico_criterio_valido(&criterios[i])) {
            return DIAGNOSTICO_CRITERIO_INVALIDO;
        }

        for (int j = i + 1; j < cantidad; j++) {

            if (criterios[i].parametro == criterios[j].parametro) {
                return DIAGNOSTICO_CRITERIOS_DUPLICADOS;
            }
        }
    }

    return DIAGNOSTICO_OK;
}


/* Comprueba que un resultado tenga datos coherentes. */
static int resultado_valido(const ResultadoAnalisis *resultado) {

    if (resultado == NULL ||
        !parametro_valido(resultado->parametro)) {
        return 0;
    }

    if (resultado->estado < RESULTADO_NO_ANALIZADO ||
        resultado->estado > RESULTADO_NO_APLICA) {
        return 0;
    }

    if (resultado->estado == RESULTADO_ANALIZADO) {

        if (!isfinite(resultado->valor) ||
            resultado->unidad[0] == '\0') {
            return 0;
        }
    }

    return 1;
}


/* ============================================================
 *  2. VALIDACIÓN DE CRITERIOS
 * ============================================================ */

/* Comprueba la validez de un criterio de referencia. */
int diagnostico_criterio_valido(
    const CriterioReferencia *criterio
) {

    if (criterio == NULL) {
        return 0;
    }

    if (!parametro_valido(criterio->parametro)) {
        return 0;
    }

    if ((criterio->tiene_minimo != 0 &&
         criterio->tiene_minimo != 1) ||
        (criterio->tiene_maximo != 0 &&
         criterio->tiene_maximo != 1)) {
        return 0;
    }

    if (!criterio->tiene_minimo &&
        !criterio->tiene_maximo) {
        return 0;
    }

    if (criterio->tiene_minimo &&
        !isfinite(criterio->valor_minimo)) {
        return 0;
    }

    if (criterio->tiene_maximo &&
        !isfinite(criterio->valor_maximo)) {
        return 0;
    }

    if (criterio->tiene_minimo &&
        criterio->tiene_maximo &&
        criterio->valor_minimo > criterio->valor_maximo) {
        return 0;
    }

    if (!fuente_valida(criterio->fuente_referencia)) {
        return 0;
    }

    return 1;
}


/* ============================================================
 *  3. BÚSQUEDA DE CRITERIOS
 * ============================================================ */

/* Busca un criterio correspondiente a un parámetro. */
const CriterioReferencia *diagnostico_buscar_criterio(
    const CriterioReferencia criterios[],
    int cantidad,
    Parametro parametro
) {

    if (criterios == NULL || cantidad <= 0 ||
        !parametro_valido(parametro)) {
        return NULL;
    }

    for (int i = 0; i < cantidad; i++) {

        if (criterios[i].parametro == parametro) {
            return &criterios[i];
        }
    }

    return NULL;
}


/* ============================================================
 *  4. EVALUACIÓN INDIVIDUAL
 * ============================================================ */

/* Evalúa individualmente un resultado. */
EstadoOperacionDiagnostico diagnostico_evaluar_parametro(
    const ResultadoAnalisis *resultado,
    const CriterioReferencia criterios[],
    int cantidad_criterios,
    EvaluacionParametro *evaluacion
) {

    if (resultado == NULL || evaluacion == NULL) {
        return DIAGNOSTICO_ERROR_ARGUMENTO;
    }

    EstadoOperacionDiagnostico estado_validacion =
        validar_criterios(criterios, cantidad_criterios);

    if (estado_validacion != DIAGNOSTICO_OK) {
        return estado_validacion;
    }

    if (!resultado_valido(resultado)) {
        return DIAGNOSTICO_RESULTADO_INVALIDO;
    }

    evaluacion->parametro = resultado->parametro;
    evaluacion->valor = resultado->valor;

    if (resultado->estado == RESULTADO_NO_ANALIZADO) {

        evaluacion->estado = PARAMETRO_NO_ANALIZADO;
        return DIAGNOSTICO_OK;
    }

    if (resultado->estado == RESULTADO_NO_APLICA) {

        evaluacion->estado = PARAMETRO_NO_APLICA;
        return DIAGNOSTICO_OK;
    }

    const CriterioReferencia *criterio =
        diagnostico_buscar_criterio(
            criterios,
            cantidad_criterios,
            resultado->parametro
        );

    if (criterio == NULL) {

        evaluacion->estado = PARAMETRO_SIN_REFERENCIA;
        return DIAGNOSTICO_OK;
    }

    if (criterio->tiene_minimo &&
        resultado->valor < criterio->valor_minimo) {

        evaluacion->estado = PARAMETRO_FUERA_REFERENCIA;
        return DIAGNOSTICO_OK;
    }

    if (criterio->tiene_maximo &&
        resultado->valor > criterio->valor_maximo) {

        evaluacion->estado = PARAMETRO_FUERA_REFERENCIA;
        return DIAGNOSTICO_OK;
    }

    evaluacion->estado = PARAMETRO_DENTRO_REFERENCIA;

    return DIAGNOSTICO_OK;
}


/* ============================================================
 *  5. DIAGNÓSTICO GENERAL DE UNA MUESTRA
 * ============================================================ */

/* Evalúa todos los parámetros de una muestra. */
EstadoOperacionDiagnostico diagnostico_evaluar_muestra(
    const AnalisisMuestra *analisis,
    const CriterioReferencia criterios[],
    int cantidad_criterios,
    InformeDiagnostico *informe
) {

    if (analisis == NULL || informe == NULL) {
        return DIAGNOSTICO_ERROR_ARGUMENTO;
    }

    EstadoOperacionDiagnostico estado_validacion =
        validar_criterios(criterios, cantidad_criterios);

    if (estado_validacion != DIAGNOSTICO_OK) {
        return estado_validacion;
    }

    memset(informe, 0, sizeof(*informe));

    for (int i = 0; i < TOTAL_PARAMETROS; i++) {

        const ResultadoAnalisis *resultado =
            &analisis->resultados[i];

        if (!resultado_valido(resultado) ||
            resultado->parametro != (Parametro)i) {

            return DIAGNOSTICO_RESULTADO_INVALIDO;
        }

        EvaluacionParametro evaluacion;

        EstadoOperacionDiagnostico estado =
            diagnostico_evaluar_parametro(
                resultado,
                criterios,
                cantidad_criterios,
                &evaluacion
            );

        if (estado != DIAGNOSTICO_OK) {
            return estado;
        }

        switch (evaluacion.estado) {

            case PARAMETRO_DENTRO_REFERENCIA:
                informe->dentro_referencia++;
                informe->total_evaluados++;
                break;

            case PARAMETRO_FUERA_REFERENCIA:
                informe->fuera_referencia++;
                informe->total_evaluados++;
                break;

            case PARAMETRO_SIN_REFERENCIA:
                informe->sin_referencia++;
                break;

            case PARAMETRO_NO_ANALIZADO:
                informe->no_analizados++;
                break;

            case PARAMETRO_NO_APLICA:
                informe->no_aplicables++;
                break;
        }
    }

    if (informe->fuera_referencia > 0) {

        informe->estado = DIAGNOSTICO_FUERA_REFERENCIA;

    } else if (informe->no_analizados > 0 ||
               informe->sin_referencia > 0 ||
               informe->total_evaluados == 0) {

        informe->estado = DIAGNOSTICO_INCOMPLETO;

    } else {

        informe->estado = DIAGNOSTICO_COMPLETO;
    }

    return DIAGNOSTICO_OK;
}


/* ============================================================
 *  6. DESCRIPCIÓN DE ESTADOS
 * ============================================================ */

/* Devuelve el texto correspondiente a un estado individual. */
const char *diagnostico_parametro_texto(
    EstadoDiagnosticoParametro estado
) {

    switch (estado) {

        case PARAMETRO_DENTRO_REFERENCIA:
            return "Dentro de referencia";

        case PARAMETRO_FUERA_REFERENCIA:
            return "Fuera de referencia";

        case PARAMETRO_SIN_REFERENCIA:
            return "Sin referencia";

        case PARAMETRO_NO_ANALIZADO:
            return "No analizado";

        case PARAMETRO_NO_APLICA:
            return "No aplicable";

        default:
            return "Estado desconocido";
    }
}


/* Devuelve el texto correspondiente al diagnóstico general. */
const char *diagnostico_general_texto(
    EstadoDiagnosticoGeneral estado
) {

    switch (estado) {

        case DIAGNOSTICO_COMPLETO:
            return "Evaluacion completa";

        case DIAGNOSTICO_INCOMPLETO:
            return "Evaluacion incompleta";

        case DIAGNOSTICO_FUERA_REFERENCIA:
            return "Resultados fuera de referencia";

        default:
            return "Estado desconocido";
    }
}


/* Devuelve el texto correspondiente a un estado de operación. */
const char *diagnostico_error_texto(
    EstadoOperacionDiagnostico estado
) {

    switch (estado) {

        case DIAGNOSTICO_OK:
            return "Operacion correcta";

        case DIAGNOSTICO_ERROR_ARGUMENTO:
            return "Argumento invalido";

        case DIAGNOSTICO_CRITERIO_INVALIDO:
            return "Criterio de referencia invalido";

        case DIAGNOSTICO_CRITERIOS_DUPLICADOS:
            return "Existen criterios duplicados";

        case DIAGNOSTICO_RESULTADO_INVALIDO:
            return "Resultado de analisis invalido";

        default:
            return "Error desconocido";
    }
}