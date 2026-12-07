
#include "../../src/almacenamiento.h"
#include "../../src/analisis.h"
#include "../../src/muestras.h"

#include <stdio.h>
#include <string.h>

#define ARCHIVO_PRUEBA_MUESTRAS "data/muestras.csv"
#define ARCHIVO_PRUEBA_RESULTADOS "data/resultados.csv"

static int pruebas_correctas = 0;
static int pruebas_fallidas = 0;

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

static void crear_muestra(
    Muestra *muestra,
    const char *codigo,
    const char *nombre,
    const char *lugar
)
{
    memset(muestra, 0, sizeof(*muestra));

    snprintf(muestra->codigo, sizeof(muestra->codigo), "%s", codigo);
    snprintf(muestra->nombre, sizeof(muestra->nombre), "%s", nombre);
    snprintf(muestra->fecha, sizeof(muestra->fecha), "2026-12-03");
    snprintf(muestra->lugar, sizeof(muestra->lugar), "%s", lugar);

    muestra->fuente = FUENTE_RIO;
    muestra->uso = USO_RIEGO;
}

static void preparar_analisis(AnalisisMuestra *analisis)
{
    analisis_inicializar(analisis);
}

static int archivo_contiene(const char *ruta, const char *texto)
{
    FILE *archivo = fopen(ruta, "r");

    if (archivo == NULL) {
        return 0;
    }

    char linea[1024];
    int encontrado = 0;

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        if (strstr(linea, texto) != NULL) {
            encontrado = 1;
            break;
        }
    }

    fclose(archivo);
    return encontrado;
}

