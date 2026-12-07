#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../src/informes.h"
#include "../../src/analisis.h"
#include "../../src/diagnostico.h"

/* ============================================================
 *  SISTEMA DE ANALISIS DE MUESTRAS DE AGUA
 *  Pruebas del modulo de generacion de informes.
 * ============================================================ */

#define RUTA_PRUEBA "build/informe_prueba.txt"

static int pruebas_correctas = 0;
static int pruebas_fallidas = 0;


/* Registra el resultado de una prueba. */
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


/* Prepara una muestra de prueba. */
static void preparar_muestra(Muestra *muestra)
{
    strcpy(muestra->codigo, "M-001");
    strcpy(muestra->nombre, "Muestra de prueba");
    strcpy(muestra->fecha, "04/12/2026");
    strcpy(muestra->lugar, "Laboratorio ITLA");

    muestra->fuente = FUENTE_RIO;
    muestra->uso = USO_CONSUMO_HUMANO;
}


/* Prepara criterios artificiales para las pruebas. */
static void preparar_criterios(
    CriterioReferencia criterios[]
)
{
    for (int i = 0; i < TOTAL_PARAMETROS; i++) {

        criterios[i].parametro = (Parametro)i;
        criterios[i].valor_minimo = -1000.0;
        criterios[i].valor_maximo = 1000.0;
        criterios[i].tiene_minimo = 1;
        criterios[i].tiene_maximo = 1;

        strcpy(
            criterios[i].fuente_referencia,
            "Criterio artificial de prueba"
        );
    }
}


/* Registra resultados para todos los parametros. */
static void preparar_analisis(
    AnalisisMuestra *analisis
)
{
    analisis_inicializar(analisis);

    for (int i = 0; i < TOTAL_PARAMETROS; i++) {

        EstadoAnalisis estado = analisis_registrar_resultado(
            analisis,
            (Parametro)i,
            10.0 + i,
            "unidad"
        );

        if (estado != ANALISIS_OK) {
            printf("[ERROR] No se pudo preparar el parametro %d\n", i);
            exit(EXIT_FAILURE);
        }
    }
}


/* Genera las evaluaciones individuales y el resumen. */
static int preparar_diagnostico(
    const AnalisisMuestra *analisis,
    const CriterioReferencia criterios[],
    EvaluacionParametro evaluaciones[],
    InformeDiagnostico *diagnostico
)
{
    for (int i = 0; i < TOTAL_PARAMETROS; i++) {

        EstadoOperacionDiagnostico estado =
            diagnostico_evaluar_parametro(
                &analisis->resultados[i],
                criterios,
                TOTAL_PARAMETROS,
                &evaluaciones[i]
            );

        if (estado != DIAGNOSTICO_OK) {
            return 0;
        }
    }

    return diagnostico_evaluar_muestra(
        analisis,
        criterios,
        TOTAL_PARAMETROS,
        diagnostico
    ) == DIAGNOSTICO_OK;
}


/* Comprueba si el archivo contiene un texto. */
static int archivo_contiene(
    const char *contenido,
    const char *texto
)
{
    return strstr(contenido, texto) != NULL;
}


/* Lee el informe generado. */
static int leer_informe(char contenido[], size_t capacidad)
{
    FILE *archivo = fopen(RUTA_PRUEBA, "r");

    if (archivo == NULL) {
        return 0;
    }

    size_t cantidad = fread(
        contenido,
        1,
        capacidad - 1,
        archivo
    );

    contenido[cantidad] = '\0';

    int correcto = !ferror(archivo);

    fclose(archivo);

    return correcto;
}


