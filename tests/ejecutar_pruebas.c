
/*****************************************************************************************************/
/*                                                                                                   */
/* Proyecto: Sistema de Análisis de Muestras de Agua                                                 */
/* Archivo: ejecutar_pruebas.c                                                                       */
/* Descripción: Ejecutor de pruebas automatizadas para el módulo de diagnóstico.                     */
/*                                                                                                   */
/*****************************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/analisis.h"
#include "../src/diagnostico.h"

/* ============================================================
 *  1. FUNCIÓN PRINCIPAL
 * ============================================================ */

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Uso: ejecutar_pruebas archivo_temporal\n");
        return EXIT_FAILURE;
    }

    FILE *archivo = fopen(argv[1], "r");

    if (archivo == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo de entrada.\n");
        return EXIT_FAILURE;
    }

    AnalisisMuestra analisis;
    CriterioReferencia criterios[TOTAL_PARAMETROS] = {0};
    InformeDiagnostico informe;

    analisis_inicializar(&analisis);

    int cantidad_resultados;

    if (fscanf(archivo, "%d", &cantidad_resultados) != 1 ||
        cantidad_resultados < 0 ||
        cantidad_resultados > TOTAL_PARAMETROS) {

        fclose(archivo);
        fprintf(stderr, "Cantidad de resultados invalida.\n");
        return EXIT_FAILURE;
    }

    int registrados[TOTAL_PARAMETROS] = {0};

    /* --------------------------------------------------------
     *  2. CARGA DE RESULTADOS
     * -------------------------------------------------------- */

    for (int i = 0; i < cantidad_resultados; i++) {

        int parametro;
        int estado;
        double valor;
        char unidad[MAX_UNIDAD];

        if (fscanf(
                archivo,
                "%d %d %lf %19s",
                &parametro,
                &estado,
                &valor,
                unidad
            ) != 4) {

            fclose(archivo);
            fprintf(stderr, "Error leyendo resultados.\n");
            return EXIT_FAILURE;
        }

        if (parametro < 0 ||
            parametro >= TOTAL_PARAMETROS ||
            registrados[parametro]) {

            fclose(archivo);
            fprintf(stderr, "Parametro invalido o duplicado.\n");
            return EXIT_FAILURE;
        }

        registrados[parametro] = 1;

        EstadoAnalisis resultado;

        if (estado == 0) {

            resultado = analisis_registrar_resultado(
                &analisis,
                (Parametro)parametro,
                valor,
                unidad
            );

        } else if (estado == 1) {

            resultado = analisis_marcar_no_aplica(
                &analisis,
                (Parametro)parametro
            );

        } else {

            fclose(archivo);
            fprintf(stderr, "Estado de resultado invalido.\n");
            return EXIT_FAILURE;
        }

        if (resultado != ANALISIS_OK) {

            fclose(archivo);
            fprintf(stderr, "Error registrando resultado.\n");
            return EXIT_FAILURE;
        }
    }

    /* --------------------------------------------------------
     *  3. CARGA DE CRITERIOS
     * -------------------------------------------------------- */

    int cantidad_criterios;

    if (fscanf(archivo, "%d", &cantidad_criterios) != 1 ||
        cantidad_criterios < 0 ||
        cantidad_criterios > TOTAL_PARAMETROS) {

        fclose(archivo);
        fprintf(stderr, "Cantidad de criterios invalida.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < cantidad_criterios; i++) {

        int parametro;
        int tiene_minimo;
        int tiene_maximo;

        double minimo;
        double maximo;

        char fuente[MAX_REFERENCIA];

        if (fscanf(
                archivo,
                "%d %d %lf %d %lf %199s",
                &parametro,
                &tiene_minimo,
                &minimo,
                &tiene_maximo,
                &maximo,
                fuente
            ) != 6) {

            fclose(archivo);
            fprintf(stderr, "Error leyendo criterios.\n");
            return EXIT_FAILURE;
        }

        if (parametro < 0 || parametro >= TOTAL_PARAMETROS) {

            fclose(archivo);
            fprintf(stderr, "Parametro de criterio invalido.\n");
            return EXIT_FAILURE;
        }

        criterios[i].parametro = (Parametro)parametro;
        criterios[i].tiene_minimo = tiene_minimo;
        criterios[i].tiene_maximo = tiene_maximo;
        criterios[i].valor_minimo = minimo;
        criterios[i].valor_maximo = maximo;

        snprintf(
            criterios[i].fuente_referencia,
            MAX_REFERENCIA,
            "%s",
            fuente
        );
    }

    fclose(archivo);

    /* --------------------------------------------------------
     *  4. EJECUCIÓN DEL DIAGNÓSTICO
     * -------------------------------------------------------- */

    EstadoOperacionDiagnostico estado =
        diagnostico_evaluar_muestra(
            &analisis,
            criterios,
            cantidad_criterios,
            &informe
        );

    if (estado != DIAGNOSTICO_OK) {

        fprintf(
            stderr,
            "Error de diagnostico: %s\n",
            diagnostico_error_texto(estado)
        );

        return EXIT_FAILURE;
    }

    /* --------------------------------------------------------
     *  5. SALIDA ESTRUCTURADA PARA PYTHON
     * -------------------------------------------------------- */

    printf(
        "OK %d %d %d %d %d %d %d\n",
        informe.estado,
        informe.dentro_referencia,
        informe.fuera_referencia,
        informe.sin_referencia,
        informe.no_analizados,
        informe.no_aplicables,
        informe.total_evaluados
    );

    return EXIT_SUCCESS;
}