int main(void)
{
    Muestra muestras[3] = {0};
    AnalisisMuestra analisis[3] = {0};

    Muestra muestras_cargadas[3] = {0};
    AnalisisMuestra analisis_cargados[3] = {0};

    Muestra nueva;
    int cantidad = 0;
    int cantidad_cargada = 0;
    EstadoAlmacenamiento estado;

    printf("\n========================================\n");
    printf(" PRUEBAS DEL MODULO DE ALMACENAMIENTO\n");
    printf("========================================\n\n");

    /* 1. Registro de la primera muestra */

    crear_muestra(
        &nueva,
        "M-001",
        "Muestra inicial",
        "Rio Ozama"
    );

    preparar_analisis(&analisis[0]);

    comprobar(
        muestras_registrar(muestras, &cantidad, &nueva) == MUESTRAS_OK,
        "Registro de la primera muestra"
    );

    /* 2. Registro de resultados */

    comprobar(
        analisis_registrar_resultado(
            &analisis[0], PARAM_PH, 7.2, "pH"
        ) == ANALISIS_OK,
        "Registro de un resultado de pH"
    );

    comprobar(
        analisis_registrar_resultado(
            &analisis[0], PARAM_TURBIDEZ, 3.5, "NTU"
        ) == ANALISIS_OK,
        "Registro de un resultado de turbidez"
    );

    comprobar(
        analisis_marcar_no_aplica(
            &analisis[0], PARAM_MERCURIO
        ) == ANALISIS_OK,
        "Marcado de un parametro como no aplicable"
    );

    /* 3. Rechazo de códigos duplicados */

    crear_muestra(
        &nueva,
        "M-001",
        "Muestra duplicada",
        "Otro lugar"
    );

    comprobar(
        muestras_registrar(muestras, &cantidad, &nueva) ==
        MUESTRAS_CODIGO_DUPLICADO,
        "Rechazo de una muestra con codigo duplicado"
    );

    /* 4. Guardado de una muestra */

    comprobar(
        almacenamiento_guardar(muestras, analisis, cantidad) ==
        ALMACENAMIENTO_OK,
        "Guardado de una muestra"
    );

    comprobar(
        archivo_contiene(ARCHIVO_PRUEBA_MUESTRAS, "M-001"),
        "El CSV de muestras contiene el codigo registrado"
    );

    comprobar(
        archivo_contiene(ARCHIVO_PRUEBA_RESULTADOS, "\"M-001\",1,"),
        "El CSV de resultados contiene el resultado de pH"
    );

    /* 5. Verificación de estados */

    comprobar(
        archivo_contiene(ARCHIVO_PRUEBA_RESULTADOS, "\"M-001\",0,0,0,"),
        "Se conserva un parametro no analizado"
    );

    comprobar(
        archivo_contiene(ARCHIVO_PRUEBA_RESULTADOS, "\"M-001\",10,0,2,"),
        "Se conserva un parametro no aplicable"
    );

    /* 6. Campos CSV con comas y comillas */

    crear_muestra(
        &nueva,
        "M-002",
        "Muestra \"Especial\"",
        "Sector Norte, zona 2"
    );

    preparar_analisis(&analisis[1]);

    comprobar(
        muestras_registrar(muestras, &cantidad, &nueva) == MUESTRAS_OK,
        "Registro de una muestra con comas y comillas"
    );

    comprobar(
        almacenamiento_guardar(muestras, analisis, cantidad) ==
        ALMACENAMIENTO_OK,
        "Guardado de varias muestras"
    );

    comprobar(
        archivo_contiene(
            ARCHIVO_PRUEBA_MUESTRAS,
            "\"Muestra \"\"Especial\"\"\""
        ),
        "Las comillas internas se duplican correctamente"
    );

    comprobar(
        archivo_contiene(
            ARCHIVO_PRUEBA_MUESTRAS,
            "\"Sector Norte, zona 2\""
        ),
        "Las comas se conservan dentro del campo CSV"
    );

    /* 7. Validación de argumentos */

    comprobar(
        almacenamiento_guardar(NULL, NULL, -1) ==
        ALMACENAMIENTO_ERROR_ARGUMENTO,
        "Rechazo de una cantidad negativa"
    );

    comprobar(
        almacenamiento_guardar(NULL, NULL, 1) ==
        ALMACENAMIENTO_ERROR_ARGUMENTO,
        "Rechazo de arreglos nulos con muestras pendientes"
    );

    comprobar(
        almacenamiento_guardar(NULL, NULL, MAX_MUESTRAS + 1) ==
        ALMACENAMIENTO_ERROR_ARGUMENTO,
        "Rechazo de una cantidad superior al limite"
    );

    /* 8. Recuperación de datos */

    estado = almacenamiento_cargar(
        muestras_cargadas,
        analisis_cargados,
        &cantidad_cargada
    );

    comprobar(
        estado == ALMACENAMIENTO_OK,
        "Carga correcta de los archivos CSV"
    );

    comprobar(
        cantidad_cargada == 2,
        "Recuperación de la cantidad de muestras"
    );

    comprobar(
        strcmp(muestras_cargadas[0].codigo, "M-001") == 0 &&
        strcmp(muestras_cargadas[0].nombre, "Muestra inicial") == 0 &&
        strcmp(muestras_cargadas[0].lugar, "Rio Ozama") == 0,
        "Recuperación de los datos de la primera muestra"
    );

    comprobar(
        strcmp(muestras_cargadas[1].codigo, "M-002") == 0 &&
        strcmp(
            muestras_cargadas[1].nombre,
            "Muestra \"Especial\""
        ) == 0 &&
        strcmp(
            muestras_cargadas[1].lugar,
            "Sector Norte, zona 2"
        ) == 0,
        "Recuperación de campos CSV con comas y comillas"
    );

    comprobar(
        analisis_cargados[0].resultados[PARAM_PH].estado ==
            RESULTADO_ANALIZADO &&
        analisis_cargados[0].resultados[PARAM_PH].valor == 7.2 &&
        strcmp(
            analisis_cargados[0].resultados[PARAM_PH].unidad,
            "pH"
        ) == 0,
        "Recuperación del resultado de pH"
    );

    comprobar(
        analisis_cargados[0].resultados[PARAM_TURBIDEZ].estado ==
            RESULTADO_ANALIZADO &&
        analisis_cargados[0].resultados[PARAM_TURBIDEZ].valor == 3.5 &&
        strcmp(
            analisis_cargados[0].resultados[PARAM_TURBIDEZ].unidad,
            "NTU"
        ) == 0,
        "Recuperación del resultado de turbidez"
    );

    comprobar(
        analisis_cargados[0].resultados[PARAM_TEMPERATURA].estado ==
            RESULTADO_NO_ANALIZADO,
        "Recuperación del estado no analizado"
    );

    comprobar(
        analisis_cargados[0].resultados[PARAM_MERCURIO].estado ==
            RESULTADO_NO_APLICA,
        "Recuperación del estado no aplicable"
    );

    comprobar(
        analisis_cargados[1].resultados[PARAM_PH].estado ==
            RESULTADO_NO_ANALIZADO,
        "Recuperación de resultados inicializados de la segunda muestra"
    );

    /* 9. Guardado de cero muestras */

    comprobar(
        almacenamiento_guardar(NULL, NULL, 0) == ALMACENAMIENTO_OK,
        "Guardado de cero muestras"
    );

    comprobar(
        archivo_contiene(
            ARCHIVO_PRUEBA_MUESTRAS,
            "codigo,nombre,fecha,lugar,fuente,uso"
        ),
        "El CSV conserva su encabezado sin registros"
    );

    /* 10. Recuperación de cero muestras */

    cantidad_cargada = -1;

    estado = almacenamiento_cargar(
        muestras_cargadas,
        analisis_cargados,
        &cantidad_cargada
    );

    comprobar(
        estado == ALMACENAMIENTO_OK && cantidad_cargada == 0,
        "Carga correcta de archivos sin muestras"
    );

    /* 11. Resumen */

    printf("\n========================================\n");
    printf(" RESULTADOS DE LAS PRUEBAS\n");
    printf("========================================\n");

    printf("Correctas: %d\n", pruebas_correctas);
    printf("Fallidas:  %d\n", pruebas_fallidas);

    if (pruebas_fallidas == 0) {
        printf("\nTodas las pruebas finalizaron correctamente.\n");
        return 0;
    }

    printf("\nSe encontraron errores en las pruebas.\n");
    return 1;
}
