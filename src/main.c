
/*****************************************************************************************************/
/*                                                                                                   */
/* Programación para Mecatrónicos                                                                    */
/*                                                                                                   */
/* Nombre: Omar David Guzmán Guerrero                                                                */
/* Matrícula: 2024-1884                                                                              */
/* Correo: 20241884@itla.edu.do                                                                      */
/* Sección: Sábados                                                                                  */
/* Proyecto: Sistema de Análisis de Muestras de Agua                                                 */
/* Link del Repositorio: https://github.com/omardavidguzman/sistema-analisis-muestras-agua           */
/*                                                                                                   */
/*****************************************************************************************************/

/* PROYECTO FINAL: SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

#include "tipos.h"
#include "muestras.h"
#include "analisis.h"
#include "diagnostico.h"
#include "informes.h"
#include "almacenamiento.h"

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Archivo principal del sistema.
 * ============================================================ */

/* ============================================================
 *  1. FUNCIONES DE ENTRADA Y VALIDACIÓN
 * ============================================================ */

static int leer_opcion(int *opcion, int minimo, int maximo)
{
    char entrada[100];
    char *fin;
    long valor;
    size_t longitud;

    if (opcion == NULL || minimo > maximo) {
        return -1;
    }

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return -1;
    }

    longitud = strlen(entrada);

    if (longitud > 0 && entrada[longitud - 1] == '\n') {
        entrada[longitud - 1] = '\0';
    } else {
        int caracter;

        while ((caracter = getchar()) != '\n' && caracter != EOF) {
            /* Descarta el resto de la entrada. */
        }

        return 0;
    }

    errno = 0;
    valor = strtol(entrada, &fin, 10);

    while (isspace((unsigned char)*fin)) {
        fin++;
    }

    if (entrada == fin || *fin != '\0' || errno == ERANGE) {
        return 0;
    }

    if (valor < minimo || valor > maximo) {
        return 0;
    }

    *opcion = (int)valor;

    return 1;
}

static int leer_texto(
    const char *mensaje,
    char destino[],
    size_t capacidad
)
{
    size_t longitud;

    if (mensaje == NULL || destino == NULL || capacidad < 2) {
        return 0;
    }

    printf("%s", mensaje);

    if (fgets(destino, (int)capacidad, stdin) == NULL) {
        return 0;
    }

    longitud = strlen(destino);

    if (longitud > 0 && destino[longitud - 1] == '\n') {
        destino[longitud - 1] = '\0';
    } else {
        int caracter;

        while ((caracter = getchar()) != '\n' && caracter != EOF) {
            /* Descarta los caracteres sobrantes. */
        }

        printf("\nError: el texto supera la longitud permitida.\n");
        return 0;
    }

    if (destino[0] == '\0') {
        printf("\nError: este campo no puede quedar vacío.\n");
        return 0;
    }

    return 1;
}

static int leer_fuente(void)
{
    int opcion;

    printf("\nTipo de fuente de agua:\n");
    printf("1. Río\n");
    printf("2. Lago\n");
    printf("3. Pozo\n");
    printf("4. Cisterna\n");
    printf("5. Red potable\n");
    printf("6. Otra\n");
    printf("Seleccione una opción: ");

    if (leer_opcion(&opcion, 1, 6) != 1) {
        printf("\nOpción inválida.\n");
        return -1;
    }

    return opcion - 1;
}

static int leer_uso(void)
{
    int opcion;

    printf("\nUso previsto del agua:\n");
    printf("1. Consumo humano\n");
    printf("2. Riego\n");
    printf("3. Recreación\n");
    printf("4. Doméstico\n");
    printf("5. Industrial\n");
    printf("6. Otro\n");
    printf("Seleccione una opción: ");

    if (leer_opcion(&opcion, 1, 6) != 1) {
        printf("\nOpción inválida.\n");
        return -1;
    }

    return opcion - 1;
}

/* ============================================================
 *  2. FUNCIONES DE PRESENTACIÓN
 * ============================================================ */

