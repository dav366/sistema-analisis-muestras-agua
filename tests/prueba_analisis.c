
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../src/analisis.h"

/* Verifica las funciones de administración de resultados. */
int main(void) {

    /* Inicializa la estructura de resultados. */
    AnalisisMuestra analisis;
    analisis_inicializar(&analisis);

    /* Comprueba que todos los parámetros comiencen sin analizar. */
    for (int i = 0; i < TOTAL_PARAMETROS; i++) {

        assert(analisis.resultados[i].parametro == (Parametro)i);
        assert(analisis.resultados[i].valor == 0.0);
        assert(analisis.resultados[i].estado == RESULTADO_NO_ANALIZADO);
        assert(analisis.resultados[i].unidad[0] == '\0');
    }

    printf("Inicializacion de resultados: CORRECTO\n");

    /* Comprueba que la inicialización admita un puntero nulo. */
    analisis_inicializar(NULL);
    printf("Inicializacion con argumento nulo: CORRECTO\n");

    /* Registra un resultado para el parámetro pH. */
    EstadoAnalisis resultado = analisis_registrar_resultado(
        &analisis, PARAM_PH, 7.2, "pH"
    );

    printf("Registro de resultado: %s\n",
           resultado == ANALISIS_OK ? "CORRECTO" : "ERROR");

    /* Consulta el resultado registrado. */
    const ResultadoAnalisis *encontrado = analisis_consultar(
        &analisis, PARAM_PH
    );

    assert(encontrado != NULL);
    assert(encontrado->valor == 7.2);
    assert(encontrado->estado == RESULTADO_ANALIZADO);
    assert(strcmp(encontrado->unidad, "pH") == 0);

    printf("Consulta de resultado existente: CORRECTO\n");

    /* Actualiza un resultado previamente registrado. */
    resultado = analisis_registrar_resultado(
        &analisis, PARAM_PH, 7.5, "pH"
    );

    encontrado = analisis_consultar(&analisis, PARAM_PH);

    assert(resultado == ANALISIS_OK);
    assert(encontrado->valor == 7.5);

    printf("Actualizacion de resultado: CORRECTO\n");

    /* Comprueba la consulta de parámetros inválidos. */
    assert(analisis_consultar(&analisis, (Parametro)-1) == NULL);
    assert(analisis_consultar(&analisis, TOTAL_PARAMETROS) == NULL);

    printf("Rechazo de parametros invalidos: CORRECTO\n");

    /* Comprueba la consulta con un argumento nulo. */
    assert(analisis_consultar(NULL, PARAM_PH) == NULL);

    printf("Rechazo de consulta con argumento nulo: CORRECTO\n");

    /* Marca un parámetro como no aplicable. */
    resultado = analisis_marcar_no_aplica(
        &analisis, PARAM_MERCURIO
    );

    encontrado = analisis_consultar(&analisis, PARAM_MERCURIO);

    assert(resultado == ANALISIS_OK);
    assert(encontrado->estado == RESULTADO_NO_APLICA);
    assert(encontrado->valor == 0.0);
    assert(encontrado->unidad[0] == '\0');

    printf("Marcado de parametro no aplicable: CORRECTO\n");

    /* Comprueba el rechazo de parámetros inválidos al registrar. */
    resultado = analisis_registrar_resultado(
        &analisis, (Parametro)-1, 7.0, "pH"
    );

    assert(resultado == ANALISIS_PARAMETRO_INVALIDO);

    resultado = analisis_registrar_resultado(
        &analisis, TOTAL_PARAMETROS, 7.0, "pH"
    );

    assert(resultado == ANALISIS_PARAMETRO_INVALIDO);

    printf("Rechazo de registro con parametro invalido: CORRECTO\n");

    /* Comprueba el rechazo de valores numéricos no finitos. */
    assert(
        analisis_registrar_resultado(
            &analisis, PARAM_PH, NAN, "pH"
        ) == ANALISIS_VALOR_INVALIDO
    );

    assert(
        analisis_registrar_resultado(
            &analisis, PARAM_PH, INFINITY, "pH"
        ) == ANALISIS_VALOR_INVALIDO
    );

    assert(
        analisis_registrar_resultado(
            &analisis, PARAM_PH, -INFINITY, "pH"
        ) == ANALISIS_VALOR_INVALIDO
    );

    printf("Rechazo de valores numericos invalidos: CORRECTO\n");

    /* Comprueba el rechazo de unidades vacías. */
    assert(
        analisis_registrar_resultado(
            &analisis, PARAM_PH, 7.0, ""
        ) == ANALISIS_UNIDAD_INVALIDA
    );

    /* Comprueba el rechazo de unidades que contienen espacios. */
    assert(
        analisis_registrar_resultado(
            &analisis, PARAM_PH, 7.0, "   \t\n"
        ) == ANALISIS_UNIDAD_INVALIDA
    );

    /* Comprueba el rechazo de unidades demasiado largas. */
    char unidad_larga[MAX_UNIDAD + 1];

    memset(unidad_larga, 'A', MAX_UNIDAD);
    unidad_larga[MAX_UNIDAD] = '\0';

    assert(
        analisis_registrar_resultado(
            &analisis, PARAM_PH, 7.0, unidad_larga
        ) == ANALISIS_UNIDAD_INVALIDA
    );

    printf("Validacion de unidades: CORRECTO\n");

    /* Comprueba el rechazo de argumentos nulos al registrar. */
    assert(
        analisis_registrar_resultado(
            NULL, PARAM_PH, 7.0, "pH"
        ) == ANALISIS_ERROR_ARGUMENTO
    );

    assert(
        analisis_registrar_resultado(
            &analisis, PARAM_PH, 7.0, NULL
        ) == ANALISIS_ERROR_ARGUMENTO
    );

    printf("Validacion de argumentos nulos: CORRECTO\n");

    /* Comprueba el rechazo de argumentos nulos al marcar parámetros. */
    assert(
        analisis_marcar_no_aplica(
            NULL, PARAM_PH
        ) == ANALISIS_ERROR_ARGUMENTO
    );

    assert(
        analisis_marcar_no_aplica(
            &analisis, (Parametro)-1
        ) == ANALISIS_PARAMETRO_INVALIDO
    );

    printf("Validacion de parametros no aplicables: CORRECTO\n");

    /* Comprueba que una operación inválida no modifique resultados anteriores. */
    resultado = analisis_registrar_resultado(
        &analisis, PARAM_TURBIDEZ, 3.5, "NTU"
    );

    assert(resultado == ANALISIS_OK);

    resultado = analisis_registrar_resultado(
        &analisis, PARAM_TURBIDEZ, NAN, "NTU"
    );

    assert(resultado == ANALISIS_VALOR_INVALIDO);

    encontrado = analisis_consultar(&analisis, PARAM_TURBIDEZ);

    assert(encontrado != NULL);
    assert(encontrado->valor == 3.5);
    assert(encontrado->estado == RESULTADO_ANALIZADO);
    assert(strcmp(encontrado->unidad, "NTU") == 0);

    printf("Conservacion de resultados ante errores: CORRECTO\n");

    /* Muestra el resultado final de las pruebas. */
    printf("\nTodas las pruebas finalizaron correctamente.\n");

    return 0;
}
