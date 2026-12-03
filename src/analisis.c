
#include <math.h>
#include <string.h>

#include "analisis.h"

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Implementación del módulo de análisis de resultados.
 * ============================================================ */

/* ============================================================
 *  1. FUNCIONES AUXILIARES
 * ============================================================ */

/* Comprueba que una unidad sea válida y tenga espacio suficiente. */
static int unidad_valida(const char *unidad) {

    if (unidad == NULL || unidad[0] == '\0') {
        return 0;
    }

    if (strlen(unidad) >= MAX_UNIDAD) {
        return 0;
    }

    for (const char *actual = unidad; *actual != '\0'; actual++) {
        if (*actual != ' ' && *actual != '\t' &&
            *actual != '\n' && *actual != '\r') {
            return 1;
        }
    }

    return 0;
}

/* Comprueba que el parámetro pertenezca al catálogo definido. */
static int parametro_valido(Parametro parametro) {

    return parametro >= PARAM_TEMPERATURA &&
           parametro < TOTAL_PARAMETROS;
}

/* ============================================================
 *  2. INICIALIZACIÓN DE RESULTADOS
 * ============================================================ */

/* Inicializa los resultados de todos los parámetros. */
void analisis_inicializar(AnalisisMuestra *analisis) {

    if (analisis == NULL) {
        return;
    }

    for (int i = 0; i < TOTAL_PARAMETROS; i++) {

        analisis->resultados[i].parametro = (Parametro)i;
        analisis->resultados[i].valor = 0.0;
        analisis->resultados[i].estado = RESULTADO_NO_ANALIZADO;

        analisis->resultados[i].unidad[0] = '\0';
    }
}

/* ============================================================
 *  3. REGISTRO DE RESULTADOS
 * ============================================================ */

/* Registra o actualiza el resultado de un parámetro. */
EstadoAnalisis analisis_registrar_resultado(
    AnalisisMuestra *analisis,
    Parametro parametro,
    double valor,
    const char *unidad
) {

    if (analisis == NULL || unidad == NULL) {
        return ANALISIS_ERROR_ARGUMENTO;
    }

    if (!parametro_valido(parametro)) {
        return ANALISIS_PARAMETRO_INVALIDO;
    }

    if (!isfinite(valor)) {
        return ANALISIS_VALOR_INVALIDO;
    }

    if (!unidad_valida(unidad)) {
        return ANALISIS_UNIDAD_INVALIDA;
    }

    ResultadoAnalisis *resultado = &analisis->resultados[parametro];

    resultado->parametro = parametro;
    resultado->valor = valor;
    resultado->estado = RESULTADO_ANALIZADO;

    strcpy(resultado->unidad, unidad);

    return ANALISIS_OK;
}

/* ============================================================
 *  4. CONSULTA DE RESULTADOS
 * ============================================================ */

/* Consulta el resultado correspondiente a un parámetro. */
const ResultadoAnalisis *analisis_consultar(
    const AnalisisMuestra *analisis,
    Parametro parametro
) {

    if (analisis == NULL || !parametro_valido(parametro)) {
        return NULL;
    }

    return &analisis->resultados[parametro];
}

/* ============================================================
 *  5. GESTIÓN DE PARÁMETROS NO APLICABLES
 * ============================================================ */

/* Marca un parámetro como no aplicable. */
EstadoAnalisis analisis_marcar_no_aplica(
    AnalisisMuestra *analisis,
    Parametro parametro
) {

    if (analisis == NULL) {
        return ANALISIS_ERROR_ARGUMENTO;
    }

    if (!parametro_valido(parametro)) {
        return ANALISIS_PARAMETRO_INVALIDO;
    }

    ResultadoAnalisis *resultado = &analisis->resultados[parametro];

    resultado->parametro = parametro;
    resultado->valor = 0.0;
    resultado->estado = RESULTADO_NO_APLICA;

    resultado->unidad[0] = '\0';

    return ANALISIS_OK;
}