static int mostrar_menu(void)
{
    int opcion;

    printf("\n");
    printf("============================================\n");
    printf("       SISTEMA DE ANÁLISIS DE AGUA\n");
    printf("============================================\n");
    printf("1. Administración de muestras\n");
    printf("2. Registro de análisis\n");
    printf("3. Diagnóstico de muestras\n");
    printf("4. Generación de informes\n");
    printf("5. Salir\n");
    printf("--------------------------------------------\n");
    printf("Seleccione una opción: ");

    if (leer_opcion(&opcion, 1, 5) != 1) {
        return -1;
    }

    return opcion;
}

static int mostrar_submenu(
    const char *titulo,
    const char *opciones[],
    int cantidad
)
{
    int opcion;
    int i;

    if (titulo == NULL || opciones == NULL || cantidad < 1) {
        return -1;
    }

    printf("\n============================================\n");
    printf(" %s\n", titulo);
    printf("============================================\n");

    for (i = 0; i < cantidad; i++) {
        printf("%d. %s\n", i + 1, opciones[i]);
    }

    printf("--------------------------------------------\n");
    printf("Seleccione una opción: ");

    if (leer_opcion(&opcion, 1, cantidad) != 1) {
        return -1;
    }

    return opcion;
}

static const char *fuente_texto(TipoFuenteAgua fuente)
{
    switch (fuente) {
        case FUENTE_RIO:
            return "Río";

        case FUENTE_LAGO:
            return "Lago";

        case FUENTE_POZO:
            return "Pozo";

        case FUENTE_CISTERNA:
            return "Cisterna";

        case FUENTE_RED_POTABLE:
            return "Red potable";

        case FUENTE_OTRA:
            return "Otra";

        default:
            return "Desconocida";
    }
}

static const char *uso_texto(UsoPrevisto uso)
{
    switch (uso) {
        case USO_CONSUMO_HUMANO:
            return "Consumo humano";

        case USO_RIEGO:
            return "Riego";

        case USO_RECREACION:
            return "Recreación";

        case USO_DOMESTICO:
            return "Doméstico";

        case USO_INDUSTRIAL:
            return "Industrial";

        case USO_OTRO:
            return "Otro";

        default:
            return "Desconocido";
    }
}

/* ============================================================
 *  3. ADMINISTRACIÓN DE MUESTRAS
 * ============================================================ */

static void registrar_muestra(
    Muestra muestras[],
    AnalisisMuestra analisis[],
    int *cantidad
)
{
    Muestra nueva = {0};
    EstadoMuestras estado;
    EstadoAlmacenamiento estado_guardado;
    int fuente;
    int uso;
    int indice;

    if (muestras == NULL || analisis == NULL || cantidad == NULL) {
        printf("\nError: no se pudo acceder a los datos del sistema.\n");
        return;
    }

    if (*cantidad >= MAX_MUESTRAS) {
        printf("\nNo se pueden registrar más muestras.\n");
        return;
    }

    printf("\n============================================\n");
    printf("           REGISTRO DE MUESTRA\n");
    printf("============================================\n");

    if (!leer_texto(
            "Código de la muestra: ",
            nueva.codigo,
            sizeof(nueva.codigo)
        )) {
        return;
    }

    if (!leer_texto(
            "Nombre o descripción: ",
            nueva.nombre,
            sizeof(nueva.nombre)
        )) {
        return;
    }

    if (!leer_texto(
            "Fecha de recolección: ",
            nueva.fecha,
            sizeof(nueva.fecha)
        )) {
        return;
    }

    if (!leer_texto(
            "Lugar de recolección: ",
            nueva.lugar,
            sizeof(nueva.lugar)
        )) {
        return;
    }

    fuente = leer_fuente();

    if (fuente < 0) {
        return;
    }

    uso = leer_uso();

    if (uso < 0) {
        return;
    }

    nueva.fuente = (TipoFuenteAgua)fuente;
    nueva.uso = (UsoPrevisto)uso;

    estado = muestras_registrar(
        muestras,
        cantidad,
        &nueva
    );

    if (estado != MUESTRAS_OK) {
        printf(
            "\nNo se pudo registrar la muestra: %d\n",
            estado
        );
        return;
    }

    indice = *cantidad - 1;

    analisis_inicializar(&analisis[indice]);

    estado_guardado = almacenamiento_guardar(
        muestras,
        analisis,
        *cantidad
    );

    if (estado_guardado != ALMACENAMIENTO_OK) {
        (*cantidad)--;

        memset(
            &muestras[*cantidad],
            0,
            sizeof(Muestra)
        );

        memset(
            &analisis[*cantidad],
            0,
            sizeof(AnalisisMuestra)
        );

        printf(
            "\nError al guardar los datos: %s\n",
            almacenamiento_estado_texto(estado_guardado)
        );

        printf("El registro fue revertido en memoria.\n");
        return;
    }

    printf("\nMuestra registrada correctamente.\n");
    printf("Código: %s\n", nueva.codigo);
    printf("Parámetros inicializados: %d\n", TOTAL_PARAMETROS);
}