int main(void)
{
    Muestra muestra;
    AnalisisMuestra analisis;
    CriterioReferencia criterios[TOTAL_PARAMETROS];

    EvaluacionParametro evaluaciones[TOTAL_PARAMETROS];
    InformeDiagnostico diagnostico;

    char contenido[16000];
    int preparado;

    printf("\n========================================\n");
    printf(" PRUEBAS DEL MODULO DE INFORMES\n");
    printf("========================================\n\n");

    /* --------------------------------------------------------
     *  1. PREPARACION DE LOS DATOS
     * -------------------------------------------------------- */

    preparar_muestra(&muestra);
    preparar_criterios(criterios);
    preparar_analisis(&analisis);

    preparado = preparar_diagnostico(
        &analisis,
        criterios,
        evaluaciones,
        &diagnostico
    );

    comprobar(
        preparado,
        "Preparacion de muestra, analisis y diagnostico"
    );

    comprobar(
        diagnostico.estado == DIAGNOSTICO_COMPLETO,
        "Diagnostico general completo"
    );

    comprobar(
        diagnostico.total_evaluados == TOTAL_PARAMETROS,
        "Evaluacion de los 22 parametros"
    );

    if (!preparado) {
        printf("\nNo se pueden continuar las pruebas.\n");
        return EXIT_FAILURE;
    }

    /* --------------------------------------------------------
     *  2. FUNCIONES DE CONVERSION A TEXTO
     * -------------------------------------------------------- */

    comprobar(
        strcmp(informes_fuente_texto(FUENTE_RIO), "Rio") == 0,
        "Conversion del tipo de fuente"
    );

    comprobar(
        strcmp(
            informes_uso_texto(USO_CONSUMO_HUMANO),
            "Consumo humano"
        ) == 0,
        "Conversion del uso previsto"
    );

    comprobar(
        strcmp(
            informes_parametro_texto(PARAM_PH),
            "pH"
        ) == 0,
        "Conversion del nombre de un parametro"
    );

    comprobar(
        strcmp(
            informes_parametro_texto(TOTAL_PARAMETROS),
            "Parametro desconocido"
        ) == 0,
        "Control de parametro desconocido"
    );

    /* --------------------------------------------------------
     *  3. GENERACION DEL INFORME
     * -------------------------------------------------------- */

    remove(RUTA_PRUEBA);

    EstadoInformes estado = informes_guardar(
        RUTA_PRUEBA,
        &muestra,
        &analisis,
        evaluaciones,
        &diagnostico
    );

    comprobar(
        estado == INFORMES_OK,
        "Generacion del informe en archivo"
    );

    comprobar(
        leer_informe(contenido, sizeof(contenido)),
        "Lectura del informe generado"
    );

    comprobar(
        archivo_contiene(
            contenido,
            "INFORME DE ANALISIS DE MUESTRA DE AGUA"
        ),
        "Encabezado del informe"
    );

    comprobar(
        archivo_contiene(contenido, "M-001"),
        "Datos generales de la muestra"
    );

    comprobar(
        archivo_contiene(contenido, "Laboratorio ITLA"),
        "Lugar de procedencia"
    );

    comprobar(
        archivo_contiene(contenido, "[FISICOQUIMICO]"),
        "Grupo fisicoquimico"
    );

    comprobar(
        archivo_contiene(contenido, "[QUIMICO]"),
        "Grupo quimico"
    );

    comprobar(
        archivo_contiene(contenido, "[MICROBIOLOGICO]"),
        "Grupo microbiologico"
    );

    comprobar(
        archivo_contiene(contenido, "Temperatura"),
        "Nombre de parametro en el informe"
    );

    comprobar(
        archivo_contiene(contenido, "pH"),
        "Registro del parametro pH"
    );

    comprobar(
        archivo_contiene(contenido, "RESUMEN DEL DIAGNOSTICO"),
        "Resumen del diagnostico"
    );

    comprobar(
        archivo_contiene(
            contenido,
            "certificacion de potabilidad"
        ),
        "Observacion sobre la potabilidad"
    );

    /* --------------------------------------------------------
     *  4. VALIDACION DE ARGUMENTOS
     * -------------------------------------------------------- */

    comprobar(
        informes_guardar(
            NULL,
            &muestra,
            &analisis,
            evaluaciones,
            &diagnostico
        ) == INFORMES_ERROR_ARGUMENTO,
        "Rechazo de ruta nula"
    );

    comprobar(
        informes_guardar(
            "",
            &muestra,
            &analisis,
            evaluaciones,
            &diagnostico
        ) == INFORMES_ERROR_ARGUMENTO,
        "Rechazo de ruta vacia"
    );

    comprobar(
        informes_guardar(
            RUTA_PRUEBA,
            NULL,
            &analisis,
            evaluaciones,
            &diagnostico
        ) == INFORMES_ERROR_ARGUMENTO,
        "Rechazo de muestra nula"
    );

    comprobar(
        informes_guardar(
            RUTA_PRUEBA,
            &muestra,
            NULL,
            evaluaciones,
            &diagnostico
        ) == INFORMES_ERROR_ARGUMENTO,
        "Rechazo de analisis nulo"
    );

    comprobar(
        informes_guardar(
            RUTA_PRUEBA,
            &muestra,
            &analisis,
            NULL,
            &diagnostico
        ) == INFORMES_ERROR_ARGUMENTO,
        "Rechazo de evaluaciones nulas"
    );

    comprobar(
        informes_guardar(
            RUTA_PRUEBA,
            &muestra,
            &analisis,
            evaluaciones,
            NULL
        ) == INFORMES_ERROR_ARGUMENTO,
        "Rechazo de diagnostico nulo"
    );

    comprobar(
        informes_mostrar(
            NULL,
            &analisis,
            evaluaciones,
            &diagnostico
        ) == INFORMES_ERROR_ARGUMENTO,
        "Rechazo de argumentos invalidos en consola"
    );

    /* --------------------------------------------------------
     *  5. COHERENCIA DEL DIAGNOSTICO
     * -------------------------------------------------------- */

    InformeDiagnostico diagnostico_invalido = diagnostico;
    diagnostico_invalido.dentro_referencia++;

    comprobar(
        informes_guardar(
            RUTA_PRUEBA,
            &muestra,
            &analisis,
            evaluaciones,
            &diagnostico_invalido
        ) == INFORMES_ERROR_ARGUMENTO,
        "Rechazo de resumen diagnostico inconsistente"
    );

    EvaluacionParametro evaluaciones_invalidas[TOTAL_PARAMETROS];

    memcpy(
        evaluaciones_invalidas,
        evaluaciones,
        sizeof(evaluaciones)
    );

    evaluaciones_invalidas[0].estado = PARAMETRO_FUERA_REFERENCIA;

    comprobar(
        informes_guardar(
            RUTA_PRUEBA,
            &muestra,
            &analisis,
            evaluaciones_invalidas,
            &diagnostico
        ) == INFORMES_ERROR_ARGUMENTO,
        "Rechazo de evaluacion individual inconsistente"
    );

    /* --------------------------------------------------------
     *  6. VALIDACION DE ARCHIVOS
     * -------------------------------------------------------- */

    comprobar(
        informes_guardar(
            "build/carpeta_inexistente/informe.txt",
            &muestra,
            &analisis,
            evaluaciones,
            &diagnostico
        ) == INFORMES_ERROR_APERTURA,
        "Control de error al abrir archivo"
    );

    comprobar(
        leer_informe(contenido, sizeof(contenido)) &&
        archivo_contiene(
            contenido,
            "INFORME DE ANALISIS DE MUESTRA DE AGUA"
        ),
        "Conservacion del informe ante argumentos invalidos"
    );

    /* --------------------------------------------------------
     *  7. MENSAJES DE ERROR
     * -------------------------------------------------------- */

    comprobar(
        strcmp(
            informes_error_texto(INFORMES_OK),
            "Operacion realizada correctamente"
        ) == 0,
        "Descripcion del estado correcto"
    );

    comprobar(
        strcmp(
            informes_error_texto(INFORMES_ERROR_ARGUMENTO),
            "Argumento invalido"
        ) == 0,
        "Descripcion del error de argumentos"
    );

    comprobar(
        strcmp(
            informes_error_texto(INFORMES_ERROR_APERTURA),
            "No se pudo abrir el archivo"
        ) == 0,
        "Descripcion del error de apertura"
    );

    comprobar(
        strcmp(
            informes_error_texto(INFORMES_ERROR_ESCRITURA),
            "Error al escribir el informe"
        ) == 0,
        "Descripcion del error de escritura"
    );

    comprobar(
        strcmp(
            informes_error_texto((EstadoInformes)99),
            "Error desconocido"
        ) == 0,
        "Control de estado desconocido"
    );

    /* --------------------------------------------------------
     *  8. RESUMEN DE LAS PRUEBAS
     * -------------------------------------------------------- */

    printf("\n========================================\n");
    printf(" RESULTADO DE LAS PRUEBAS\n");
    printf("========================================\n");

    printf("Pruebas correctas: %d\n", pruebas_correctas);
    printf("Pruebas fallidas:  %d\n", pruebas_fallidas);
    printf("Total:             %d\n", pruebas_correctas + pruebas_fallidas);

    remove(RUTA_PRUEBA);

    if (pruebas_fallidas > 0) {
        printf("\nRESULTADO: SE DETECTARON ERRORES.\n");
        return EXIT_FAILURE;
    }

    printf("\nRESULTADO: TODAS LAS PRUEBAS FUERON CORRECTAS.\n");

    return EXIT_SUCCESS;
}