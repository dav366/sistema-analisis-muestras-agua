
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "informes.h"

/* ============================================================
 *  SISTEMA DE ANALISIS DE MUESTRAS DE AGUA
 *  Implementacion del modulo de generacion de informes.
 * ============================================================ */


/* ============================================================
 *  1. FUNCIONES DE CONVERSION A TEXTO
 * ============================================================ */

/* Devuelve el nombre de una fuente de agua. */
const char *informes_fuente_texto(TipoFuenteAgua fuente)
{
    switch (fuente) {
        case FUENTE_RIO:         return "Rio";
        case FUENTE_LAGO:        return "Lago";
        case FUENTE_POZO:        return "Pozo";
        case FUENTE_CISTERNA:    return "Cisterna";
        case FUENTE_RED_POTABLE: return "Red de agua";
        case FUENTE_OTRA:        return "Otra";
        default:                 return "Desconocida";
    }
}


/* Devuelve el nombre del uso previsto. */
const char *informes_uso_texto(UsoPrevisto uso)
{
    switch (uso) {
        case USO_CONSUMO_HUMANO: return "Consumo humano";
        case USO_RIEGO:          return "Riego";
        case USO_RECREACION:     return "Recreacion";
        case USO_DOMESTICO:      return "Domestico";
        case USO_INDUSTRIAL:     return "Industrial";
        case USO_OTRO:           return "Otro";
        default:                 return "Desconocido";
    }
}


/* Devuelve el nombre de un parametro. */
const char *informes_parametro_texto(Parametro parametro)
{
    switch (parametro) {
        case PARAM_TEMPERATURA:      return "Temperatura";
        case PARAM_PH:               return "pH";
        case PARAM_TURBIDEZ:         return "Turbidez";
        case PARAM_OXIGENO_DISUELTO: return "Oxigeno disuelto";
        case PARAM_CONDUCTIVIDAD:    return "Conductividad";
        case PARAM_TDS:              return "Solidos disueltos totales";
        case PARAM_CALCIO:           return "Calcio";
        case PARAM_MAGNESIO:         return "Magnesio";
        case PARAM_HIERRO:           return "Hierro";
        case PARAM_COBRE:            return "Cobre";
        case PARAM_MERCURIO:         return "Mercurio";
        case PARAM_PLOMO:            return "Plomo";
        case PARAM_ARSENICO:         return "Arsenico";
        case PARAM_ALUMINIO:         return "Aluminio";
        case PARAM_CLORO_RESIDUAL:   return "Cloro residual";
        case PARAM_NITRATOS:         return "Nitratos";
        case PARAM_SULFATOS:         return "Sulfatos";
        case PARAM_ECOLI:            return "E. coli";
        case PARAM_COLIFORMES:       return "Coliformes";
        case PARAM_ENTEROCOCOS:      return "Enterococos";
        case PARAM_CIANOBACTERIAS:   return "Cianobacterias";
        case PARAM_MICROCISTINAS:    return "Microcistinas";
        default:                     return "Parametro desconocido";
    }
}


/* Devuelve el grupo al que pertenece un parametro. */
static const char *informes_grupo_texto(Parametro parametro)
{
    if (parametro >= PARAM_TEMPERATURA &&
        parametro <= PARAM_TDS) {
        return "FISICOQUIMICO";
    }

    if (parametro >= PARAM_CALCIO &&
        parametro <= PARAM_SULFATOS) {
        return "QUIMICO";
    }

    if (parametro >= PARAM_ECOLI &&
        parametro <= PARAM_MICROCISTINAS) {
        return "MICROBIOLOGICO";
    }

    return "DESCONOCIDO";
}


/* ============================================================
 *  2. VALIDACION DE LOS DATOS DEL INFORME
 * ============================================================ */

/*
 * Comprueba que el resumen coincida con los resultados
 * individuales y que el estado general sea coherente.
 *
 * Orden de los conteos:
 * 0: Dentro de referencia.
 * 1: Fuera de referencia.
 * 2: Sin referencia.
 * 3: No analizados.
 * 4: No aplicables.
 */
static int informes_diagnostico_valido(
    const InformeDiagnostico *diagnostico,
    const int conteos[]
)
{
    if (diagnostico == NULL || conteos == NULL) {
        return 0;
    }

    if (diagnostico->estado < DIAGNOSTICO_COMPLETO ||
        diagnostico->estado > DIAGNOSTICO_FUERA_REFERENCIA) {
        return 0;
    }

    if (diagnostico->dentro_referencia != conteos[0] ||
        diagnostico->fuera_referencia != conteos[1] ||
        diagnostico->sin_referencia != conteos[2] ||
        diagnostico->no_analizados != conteos[3] ||
        diagnostico->no_aplicables != conteos[4]) {
        return 0;
    }

    if (diagnostico->total_evaluados !=
        conteos[0] + conteos[1]) {
        return 0;
    }

    if (conteos[1] > 0) {
        return diagnostico->estado == DIAGNOSTICO_FUERA_REFERENCIA;
    }

    if (conteos[2] > 0 ||
        conteos[3] > 0 ||
        diagnostico->total_evaluados == 0) {
        return diagnostico->estado == DIAGNOSTICO_INCOMPLETO;
    }

    return diagnostico->estado == DIAGNOSTICO_COMPLETO;
}