/*
 * Consulta las muestras registradas en orden alfabético
 * ascendente según su código.
 *
 * Se utiliza un arreglo auxiliar de punteros y el algoritmo
 * de ordenamiento de burbuja. De esta manera, no se modifican
 * los arreglos originales ni la relación entre cada muestra
 * y sus resultados de análisis.
 */
static void consultar_muestras(
    const Muestra muestras[],
    int cantidad
)
{
    const Muestra *ordenadas[MAX_MUESTRAS];
    const Muestra *auxiliar;

    int i;
    int j;

    printf("\n============================================\n");
    printf("             MUESTRAS REGISTRADAS\n");
    printf("============================================\n");

    if (muestras == NULL || cantidad <= 0) {
        printf("\nNo hay muestras registradas.\n");
        return;
    }

    if (cantidad > MAX_MUESTRAS) {
        printf("\nError: la cantidad de muestras no es válida.\n");
        return;
    }

    /* Inicializa el arreglo auxiliar de punteros. */
    for (i = 0; i < cantidad; i++) {
        ordenadas[i] = &muestras[i];
    }

    /* Ordena los punteros por código mediante burbuja. */
    for (i = 0; i < cantidad - 1; i++) {
        for (j = 0; j < cantidad - i - 1; j++) {

            if (strcmp(
                    ordenadas[j]->codigo,
                    ordenadas[j + 1]->codigo
                ) > 0) {

                auxiliar = ordenadas[j];
                ordenadas[j] = ordenadas[j + 1];
                ordenadas[j + 1] = auxiliar;
            }
        }
    }

    /* Presenta las muestras en el orden obtenido. */
    for (i = 0; i < cantidad; i++) {
        printf("\n--------------------------------------------\n");
        printf("Muestra #%d\n", i + 1);
        printf("--------------------------------------------\n");
        printf("Código: %s\n", ordenadas[i]->codigo);
        printf("Nombre: %s\n", ordenadas[i]->nombre);
        printf("Fecha: %s\n", ordenadas[i]->fecha);
        printf("Lugar: %s\n", ordenadas[i]->lugar);
        printf("Fuente: %s\n", fuente_texto(ordenadas[i]->fuente));
        printf("Uso previsto: %s\n", uso_texto(ordenadas[i]->uso));
    }

    printf("\n--------------------------------------------\n");
    printf("Total de muestras: %d\n", cantidad);
    printf("Orden: alfabético por código.\n");
}

