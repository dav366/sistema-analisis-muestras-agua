
#include <stdio.h>
#include <string.h>

#include "../../src/diagnostico.h"
#include "../../src/analisis.h"

/* ============================================================
 *  PRUEBAS DEL MODULO DE DIAGNOSTICO
 * ============================================================ */

static int pruebas_correctas = 0;
static int pruebas_fallidas = 0;


/* ------------------------------------------------------------
 *  1. FUNCIONES AUXILIARES
 * ------------------------------------------------------------ */

static void comprobar(int condicion, const char *descripcion)
{
    if (condicion) {
        printf("[OK] %s\n", descripcion);
        pruebas_correctas++;
    } else {
        printf("[ERROR] %s\n", descripcion);
        pruebas_fallidas++;
    }
}


static CriterioReferencia crear_criterio(
    Parametro parametro,
    double minimo,
    double maximo
)
{
    CriterioReferencia criterio = {0};

    criterio.parametro = parametro;
    criterio.valor_minimo = minimo;
    criterio.valor_maximo = maximo;
    criterio.tiene_minimo = 1;
    criterio.tiene_maximo = 1;

    snprintf(
        criterio.fuente_referencia,
        MAX_REFERENCIA,
        "Referencia de prueba"
    );

    return criterio;
}


static void preparar_analisis_completo(
    AnalisisMuestra *analisis
)
{
    analisis_inicializar(analisis);

    for (int i = 0; i < TOTAL_PARAMETROS; i++) {
        analisis_registrar_resultado(
            analisis,
            (Parametro)i,
            50.0,
            "u"
        );
    }
}


static void preparar_criterios_completos(
    CriterioReferencia criterios[]
)
{
    for (int i = 0; i < TOTAL_PARAMETROS; i++) {
        criterios[i] = crear_criterio(
            (Parametro)i,
            0.0,
            100.0
        );
    }
}


/* ------------------------------------------------------------
 *  2. PRUEBAS DE VALIDACION DE CRITERIOS
 * ------------------------------------------------------------ */

static void probar_criterios(void)
{
    CriterioReferencia criterio = crear_criterio(
        PARAM_PH,
        6.0,
        9.0
    );

    comprobar(
        diagnostico_criterio_valido(&criterio),
        "Aceptar un criterio con limites validos"
    );

    criterio.tiene_minimo = 0;
    comprobar(
        diagnostico_criterio_valido(&criterio),
        "Aceptar un criterio con limite maximo"
    );

    criterio.tiene_maximo = 0;
    comprobar(
        !diagnostico_criterio_valido(&criterio),
        "Rechazar un criterio sin limites"
    );

    criterio = crear_criterio(PARAM_PH, 9.0, 6.0);
    comprobar(
        !diagnostico_criterio_valido(&criterio),
        "Rechazar limites invertidos"
    );

    criterio = crear_criterio(PARAM_PH, 6.0, 9.0);
    criterio.parametro = TOTAL_PARAMETROS;
    comprobar(
        !diagnostico_criterio_valido(&criterio),
        "Rechazar un parametro invalido"
    );

    criterio = crear_criterio(PARAM_PH, 6.0, 9.0);
    criterio.fuente_referencia[0] = '\0';
    comprobar(
        !diagnostico_criterio_valido(&criterio),
        "Rechazar una referencia sin fuente"
    );
}


/* ------------------------------------------------------------
 *  3. PRUEBAS DE BUSQUEDA DE CRITERIOS
 * ------------------------------------------------------------ */

static void probar_busqueda(void)
{
    CriterioReferencia criterios[2];

    criterios[0] = crear_criterio(PARAM_PH, 6.0, 9.0);
    criterios[1] = crear_criterio(PARAM_TURBIDEZ, 0.0, 5.0);

    comprobar(
        diagnostico_buscar_criterio(
            criterios, 2, PARAM_PH
        ) == &criterios[0],
        "Encontrar un criterio existente"
    );

    comprobar(
        diagnostico_buscar_criterio(
            criterios, 2, PARAM_TURBIDEZ
        ) == &criterios[1],
        "Encontrar otro criterio existente"
    );

    comprobar(
        diagnostico_buscar_criterio(
            criterios, 2, PARAM_TDS
        ) == NULL,
        "Detectar un criterio inexistente"
    );
}


/* ------------------------------------------------------------
 *  4. PRUEBAS DE EVALUACION INDIVIDUAL
 * ------------------------------------------------------------ */