/* Comprueba que cada evaluacion corresponda a su resultado. */
static int informes_evaluaciones_validas(
    const AnalisisMuestra *analisis,
    const EvaluacionParametro evaluaciones[],
    int conteos[]
)
{
    if (analisis == NULL ||
        evaluaciones == NULL ||
        conteos == NULL) {
        return 0;
    }

    memset(conteos, 0, 5 * sizeof(int));

    for (int i = 0; i < TOTAL_PARAMETROS; i++) {

        const ResultadoAnalisis *resultado =
            &analisis->resultados[i];

        const EvaluacionParametro *evaluacion =
            &evaluaciones[i];

        if (resultado->parametro != (Parametro)i ||
            evaluacion->parametro != (Parametro)i ||
            !isfinite(resultado->valor) ||
            !isfinite(evaluacion->valor) ||
            evaluacion->valor != resultado->valor) {
            return 0;
        }

        if (resultado->estado < RESULTADO_NO_ANALIZADO ||
            resultado->estado > RESULTADO_NO_APLICA) {
            return 0;
        }

        if (evaluacion->estado < PARAMETRO_DENTRO_REFERENCIA ||
            evaluacion->estado > PARAMETRO_NO_APLICA) {
            return 0;
        }

        switch (resultado->estado) {

            case RESULTADO_ANALIZADO:

                if (evaluacion->estado == PARAMETRO_DENTRO_REFERENCIA) {
                    conteos[0]++;
                } else if (evaluacion->estado == PARAMETRO_FUERA_REFERENCIA) {
                    conteos[1]++;
                } else if (evaluacion->estado == PARAMETRO_SIN_REFERENCIA) {
                    conteos[2]++;
                } else {
                    return 0;
                }

                break;

            case RESULTADO_NO_ANALIZADO:

                if (evaluacion->estado != PARAMETRO_NO_ANALIZADO) {
                    return 0;
                }

                conteos[3]++;
                break;

            case RESULTADO_NO_APLICA:

                if (evaluacion->estado != PARAMETRO_NO_APLICA) {
                    return 0;
                }

                conteos[4]++;
                break;
        }
    }

    return 1;
}


/* Comprueba la coherencia de todos los datos del informe. */
static int informes_datos_validos(
    const Muestra *muestra,
    const AnalisisMuestra *analisis,
    const EvaluacionParametro evaluaciones[],
    const InformeDiagnostico *diagnostico
)
{
    int conteos[5];

    if (muestra == NULL ||
        !informes_evaluaciones_validas(
            analisis,
            evaluaciones,
            conteos)) {
        return 0;
    }

    return informes_diagnostico_valido(
        diagnostico,
        conteos
    );
}


/* ============================================================
 *  3. GENERACION DEL INFORME
 * ============================================================ */

/*
 * Genera el informe en el destino indicado.
 * Puede utilizarse con stdout o con un archivo.
 */