static void eliminar_muestra(
    Muestra muestras[],
    AnalisisMuestra analisis[],
    int *cantidad
)
{
    char codigo[MAX_CODIGO];
    Muestra respaldo_muestras[MAX_MUESTRAS];
    AnalisisMuestra respaldo_analisis[MAX_MUESTRAS];

    EstadoMuestras estado;
    EstadoAlmacenamiento estado_guardado;

    int indice = -1;
    int i;

    if (muestras == NULL || analisis == NULL || cantidad == NULL) {
        printf("\nError: no se pudo acceder a los datos del sistema.\n");
        return;
    }

    if (*cantidad <= 0) {
        printf("\nNo hay muestras disponibles para eliminar.\n");
        return;
    }

    printf("\n============================================\n");
    printf("              ELIMINAR MUESTRA\n");
    printf("============================================\n");

    if (!leer_texto(
            "Introduzca el código de la muestra: ",
            codigo,
            sizeof(codigo)
        )) {
        return;
    }

    for (i = 0; i < *cantidad; i++) {
        if (strcmp(muestras[i].codigo, codigo) == 0) {
            indice = i;
            break;
        }
    }

    if (indice < 0) {
        printf("\nNo se encontró una muestra con ese código.\n");
        return;
    }

    memcpy(
        respaldo_muestras,
        muestras,
        (size_t)*cantidad * sizeof(Muestra)
    );

    memcpy(
        respaldo_analisis,
        analisis,
        (size_t)*cantidad * sizeof(AnalisisMuestra)
    );

    estado = muestras_eliminar(
        muestras,
        cantidad,
        codigo
    );

    if (estado != MUESTRAS_OK) {
        printf("\nNo se pudo eliminar la muestra.\n");
        return;
    }

    for (i = indice; i < *cantidad; i++) {
        analisis[i] = analisis[i + 1];
    }

    memset(
        &analisis[*cantidad],
        0,
        sizeof(AnalisisMuestra)
    );

    estado_guardado = almacenamiento_guardar(
        muestras,
        analisis,
        *cantidad
    );

    if (estado_guardado != ALMACENAMIENTO_OK) {
        memcpy(
            muestras,
            respaldo_muestras,
            (size_t)(*cantidad + 1) * sizeof(Muestra)
        );

        memcpy(
            analisis,
            respaldo_analisis,
            (size_t)(*cantidad + 1) * sizeof(AnalisisMuestra)
        );

        (*cantidad)++;

        printf(
            "\nError al guardar los datos: %s\n",
            almacenamiento_estado_texto(estado_guardado)
        );

        printf("La eliminación fue revertida en memoria.\n");
        return;
    }

    printf("\nMuestra eliminada correctamente.\n");
}

static void menu_muestras(
    Muestra muestras[],
    AnalisisMuestra analisis[],
    int *cantidad
)
{
    const char *opciones[] = {
        "Registrar muestra",
        "Consultar muestras",
        "Eliminar muestra",
        "Volver al menú principal"
    };

    int opcion;

    do {
        opcion = mostrar_submenu(
            "ADMINISTRACIÓN DE MUESTRAS",
            opciones,
            4
        );

        switch (opcion) {
            case 1:
                registrar_muestra(
                    muestras,
                    analisis,
                    cantidad
                );
                break;

            case 2:
                consultar_muestras(
                    muestras,
                    *cantidad
                );
                break;

            case 3:
                eliminar_muestra(
                    muestras,
                    analisis,
                    cantidad
                );
                break;

            case 4:
                printf("\nRegresando al menú principal...\n");
                break;

            default:
                printf("\nEntrada inválida. Intente nuevamente.\n");
                break;
        }

    } while (opcion != 4);
}

/* ============================================================
 *  4. REGISTRO Y CONSULTA DE ANÁLISIS
 * ============================================================ */

static int leer_real(const char *mensaje, double *valor)
{
    char entrada[100];
    char *fin;
    double numero;

    if (mensaje == NULL || valor == NULL) {
        return 0;
    }

    printf("%s", mensaje);

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return -1;
    }

    if (strchr(entrada, '\n') == NULL) {
        int caracter;

        while ((caracter = getchar()) != '\n' && caracter != EOF) {
            /* Descarta los caracteres sobrantes. */
        }

        return 0;
    }

    errno = 0;
    numero = strtod(entrada, &fin);

    if (fin == entrada || errno == ERANGE || !isfinite(numero)) {
        return 0;
    }

    while (isspace((unsigned char)*fin)) {
        fin++;
    }

    if (*fin != '\n' && *fin != '\0') {
        return 0;
    }

    *valor = numero;

    return 1;
}

static int seleccionar_muestra(
    const Muestra muestras[],
    int cantidad,
    int *indice
)
{
    char codigo[MAX_CODIGO];
    int i;

    if (muestras == NULL || indice == NULL || cantidad <= 0) {
        printf("\nNo hay muestras disponibles.\n");
        return 0;
    }

    printf("\nMuestras disponibles:\n");

    for (i = 0; i < cantidad; i++) {
        printf(
            "%d. %s - %s\n",
            i + 1,
            muestras[i].codigo,
            muestras[i].nombre
        );
    }

    if (!leer_texto(
            "\nCódigo de la muestra: ",
            codigo,
            sizeof(codigo)
        )) {
        return 0;
    }

    for (i = 0; i < cantidad; i++) {
        if (strcmp(muestras[i].codigo, codigo) == 0) {
            *indice = i;
            return 1;
        }
    }

    printf("\nNo se encontró una muestra con ese código.\n");

    return 0;
}