static void probar_evaluacion_individual(void)
{
    CriterioReferencia criterio =
        crear_criterio(PARAM_PH, 6.0, 9.0);

    EvaluacionParametro evaluacion;

    ResultadoAnalisis resultado = {
        PARAM_PH,
        7.0,
        RESULTADO_ANALIZADO,
        "pH"
    };

    EstadoOperacionDiagnostico estado;

    estado = diagnostico_evaluar_parametro(
        &resultado, &criterio, 1, &evaluacion
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        evaluacion.estado == PARAMETRO_DENTRO_REFERENCIA,
        "Clasificar un resultado dentro de los limites"
    );

    resultado.valor = 6.0;

    estado = diagnostico_evaluar_parametro(
        &resultado, &criterio, 1, &evaluacion
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        evaluacion.estado == PARAMETRO_DENTRO_REFERENCIA,
        "Aceptar el limite minimo"
    );

    resultado.valor = 9.0;

    estado = diagnostico_evaluar_parametro(
        &resultado, &criterio, 1, &evaluacion
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        evaluacion.estado == PARAMETRO_DENTRO_REFERENCIA,
        "Aceptar el limite maximo"
    );

    resultado.valor = 5.9;

    estado = diagnostico_evaluar_parametro(
        &resultado, &criterio, 1, &evaluacion
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        evaluacion.estado == PARAMETRO_FUERA_REFERENCIA,
        "Detectar un valor inferior al limite"
    );

    resultado.valor = 9.1;

    estado = diagnostico_evaluar_parametro(
        &resultado, &criterio, 1, &evaluacion
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        evaluacion.estado == PARAMETRO_FUERA_REFERENCIA,
        "Detectar un valor superior al limite"
    );

    resultado.valor = 7.0;

    estado = diagnostico_evaluar_parametro(
        &resultado, criterio.parametro == PARAM_PH
            ? &criterio : NULL,
        0, &evaluacion
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        evaluacion.estado == PARAMETRO_SIN_REFERENCIA,
        "Identificar un parametro sin referencia"
    );

    resultado.estado = RESULTADO_NO_ANALIZADO;

    estado = diagnostico_evaluar_parametro(
        &resultado, &criterio, 1, &evaluacion
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        evaluacion.estado == PARAMETRO_NO_ANALIZADO,
        "Identificar un parametro no analizado"
    );

    resultado.estado = RESULTADO_NO_APLICA;

    estado = diagnostico_evaluar_parametro(
        &resultado, &criterio, 1, &evaluacion
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        evaluacion.estado == PARAMETRO_NO_APLICA,
        "Identificar un parametro no aplicable"
    );
}


/* ------------------------------------------------------------
 *  5. PRUEBAS DEL DIAGNOSTICO GENERAL
 * ------------------------------------------------------------ */

static void probar_diagnostico_general(void)
{
    AnalisisMuestra analisis;
    CriterioReferencia criterios[TOTAL_PARAMETROS];
    InformeDiagnostico informe;

    preparar_analisis_completo(&analisis);
    preparar_criterios_completos(criterios);

    EstadoOperacionDiagnostico estado =
        diagnostico_evaluar_muestra(
            &analisis,
            criterios,
            TOTAL_PARAMETROS,
            &informe
        );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        informe.estado == DIAGNOSTICO_COMPLETO &&
        informe.dentro_referencia == TOTAL_PARAMETROS,
        "Evaluar una muestra con todos los resultados dentro de referencia"
    );

    analisis_inicializar(&analisis);

    estado = diagnostico_evaluar_muestra(
        &analisis,
        criterios,
        TOTAL_PARAMETROS,
        &informe
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        informe.estado == DIAGNOSTICO_INCOMPLETO &&
        informe.no_analizados == TOTAL_PARAMETROS,
        "Detectar una muestra sin resultados analizados"
    );

    preparar_analisis_completo(&analisis);

    analisis_registrar_resultado(
        &analisis,
        PARAM_PH,
        150.0,
        "pH"
    );

    estado = diagnostico_evaluar_muestra(
        &analisis,
        criterios,
        TOTAL_PARAMETROS,
        &informe
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        informe.estado == DIAGNOSTICO_FUERA_REFERENCIA &&
        informe.fuera_referencia == 1,
        "Detectar una muestra con resultados fuera de referencia"
    );

    preparar_analisis_completo(&analisis);

    estado = diagnostico_evaluar_muestra(
        &analisis,
        criterios,
        TOTAL_PARAMETROS - 1,
        &informe
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        informe.estado == DIAGNOSTICO_INCOMPLETO &&
        informe.sin_referencia == 1,
        "Detectar parametros sin criterio de referencia"
    );

    preparar_analisis_completo(&analisis);

    analisis_marcar_no_aplica(&analisis, PARAM_PH);

    estado = diagnostico_evaluar_muestra(
        &analisis,
        criterios,
        TOTAL_PARAMETROS,
        &informe
    );

    comprobar(
        estado == DIAGNOSTICO_OK &&
        informe.no_aplicables == 1,
        "Contabilizar parametros no aplicables"
    );
}


/* ------------------------------------------------------------
 *  6. PROGRAMA PRINCIPAL DE PRUEBAS
 * ------------------------------------------------------------ */

int main(void)
{
    printf("\n");
    printf("========================================\n");
    printf(" PRUEBAS DEL MODULO DE DIAGNOSTICO\n");
    printf("========================================\n\n");

    probar_criterios();
    probar_busqueda();
    probar_evaluacion_individual();
    probar_diagnostico_general();

    printf("\n========================================\n");
    printf(" RESULTADOS\n");
    printf("========================================\n");

    printf("Pruebas correctas: %d\n", pruebas_correctas);
    printf("Pruebas fallidas:  %d\n", pruebas_fallidas);
    printf("Total:             %d\n",
           pruebas_correctas + pruebas_fallidas);

    if (pruebas_fallidas == 0) {
        printf("\nTodas las pruebas fueron superadas.\n");
        return 0;
    }

    printf("\nSe encontraron errores en las pruebas.\n");
    return 1;
}
