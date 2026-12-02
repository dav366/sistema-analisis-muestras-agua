
#ifndef TIPOS_H
#define TIPOS_H

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Definiciones de tipos de datos compartidos entre módulos.
 * ============================================================ */


/* ============================================================
 *  1. CONSTANTES
 * ============================================================ */

#define MAX_CODIGO       20
#define MAX_NOMBRE       100
#define MAX_FECHA        20
#define MAX_LUGAR        150
#define MAX_UNIDAD       20
#define MAX_REFERENCIA   200


/* ============================================================
 *  2. ENUMERACIONES
 * ============================================================ */

/* Tipos de fuentes de agua. */
typedef enum {
    FUENTE_RIO,
    FUENTE_LAGO,
    FUENTE_POZO,
    FUENTE_CISTERNA,
    FUENTE_RED_POTABLE,
    FUENTE_OTRA
} TipoFuenteAgua;


/* Usos previstos del agua. */
typedef enum {
    USO_CONSUMO_HUMANO,
    USO_RIEGO,
    USO_RECREACION,
    USO_DOMESTICO,
    USO_INDUSTRIAL,
    USO_OTRO
} UsoPrevisto;


/* Categorías de análisis disponibles. */
typedef enum {
    ANALISIS_FISICOQUIMICO,
    ANALISIS_QUIMICO,
    ANALISIS_MICROBIOLOGICO
} TipoAnalisis;


/* Estados posibles de un resultado. */
typedef enum {
    RESULTADO_NO_ANALIZADO,
    RESULTADO_ANALIZADO,
    RESULTADO_NO_APLICA
} EstadoResultado;


/* Identificadores de los parámetros analizados. */
typedef enum {

    /* Parámetros fisicoquímicos. */
    PARAM_TEMPERATURA,
    PARAM_PH,
    PARAM_TURBIDEZ,
    PARAM_OXIGENO_DISUELTO,
    PARAM_CONDUCTIVIDAD,
    PARAM_TDS,

    /* Parámetros químicos. */
    PARAM_CALCIO,
    PARAM_MAGNESIO,
    PARAM_HIERRO,
    PARAM_COBRE,
    PARAM_MERCURIO,
    PARAM_PLOMO,
    PARAM_ARSENICO,
    PARAM_ALUMINIO,
    PARAM_CLORO_RESIDUAL,
    PARAM_NITRATOS,
    PARAM_SULFATOS,

    /* Parámetros microbiológicos. */
    PARAM_ECOLI,
    PARAM_COLIFORMES,
    PARAM_ENTEROCOCOS,
    PARAM_CIANOBACTERIAS,
    PARAM_MICROCISTINAS,

    TOTAL_PARAMETROS

} Parametro;


/* ============================================================
 *  3. ESTRUCTURAS DE DATOS
 * ============================================================ */

/* Información de identificación y procedencia de una muestra. */
typedef struct {
    char codigo[MAX_CODIGO];
    char nombre[MAX_NOMBRE];
    char fecha[MAX_FECHA];
    char lugar[MAX_LUGAR];

    TipoFuenteAgua fuente;
    UsoPrevisto uso;

} Muestra;


/* Resultado individual de un parámetro analizado. */
typedef struct {
    Parametro parametro;
    double valor;
    EstadoResultado estado;
    char unidad[MAX_UNIDAD];

} ResultadoAnalisis;


/* Conjunto de resultados asociados a una muestra. */
typedef struct {
    ResultadoAnalisis resultados[TOTAL_PARAMETROS];

} AnalisisMuestra;


/* Criterios documentados para evaluar un parámetro. */
typedef struct {
    Parametro parametro;

    double valor_minimo;
    double valor_maximo;

    int tiene_minimo;
    int tiene_maximo;

    char fuente_referencia[MAX_REFERENCIA];

} CriterioReferencia;


#endif /* TIPOS_H */