static int seleccionar_parametro(Parametro *parametro)
{
    int opcion;
    int i;

    if (parametro == NULL) {
        return 0;
    }

    printf("\nParámetros disponibles:\n");

    for (i = 0; i < TOTAL_PARAMETROS; i++) {
        printf(
            "%2d. %s\n",
            i + 1,
            informes_parametro_texto((Parametro)i)
        );
    }

    printf("\nSeleccione el parámetro: ");

    if (leer_opcion(&opcion, 1, TOTAL_PARAMETROS) != 1) {
        printf("\nSelección inválida.\n");
        return 0;
    }

    *parametro = (Parametro)(opcion - 1);

    return 1;
}

static const char *resultado_estado_texto(EstadoResultado estado)
{
    switch (estado) {
        case RESULTADO_NO_ANALIZADO:
            return "No analizado";

        case RESULTADO_ANALIZADO:
            return "Analizado";

        case RESULTADO_NO_APLICA:
            return "No aplica";

        default:
            return "Estado desconocido";
    }
}

static int guardar_cambios_analisis(
    const Muestra muestras[],
    AnalisisMuestra analisis[],
    int cantidad,
    int indice,
    const AnalisisMuestra *respaldo
)
{
    EstadoAlmacenamiento estado;

    estado = almacenamiento_guardar(
        muestras,
        analisis,
        cantidad
    );

    if (estado != ALMACENAMIENTO_OK) {
        analisis[indice] = *respaldo;

        printf(
            "\nError al guardar los datos: %s\n",
            almacenamiento_estado_texto(estado)
        );

        printf("Los cambios fueron revertidos en memoria.\n");

        return 0;
    }

    return 1;
}

static void capturar_resultado(
    const Muestra muestras[],
    AnalisisMuestra analisis[],
    int cantidad,
    int modificar
)
{
    AnalisisMuestra respaldo;
    const ResultadoAnalisis *actual;

    Parametro parametro;
    EstadoAnalisis estado;

    int indice;
    int lectura;
    double valor;
    char unidad[MAX_UNIDAD];

    if (!seleccionar_muestra(muestras, cantidad, &indice)) {
        return;
    }

    if (!seleccionar_parametro(&parametro)) {
        return;
    }

    actual = analisis_consultar(
        &analisis[indice],
        parametro
    );

    if (actual == NULL) {
        printf("\nNo se pudo consultar el parámetro seleccionado.\n");
        return;
    }

    if (modificar && actual->estado != RESULTADO_ANALIZADO) {
        printf("\nEl parámetro no tiene un resultado registrado para modificar.\n");
        return;
    }

    if (!modificar && actual->estado == RESULTADO_ANALIZADO) {
        printf("\nEste parámetro ya tiene un resultado registrado.\n");
        printf("Utilice la opción de modificación para actualizarlo.\n");
        return;
    }

    printf(
        "\nParámetro: %s\n",
        informes_parametro_texto(parametro)
    );

    lectura = leer_real("Valor del resultado: ", &valor);

    if (lectura != 1) {
        printf("\nEl valor introducido no es válido.\n");
        return;
    }

    if (!leer_texto(
            "Unidad de medida: ",
            unidad,
            sizeof(unidad)
        )) {
        return;
    }

    respaldo = analisis[indice];

    estado = analisis_registrar_resultado(
        &analisis[indice],
        parametro,
        valor,
        unidad
    );

    if (estado != ANALISIS_OK) {
        printf("\nNo se pudo registrar el resultado. Código: %d\n", estado);
        return;
    }

    if (!guardar_cambios_analisis(
            muestras,
            analisis,
            cantidad,
            indice,
            &respaldo
        )) {
        return;
    }

    printf(
        "\nResultado %s correctamente.\n",
        modificar ? "modificado" : "registrado"
    );

    printf("Parámetro: %s\n", informes_parametro_texto(parametro));
    printf("Valor: %.6g %s\n", valor, unidad);
}

