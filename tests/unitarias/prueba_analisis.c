
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../../src/analisis.h"

/* Contadores de resultados de las pruebas. */
static int aprobadas = 0;
static int fallidas = 0;

/* Comprueba una condición y registra su resultado. */
static void verificar(const char *descripcion, int condicion) {

    if (condicion) {
        printf("[OK] %s\n", descripcion);
        aprobadas++;
    } else {
        printf("[ERROR] %s\n", descripcion);
        fallidas++;
    }
}

/* Verifica las funciones de administración de resultados. */
int main(void) {

    /* Inicializa la estructura de resultados. */
    AnalisisMuestra analisis;
    analisis_inicializar(&analisis);

    /* Comprueba la inicialización de todos los parámetros. */
    int inicializacion_correcta = 1;

    for (int i = 0; i < TOTAL_PARAMETROS; i++) {

        if (analisis.resultados[i].parametro != (Parametro)i ||
            analisis.resultados[i].valor != 0.0 ||
            analisis.resultados[i].estado != RESULTADO_NO_ANALIZADO ||
            analisis.resultados[i].unidad[0] != '\0') {

            inicializacion_correcta = 0;
            break;
        }
    }

    verificar("Inicializacion de todos los parametros",
              inicializacion_correcta);

    /* Comprueba que la inicialización admita un puntero nulo. */
    analisis_inicializar(NULL);
    verificar("Inicializacion con argumento nulo", 1);

    /* Registra un resultado para el parámetro pH. */
    EstadoAnalisis resultado = analisis_registrar_resultado(
        &analisis, PARAM_PH, 7.2, "pH"
    );

    verificar("Registro de resultado de pH",
              resultado == ANALISIS_OK);

    /* Consulta el resultado registrado. */
    const ResultadoAnalisis *encontrado = analisis_consultar(
        &analisis, PARAM_PH
    );

    verificar("Consulta de resultado existente",
              encontrado != NULL &&
              encontrado->valor == 7.2 &&
              encontrado->estado == RESULTADO_ANALIZADO &&
              strcmp(encontrado->unidad, "pH") == 0);

    /* Actualiza un resultado previamente registrado. */
    resultado = analisis_registrar_resultado(
        &analisis, PARAM_PH, 7.5, "pH"
    );

    encontrado = analisis_consultar(&analisis, PARAM_PH);

    verificar("Actualizacion de resultado",
              resultado == ANALISIS_OK &&
              encontrado != NULL &&
              encontrado->valor == 7.5 &&
              encontrado->estado == RESULTADO_ANALIZADO &&
              strcmp(encontrado->unidad, "pH") == 0);

    /* Registra un resultado numérico igual a cero. */
    resultado = analisis_registrar_resultado(
        &analisis, PARAM_TEMPERATURA, 0.0, "C"
    );

    encontrado = analisis_consultar(&analisis, PARAM_TEMPERATURA);

    verificar("Registro de valor cero como resultado analizado",
              resultado == ANALISIS_OK &&
              encontrado != NULL &&
              encontrado->valor == 0.0 &&
              encontrado->estado == RESULTADO_ANALIZADO);

    /* Comprueba que un parámetro no registrado siga sin analizar. */
    encontrado = analisis_consultar(
        &analisis, PARAM_OXIGENO_DISUELTO
    );

    verificar("Conservacion del estado no analizado",
              encontrado != NULL &&
              encontrado->estado == RESULTADO_NO_ANALIZADO);

    /* Comprueba la consulta de parámetros inválidos. */
    verificar("Rechazo de parametros invalidos en consulta",
              analisis_consultar(&analisis, (Parametro)-1) == NULL &&
              analisis_consultar(&analisis, TOTAL_PARAMETROS) == NULL);

    /* Comprueba la consulta con un argumento nulo. */
    verificar("Rechazo de consulta con argumento nulo",
              analisis_consultar(NULL, PARAM_PH) == NULL);

    /* Marca un parámetro como no aplicable. */
    resultado = analisis_marcar_no_aplica(
        &analisis, PARAM_MERCURIO
    );

    encontrado = analisis_consultar(&analisis, PARAM_MERCURIO);

    verificar("Marcado de parametro no aplicable",
              resultado == ANALISIS_OK &&
              encontrado != NULL &&
              encontrado->estado == RESULTADO_NO_APLICA &&
              encontrado->valor == 0.0 &&
              encontrado->unidad[0] == '\0');

    /* Comprueba el rechazo de parámetros inválidos al registrar. */
    verificar("Rechazo de registro con parametro invalido",
              analisis_registrar_resultado(
                  &analisis, (Parametro)-1, 7.0, "pH"
              ) == ANALISIS_PARAMETRO_INVALIDO &&
              analisis_registrar_resultado(
                  &analisis, TOTAL_PARAMETROS, 7.0, "pH"
              ) == ANALISIS_PARAMETRO_INVALIDO);

    /* Comprueba el rechazo de valores numéricos no finitos. */
    verificar("Rechazo de valores numericos no finitos",
              analisis_registrar_resultado(
                  &analisis, PARAM_PH, NAN, "pH"
              ) == ANALISIS_VALOR_INVALIDO &&
              analisis_registrar_resultado(
                  &analisis, PARAM_PH, INFINITY, "pH"
              ) == ANALISIS_VALOR_INVALIDO &&
              analisis_registrar_resultado(
                  &analisis, PARAM_PH, -INFINITY, "pH"
              ) == ANALISIS_VALOR_INVALIDO);

    /* Comprueba el rechazo de unidades vacías. */
    verificar("Rechazo de unidad vacia",
              analisis_registrar_resultado(
                  &analisis, PARAM_PH, 7.0, ""
              ) == ANALISIS_UNIDAD_INVALIDA);

    /* Comprueba el rechazo de unidades que contienen espacios. */
    verificar("Rechazo de unidad con espacios",
              analisis_registrar_resultado(
                  &analisis, PARAM_PH, 7.0, "   \t\n"
              ) == ANALISIS_UNIDAD_INVALIDA);

    /* Comprueba el rechazo de unidades demasiado largas. */
    char unidad_larga[MAX_UNIDAD + 1];

    memset(unidad_larga, 'A', MAX_UNIDAD);
    unidad_larga[MAX_UNIDAD] = '\0';

    verificar("Rechazo de unidad demasiado larga",
              analisis_registrar_resultado(
                  &analisis, PARAM_PH, 7.0, unidad_larga
              ) == ANALISIS_UNIDAD_INVALIDA);

    /* Comprueba el rechazo de argumentos nulos al registrar. */
    verificar("Rechazo de argumentos nulos al registrar",
              analisis_registrar_resultado(
                  NULL, PARAM_PH, 7.0, "pH"
              ) == ANALISIS_ERROR_ARGUMENTO &&
              analisis_registrar_resultado(
                  &analisis, PARAM_PH, 7.0, NULL
              ) == ANALISIS_ERROR_ARGUMENTO);

    /* Comprueba el rechazo de argumentos inválidos al marcar parámetros. */
    verificar("Validacion de parametros no aplicables",
              analisis_marcar_no_aplica(
                  NULL, PARAM_PH
              ) == ANALISIS_ERROR_ARGUMENTO &&
              analisis_marcar_no_aplica(
                  &analisis, (Parametro)-1
              ) == ANALISIS_PARAMETRO_INVALIDO);

    /* Comprueba que una operación inválida no modifique resultados anteriores. */
    resultado = analisis_registrar_resultado(
        &analisis, PARAM_TURBIDEZ, 3.5, "NTU"
    );

    EstadoAnalisis resultado_invalido = analisis_registrar_resultado(
        &analisis, PARAM_TURBIDEZ, NAN, "NTU"
    );

    encontrado = analisis_consultar(&analisis, PARAM_TURBIDEZ);

    verificar("Conservacion de resultados ante errores",
              resultado == ANALISIS_OK &&
              resultado_invalido == ANALISIS_VALOR_INVALIDO &&
              encontrado != NULL &&
              encontrado->valor == 3.5 &&
              encontrado->estado == RESULTADO_ANALIZADO &&
              strcmp(encontrado->unidad, "NTU") == 0);

    /* Presenta el resumen de las pruebas. */
    printf("\nResultados de las pruebas:\n");
    printf("Aprobadas: %d\n", aprobadas);
    printf("Fallidas: %d\n", fallidas);

    /* Devuelve un código de error si alguna prueba falla. */
    return fallidas == 0 ? 0 : 1;
}