static EstadoInformes informes_generar(
    FILE *destino,
    const Muestra *muestra,
    const AnalisisMuestra *analisis,
    const EvaluacionParametro evaluaciones[],
    const InformeDiagnostico *diagnostico
)
{
    if (destino == NULL ||
        !informes_datos_validos(
            muestra,
            analisis,
            evaluaciones,
            diagnostico)) {
        return INFORMES_ERROR_ARGUMENTO;
    }

    if (fprintf(destino,
        "\n============================================================\n"
        "          INFORME DE ANALISIS DE MUESTRA DE AGUA\n"
        "============================================================\n\n") < 0) {
        return INFORMES_ERROR_ESCRITURA;
    }

    /* --------------------------------------------------------
     *  DATOS GENERALES
     * -------------------------------------------------------- */

    if (fprintf(destino,
        "1. DATOS GENERALES\n"
        "------------------------------------------------------------\n"
        "Codigo:          %s\n"
        "Nombre:          %s\n"
        "Fecha:           %s\n"
        "Lugar:           %s\n"
        "Fuente de agua:  %s\n"
        "Uso previsto:    %s\n\n",
        muestra->codigo,
        muestra->nombre,
        muestra->fecha,
        muestra->lugar,
        informes_fuente_texto(muestra->fuente),
        informes_uso_texto(muestra->uso)) < 0) {
        return INFORMES_ERROR_ESCRITURA;
    }

    /* --------------------------------------------------------
     *  RESULTADOS DE LOS ANALISIS
     * -------------------------------------------------------- */

    if (fprintf(destino,
        "2. RESULTADOS DE LOS ANALISIS\n"
        "------------------------------------------------------------\n") < 0) {
        return INFORMES_ERROR_ESCRITURA;
    }

    const char *grupo_actual = "";

    for (int i = 0; i < TOTAL_PARAMETROS; i++) {

        const ResultadoAnalisis *resultado =
            &analisis->resultados[i];

        const EvaluacionParametro *evaluacion =
            &evaluaciones[i];

        const char *grupo =
            informes_grupo_texto((Parametro)i);

        if (strcmp(grupo, grupo_actual) != 0) {

            if (fprintf(destino, "\n[%s]\n", grupo) < 0) {
                return INFORMES_ERROR_ESCRITURA;
            }

            grupo_actual = grupo;
        }

        if (resultado->estado == RESULTADO_ANALIZADO) {

            if (fprintf(destino,
                "  %-25s: %.4f %-10s | %s\n",
                informes_parametro_texto((Parametro)i),
                resultado->valor,
                resultado->unidad,
                diagnostico_parametro_texto(evaluacion->estado)) < 0) {
                return INFORMES_ERROR_ESCRITURA;
            }

        } else {

            if (fprintf(destino,
                "  %-25s: %s\n",
                informes_parametro_texto((Parametro)i),
                diagnostico_parametro_texto(evaluacion->estado)) < 0) {
                return INFORMES_ERROR_ESCRITURA;
            }
        }
    }

    /* --------------------------------------------------------
     *  RESUMEN DEL DIAGNOSTICO
     * -------------------------------------------------------- */

    if (fprintf(destino,
        "\n3. RESUMEN DEL DIAGNOSTICO\n"
        "------------------------------------------------------------\n"
        "Estado general:          %s\n"
        "Dentro de referencia:    %d\n"
        "Fuera de referencia:     %d\n"
        "Sin referencia:          %d\n"
        "No analizados:           %d\n"
        "No aplicables:           %d\n"
        "Total evaluados:         %d\n\n",
        diagnostico_general_texto(diagnostico->estado),
        diagnostico->dentro_referencia,
        diagnostico->fuera_referencia,
        diagnostico->sin_referencia,
        diagnostico->no_analizados,
        diagnostico->no_aplicables,
        diagnostico->total_evaluados) < 0) {
        return INFORMES_ERROR_ESCRITURA;
    }

    if (fprintf(destino,
        "OBSERVACION:\n"
        "Este informe presenta los resultados registrados y su\n"
        "evaluacion mediante los criterios proporcionados.\n"
        "Un diagnostico dentro de referencia no constituye por si\n"
        "solo una certificacion de potabilidad del agua.\n"
        "\n============================================================\n") < 0) {
        return INFORMES_ERROR_ESCRITURA;
    }

    if (ferror(destino)) {
        return INFORMES_ERROR_ESCRITURA;
    }

    return INFORMES_OK;
}


/* ============================================================
 *  4. FUNCIONES PUBLICAS
 * ============================================================ */

/* Muestra el informe completo por consola. */
EstadoInformes informes_mostrar(
    const Muestra *muestra,
    const AnalisisMuestra *analisis,
    const EvaluacionParametro evaluaciones[],
    const InformeDiagnostico *diagnostico
)
{
    return informes_generar(
        stdout,
        muestra,
        analisis,
        evaluaciones,
        diagnostico
    );
}


/* Guarda el informe completo en un archivo de texto. */
EstadoInformes informes_guardar(
    const char *ruta,
    const Muestra *muestra,
    const AnalisisMuestra *analisis,
    const EvaluacionParametro evaluaciones[],
    const InformeDiagnostico *diagnostico
)
{
    FILE *archivo;
    EstadoInformes estado;

    /* Validar antes de crear o truncar el archivo. */
    if (ruta == NULL ||
        ruta[0] == '\0' ||
        !informes_datos_validos(
            muestra,
            analisis,
            evaluaciones,
            diagnostico)) {
        return INFORMES_ERROR_ARGUMENTO;
    }

    archivo = fopen(ruta, "w");

    if (archivo == NULL) {
        return INFORMES_ERROR_APERTURA;
    }

    estado = informes_generar(
        archivo,
        muestra,
        analisis,
        evaluaciones,
        diagnostico
    );

    if (fclose(archivo) != 0 &&
        estado == INFORMES_OK) {
        return INFORMES_ERROR_ESCRITURA;
    }

    return estado;
}


/* Devuelve la descripcion de un error del modulo. */
const char *informes_error_texto(EstadoInformes estado)
{
    switch (estado) {

        case INFORMES_OK:
            return "Operacion realizada correctamente";

        case INFORMES_ERROR_ARGUMENTO:
            return "Argumento invalido";

        case INFORMES_ERROR_APERTURA:
            return "No se pudo abrir el archivo";

        case INFORMES_ERROR_ESCRITURA:
            return "Error al escribir el informe";

        default:
            return "Error desconocido";
    }
}