static void consultar_resultados(
    const Muestra muestras[],
    const AnalisisMuestra analisis[],
    int cantidad
)
{
    const ResultadoAnalisis *resultado;
    int indice;
    int i;

    if (!seleccionar_muestra(muestras, cantidad, &indice)) {
        return;
    }

    printf("\n============================================\n");
    printf("           RESULTADOS DE ANÁLISIS\n");
    printf("============================================\n");
    printf("Muestra: %s\n", muestras[indice].codigo);
    printf("Nombre: %s\n", muestras[indice].nombre);

    for (i = 0; i < TOTAL_PARAMETROS; i++) {
        resultado = analisis_consultar(
            &analisis[indice],
            (Parametro)i
        );

        if (resultado == NULL) {
            printf("\nError al consultar un parámetro.\n");
            return;
        }

        printf("\n--------------------------------------------\n");
        printf("%s\n", informes_parametro_texto((Parametro)i));
        printf("Estado: %s\n", resultado_estado_texto(resultado->estado));

        if (resultado->estado == RESULTADO_ANALIZADO) {
            printf("Valor: %.6g %s\n", resultado->valor, resultado->unidad);
        }
    }

    printf("\n============================================\n");
}

static void marcar_parametro_no_aplica(
    const Muestra muestras[],
    AnalisisMuestra analisis[],
    int cantidad
)
{
    AnalisisMuestra respaldo;
    const ResultadoAnalisis *actual;

    Parametro parametro;
    EstadoAnalisis estado;
    int indice;

    if (!seleccionar_muestra(muestras, cantidad, &indice)) {
        return;
    }

    if (!seleccionar_parametro(&parametro)) {
        return;
    }

    actual = analisis_consultar(
        &analisis[indice],
        parametro
    );

    if (actual == NULL) {
        printf("\nNo se pudo consultar el parámetro seleccionado.\n");
        return;
    }

    if (actual->estado == RESULTADO_ANALIZADO) {
        printf("\nEl parámetro ya tiene un resultado registrado.\n");
        printf("No se modificará para evitar perder ese resultado.\n");
        return;
    }

    if (actual->estado == RESULTADO_NO_APLICA) {
        printf("\nEl parámetro ya está marcado como no aplicable.\n");
        return;
    }

    respaldo = analisis[indice];

    estado = analisis_marcar_no_aplica(
        &analisis[indice],
        parametro
    );

    if (estado != ANALISIS_OK) {
        printf("\nNo se pudo actualizar el estado del parámetro.\n");
        return;
    }

    if (!guardar_cambios_analisis(
            muestras,
            analisis,
            cantidad,
            indice,
            &respaldo
        )) {
        return;
    }

    printf("\nParámetro marcado como no aplicable correctamente.\n");
    printf("Parámetro: %s\n", informes_parametro_texto(parametro));
}

static void menu_analisis(
    const Muestra muestras[],
    AnalisisMuestra analisis[],
    int cantidad
)
{
    const char *opciones[] = {
        "Registrar resultados de análisis",
        "Consultar resultados",
        "Modificar resultados",
        "Marcar parámetros como no aplicables",
        "Volver al menú principal"
    };

    int opcion;

    do {
        opcion = mostrar_submenu(
            "REGISTRO DE ANÁLISIS",
            opciones,
            5
        );

        switch (opcion) {
            case 1:
                capturar_resultado(
                    muestras,
                    analisis,
                    cantidad,
                    0
                );
                break;

            case 2:
                consultar_resultados(
                    muestras,
                    analisis,
                    cantidad
                );
                break;

            case 3:
                capturar_resultado(
                    muestras,
                    analisis,
                    cantidad,
                    1
                );
                break;

            case 4:
                marcar_parametro_no_aplica(
                    muestras,
                    analisis,
                    cantidad
                );
                break;

            case 5:
                printf("\nRegresando al menú principal...\n");
                break;

            default:
                printf("\nEntrada inválida. Intente nuevamente.\n");
                break;
        }

    } while (opcion != 5);
}

/* ============================================================
 *  5. DIAGNÓSTICO DE MUESTRAS
 * ============================================================ */

/*
 * Prepara la evaluación de los parámetros de una muestra.
 *
 * En esta versión todavía no se han incorporado criterios
 * normativos documentados. Por eso se evalúan los resultados
 * sin asignar límites de referencia ficticios.
 */
