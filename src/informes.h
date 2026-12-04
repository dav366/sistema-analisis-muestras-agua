
#ifndef INFORMES_H
#define INFORMES_H

#include "tipos.h"
#include "diagnostico.h"

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Declaraciones del módulo de generación de informes.
 * ============================================================ */


/* ============================================================
 *  1. ESTADOS DE OPERACIÓN
 * ============================================================ */

typedef enum {
    INFORMES_OK,
    INFORMES_ERROR_ARGUMENTO,
    INFORMES_ERROR_APERTURA,
    INFORMES_ERROR_ESCRITURA
} EstadoInformes;


/* ============================================================
 *  2. DECLARACIONES DE FUNCIONES
 * ============================================================ */

/* Devuelve el nombre de una fuente de agua. */
const char *informes_fuente_texto(TipoFuenteAgua fuente);

/* Devuelve el nombre del uso previsto. */
const char *informes_uso_texto(UsoPrevisto uso);

/* Devuelve el nombre de un parametro. */
const char *informes_parametro_texto(Parametro parametro);

/* Muestra el informe completo por consola. */
EstadoInformes informes_mostrar(
    const Muestra *muestra,
    const AnalisisMuestra *analisis,
    const EvaluacionParametro evaluaciones[],
    const InformeDiagnostico *diagnostico
);

/* Guarda el informe en un archivo de texto. */
EstadoInformes informes_guardar(
    const char *ruta,
    const Muestra *muestra,
    const AnalisisMuestra *analisis,
    const EvaluacionParametro evaluaciones[],
    const InformeDiagnostico *diagnostico
);

/* Devuelve la descripcion de un error del modulo. */
const char *informes_error_texto(EstadoInformes estado);


#endif /* INFORMES_H */