static EstadoOperacionDiagnostico preparar_diagnostico(
    const AnalisisMuestra *analisis,
    EvaluacionParametro evaluaciones[],
    InformeDiagnostico *informe
)
{
    EstadoOperacionDiagnostico estado;
    const ResultadoAnalisis *resultado;
    int i;

    if (analisis == NULL || evaluaciones == NULL || informe == NULL) {
        return DIAGNOSTICO_ERROR_ARGUMENTO;
    }

    estado = diagnostico_evaluar_muestra(
        analisis,
        NULL,
        0,
        informe
    );

    if (estado != DIAGNOSTICO_OK) {
        return estado;
    }

    for (i = 0; i < TOTAL_PARAMETROS; i++) {
        resultado = analisis_consultar(
            analisis,
            (Parametro)i
        );

        if (resultado == NULL) {
            return DIAGNOSTICO_RESULTADO_INVALIDO;
        }

        estado = diagnostico_evaluar_parametro(
            resultado,
            NULL,
            0,
            &evaluaciones[i]
        );

        if (estado != DIAGNOSTICO_OK) {
            return estado;
        }
    }

    return DIAGNOSTICO_OK;
}

static void menu_diagnostico(
    const Muestra muestras[],
    const AnalisisMuestra analisis[],
    int cantidad
)
{
    EvaluacionParametro evaluaciones[TOTAL_PARAMETROS];
    InformeDiagnostico informe;

    EstadoOperacionDiagnostico estado;
    const ResultadoAnalisis *resultado;

    int indice;
    int i;

    printf("\n============================================\n");
    printf("           DIAGNÓSTICO DE MUESTRA\n");
    printf("============================================\n");

    if (!seleccionar_muestra(muestras, cantidad, &indice)) {
        return;
    }

    estado = preparar_diagnostico(
        &analisis[indice],
        evaluaciones,
        &informe
    );

    if (estado != DIAGNOSTICO_OK) {
        printf(
            "\nNo se pudo realizar el diagnóstico: %s\n",
            diagnostico_error_texto(estado)
        );
        return;
    }

    printf("\n============================================\n");
    printf("              RESULTADO GENERAL\n");
    printf("============================================\n");

    printf("Código: %s\n", muestras[indice].codigo);
    printf("Nombre: %s\n", muestras[indice].nombre);
    printf("Fuente: %s\n", fuente_texto(muestras[indice].fuente));
    printf("Uso previsto: %s\n", uso_texto(muestras[indice].uso));

    printf(
        "\nEstado del diagnóstico: %s\n",
        diagnostico_general_texto(informe.estado)
    );

    printf("\nResumen de parámetros:\n");
    printf("Dentro de referencia: %d\n", informe.dentro_referencia);
    printf("Fuera de referencia: %d\n", informe.fuera_referencia);
    printf("Sin referencia: %d\n", informe.sin_referencia);
    printf("No analizados: %d\n", informe.no_analizados);
    printf("No aplicables: %d\n", informe.no_aplicables);
    printf("Total evaluados: %d\n", informe.total_evaluados);

    printf("\n============================================\n");
    printf("           DETALLE DE PARÁMETROS\n");
    printf("============================================\n");

    for (i = 0; i < TOTAL_PARAMETROS; i++) {
        resultado = analisis_consultar(
            &analisis[indice],
            (Parametro)i
        );

        if (resultado == NULL) {
            printf("\nError al consultar los resultados.\n");
            return;
        }

        printf("\n--------------------------------------------\n");
        printf(
            "%s\n",
            informes_parametro_texto((Parametro)i)
        );

        if (resultado->estado == RESULTADO_ANALIZADO) {
            printf(
                "Valor registrado: %.6g %s\n",
                resultado->valor,
                resultado->unidad
            );
        }

        printf(
            "Evaluación: %s\n",
            diagnostico_parametro_texto(evaluaciones[i].estado)
        );
    }

    printf("\n============================================\n");
    printf("NOTA: Esta evaluación no constituye una\n");
    printf("certificación de potabilidad del agua.\n");
    printf("Los criterios normativos y sus fuentes deben\n");
    printf("documentarse antes de emitir conclusiones\n");
    printf("sobre el cumplimiento de límites específicos.\n");
    printf("============================================\n");
}

/* ============================================================
 *  6. GENERACIÓN DE INFORMES
 * ============================================================ */

static void menu_informes(
    const Muestra muestras[],
    const AnalisisMuestra analisis[],
    int cantidad
)
{
    const char *opciones[] = {
        "Mostrar informe en pantalla",
        "Guardar informe en archivo",
        "Volver al menú principal"
    };

    EvaluacionParametro evaluaciones[TOTAL_PARAMETROS];
    InformeDiagnostico diagnostico;

    EstadoOperacionDiagnostico estado_diagnostico;
    EstadoInformes estado_informe;

    char ruta[256];
    int indice;
    int opcion;

    do {
        opcion = mostrar_submenu(
            "GENERACIÓN DE INFORMES",
            opciones,
            3
        );

        switch (opcion) {
            case 1:
            case 2:

                if (!seleccionar_muestra(
                        muestras,
                        cantidad,
                        &indice
                    )) {
                    break;
                }

                estado_diagnostico = preparar_diagnostico(
                    &analisis[indice],
                    evaluaciones,
                    &diagnostico
                );

                if (estado_diagnostico != DIAGNOSTICO_OK) {
                    printf(
                        "\nNo se pudo preparar el informe: %s\n",
                        diagnostico_error_texto(estado_diagnostico)
                    );
                    break;
                }

                if (opcion == 1) {
                    estado_informe = informes_mostrar(
                        &muestras[indice],
                        &analisis[indice],
                        evaluaciones,
                        &diagnostico
                    );
                } else {
                    if (!leer_texto(
                            "\nRuta del archivo de informe: ",
                            ruta,
                            sizeof(ruta)
                        )) {
                        break;
                    }

                    estado_informe = informes_guardar(
                        ruta,
                        &muestras[indice],
                        &analisis[indice],
                        evaluaciones,
                        &diagnostico
                    );
                }

                if (estado_informe != INFORMES_OK) {
                    printf(
                        "\nNo se pudo generar el informe: %s\n",
                        informes_error_texto(estado_informe)
                    );
                } else if (opcion == 2) {
                    printf("\nInforme guardado correctamente.\n");
                    printf("Archivo: %s\n", ruta);
                }

                break;

            case 3:
                printf("\nRegresando al menú principal...\n");
                break;

            default:
                printf("\nEntrada inválida. Intente nuevamente.\n");
                break;
        }

    } while (opcion != 3);
}

/* ============================================================
 *  7. FUNCIÓN PRINCIPAL
 * ============================================================ */

int main(void)
{
    Muestra muestras[MAX_MUESTRAS] = {0};
    AnalisisMuestra analisis[MAX_MUESTRAS] = {0};

    int cantidad_muestras = 0;
    int opcion;
    EstadoAlmacenamiento estado_carga;

    printf("\nInicializando el sistema...\n");

    estado_carga = almacenamiento_cargar(
        muestras,
        analisis,
        &cantidad_muestras
    );

    if (estado_carga != ALMACENAMIENTO_OK) {
        fprintf(
            stderr,
            "\nError al cargar los datos: %s\n",
            almacenamiento_estado_texto(estado_carga)
        );

        fprintf(
            stderr,
            "El sistema no puede continuar sin recuperar los datos correctamente.\n"
        );

        return EXIT_FAILURE;
    }

    printf(
        "\nDatos recuperados correctamente. Muestras registradas: %d\n",
        cantidad_muestras
    );

    do {
        opcion = mostrar_menu();

        switch (opcion) {
            case 1:
                menu_muestras(
                    muestras,
                    analisis,
                    &cantidad_muestras
                );
                break;

            case 2:
                menu_analisis(
                    muestras,
                    analisis,
                    cantidad_muestras
                );
                break;

            case 3:
                menu_diagnostico(
                    muestras,
                    analisis,
                    cantidad_muestras
                );
                break;

            case 4:
                menu_informes(
                    muestras,
                    analisis,
                    cantidad_muestras
                );
                break;

            case 5:
                printf("\nCerrando el sistema. Hasta pronto.\n");
                break;

            default:
                printf("\nEntrada inválida. Seleccione una opción del menú.\n");
                break;
        }

    } while (opcion != 5);

    return EXIT_SUCCESS;
}