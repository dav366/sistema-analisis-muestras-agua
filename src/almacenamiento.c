
#include "almacenamiento.h"
#include "analisis.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* ============================================================
 * RUTAS Y CONFIGURACIÓN INTERNA
 * ============================================================ */

#define ARCHIVO_MUESTRAS_TMP    ARCHIVO_MUESTRAS ".tmp"
#define ARCHIVO_RESULTADOS_TMP  ARCHIVO_RESULTADOS ".tmp"
#define ARCHIVO_MUESTRAS_BAK    ARCHIVO_MUESTRAS ".bak"
#define ARCHIVO_RESULTADOS_BAK  ARCHIVO_RESULTADOS ".bak"

#define TAM_LINEA_CSV 4096
#define MAX_CAMPOS_CSV 8

/* ============================================================
 * VALIDACIÓN DE CADENAS Y CAMPOS
 * ============================================================ */

/*
 * Comprueba que una cadena esté terminada dentro de su capacidad.
 * Si permitir_vacio es cero, también exige que no esté vacía.
 */
static int texto_valido(
    const char *texto,
    size_t capacidad,
    int permitir_vacio
)
{
    size_t i;

    if (texto == NULL || capacidad == 0) {
        return 0;
    }

    for (i = 0; i < capacidad; i++) {
        unsigned char caracter = (unsigned char)texto[i];

        if (caracter == '\0') {
            return permitir_vacio || i > 0;
        }

        if (caracter < 32 || caracter == 127) {
            return 0;
        }
    }

    return 0;
}

/*
 * Los campos pueden contener comas y comillas porque se
 * escriben escapados mediante el formato CSV.
 * No se permiten saltos de línea ni caracteres de control.
 */
static int campo_csv_valido(
    const char *texto,
    size_t capacidad,
    int permitir_vacio
)
{
    return texto_valido(texto, capacidad, permitir_vacio);
}

static int fuente_valida(TipoFuenteAgua fuente)
{
    return fuente >= FUENTE_RIO && fuente <= FUENTE_OTRA;
}

static int uso_valido(UsoPrevisto uso)
{
    return uso >= USO_CONSUMO_HUMANO && uso <= USO_OTRO;
}

static int parametro_valido(Parametro parametro)
{
    return parametro >= 0 && parametro < TOTAL_PARAMETROS;
}

static int estado_resultado_valido(EstadoResultado estado)
{
    return estado >= RESULTADO_NO_ANALIZADO &&
           estado <= RESULTADO_NO_APLICA;
}

/* ============================================================
 * VALIDACIÓN DE MUESTRAS Y RESULTADOS
 * ============================================================ */

static int muestra_valida(const Muestra *muestra)
{
    if (muestra == NULL) {
        return 0;
    }

    if (!campo_csv_valido(
            muestra->codigo, sizeof(muestra->codigo), 0) ||
        !campo_csv_valido(
            muestra->nombre, sizeof(muestra->nombre), 0) ||
        !campo_csv_valido(
            muestra->fecha, sizeof(muestra->fecha), 0) ||
        !campo_csv_valido(
            muestra->lugar, sizeof(muestra->lugar), 0)) {
        return 0;
    }

    if (!fuente_valida(muestra->fuente) ||
        !uso_valido(muestra->uso)) {
        return 0;
    }

    return 1;
}

static int resultado_valido(
    const ResultadoAnalisis *resultado,
    int indice
)
{
    if (resultado == NULL ||
        indice < 0 ||
        indice >= TOTAL_PARAMETROS) {
        return 0;
    }

    if (!parametro_valido(resultado->parametro) ||
        resultado->parametro != (Parametro)indice ||
        !estado_resultado_valido(resultado->estado) ||
        !isfinite(resultado->valor)) {
        return 0;
    }

    if (!campo_csv_valido(
            resultado->unidad,
            sizeof(resultado->unidad),
            1)) {
        return 0;
    }

    if (resultado->estado == RESULTADO_ANALIZADO) {
        return resultado->unidad[0] != '\0';
    }

    /*
     * Los estados NO_ANALIZADO y NO_APLICA no representan
     * mediciones. Por eso deben conservar valor cero y unidad vacía.
     */
    return resultado->valor == 0.0 &&
           resultado->unidad[0] == '\0';
}

static int datos_validos(
    const Muestra muestras[],
    const AnalisisMuestra analisis[],
    int cantidad
)
{
    int i;
    int j;

    if (cantidad < 0 || cantidad > MAX_MUESTRAS) {
        return 0;
    }

    if (cantidad == 0) {
        return 1;
    }

    if (muestras == NULL || analisis == NULL) {
        return 0;
    }

    for (i = 0; i < cantidad; i++) {
        if (!muestra_valida(&muestras[i])) {
            return 0;
        }

        for (j = 0; j < i; j++) {
            if (strcmp(
                    muestras[i].codigo,
                    muestras[j].codigo) == 0) {
                return 0;
            }
        }

        for (j = 0; j < TOTAL_PARAMETROS; j++) {
            if (!resultado_valido(
                    &analisis[i].resultados[j], j)) {
                return 0;
            }
        }
    }

    return 1;
}

/* ============================================================
 * ESCRITURA CSV
 * ============================================================ */

/*
 * Escribe un campo CSV entre comillas.
 * Las comillas internas se duplican según el estándar CSV.
 *
 * Ejemplo:
 *   Agua "potable"
 * se almacena como:
 *   "Agua ""potable"""
 */
static int escribir_campo(FILE *archivo, const char *texto)
{
    const char *actual;

    if (archivo == NULL || texto == NULL) {
        return 0;
    }

    if (fputc('"', archivo) == EOF) {
        return 0;
    }

    for (actual = texto; *actual != '\0'; actual++) {
        if (*actual == '"' && fputc('"', archivo) == EOF) {
            return 0;
        }

        if (fputc((unsigned char)*actual, archivo) == EOF) {
            return 0;
        }
    }

    return fputc('"', archivo) != EOF;
}

static int escribir_muestras(
    FILE *archivo,
    const Muestra muestras[],
    int cantidad
)
{
    int i;

    if (archivo == NULL) {
        return 0;
    }

    if (fprintf(
            archivo,
            "codigo,nombre,fecha,lugar,fuente,uso\n") < 0) {
        return 0;
    }

    for (i = 0; i < cantidad; i++) {
        const Muestra *muestra = &muestras[i];

        if (!escribir_campo(archivo, muestra->codigo) ||
            fputc(',', archivo) == EOF ||
            !escribir_campo(archivo, muestra->nombre) ||
            fputc(',', archivo) == EOF ||
            !escribir_campo(archivo, muestra->fecha) ||
            fputc(',', archivo) == EOF ||
            !escribir_campo(archivo, muestra->lugar)) {
            return 0;
        }

        if (fprintf(
                archivo,
                ",%d,%d\n",
                (int)muestra->fuente,
                (int)muestra->uso) < 0) {
            return 0;
        }
    }

    return !ferror(archivo);
}

static int escribir_resultados(
    FILE *archivo,
    const Muestra muestras[],
    const AnalisisMuestra analisis[],
    int cantidad
)
{
    int i;
    int j;

    if (archivo == NULL) {
        return 0;
    }

    if (fprintf(
            archivo,
            "codigo,parametro,valor,estado,unidad\n") < 0) {
        return 0;
    }

    for (i = 0; i < cantidad; i++) {
        for (j = 0; j < TOTAL_PARAMETROS; j++) {
            const ResultadoAnalisis *resultado =
                &analisis[i].resultados[j];

            if (!escribir_campo(
                    archivo, muestras[i].codigo)) {
                return 0;
            }

            if (fprintf(
                    archivo,
                    ",%d,%.17g,%d,",
                    (int)resultado->parametro,
                    resultado->valor,
                    (int)resultado->estado) < 0) {
                return 0;
            }

            if (!escribir_campo(
                    archivo, resultado->unidad) ||
                fputc('\n', archivo) == EOF) {
                return 0;
            }
        }
    }

    return !ferror(archivo);
}

/* ============================================================
 * MANEJO DE ARCHIVOS
 * ============================================================ */

static int archivo_existe(const char *ruta)
{
    struct stat informacion;

    return ruta != NULL && stat(ruta, &informacion) == 0;
}

static int crear_directorio_datos(void)
{
    if (mkdir("data", 0775) == 0) {
        return 1;
    }

    if (errno == EEXIST) {
        struct stat informacion;

        return stat("data", &informacion) == 0 &&
               S_ISDIR(informacion.st_mode);
    }

    return 0;
}

static int cerrar_archivo(FILE *archivo)
{
    int resultado;

    if (archivo == NULL) {
        return 0;
    }

    resultado = fclose(archivo);

    return resultado == 0;
}

static int escribir_archivo_muestras(
    const char *ruta,
    const Muestra muestras[],
    int cantidad
)
{
    FILE *archivo = fopen(ruta, "w");
    int correcto;

    if (archivo == NULL) {
        return 0;
    }

    correcto = escribir_muestras(archivo, muestras, cantidad);

    if (!cerrar_archivo(archivo)) {
        correcto = 0;
    }

    return correcto;
}

static int escribir_archivo_resultados(
    const char *ruta,
    const Muestra muestras[],
    const AnalisisMuestra analisis[],
    int cantidad
)
{
    FILE *archivo = fopen(ruta, "w");
    int correcto;

    if (archivo == NULL) {
        return 0;
    }

    correcto = escribir_resultados(
        archivo, muestras, analisis, cantidad);

    if (!cerrar_archivo(archivo)) {
        correcto = 0;
    }

    return correcto;
}

/* ============================================================
 * INSTALACIÓN COORDINADA DE LOS DOS CSV
 * ============================================================ */

/*
 * Los dos archivos se preparan primero como temporales.
 * Después se conservan los originales como respaldos y se
 * instalan los nuevos archivos.
 *
 * Si falla la instalación de cualquiera de los dos, se intenta
 * restaurar el estado anterior.
 */
static int instalar_temporales(void)
{
    int habia_muestras;
    int habia_resultados;
    int respaldo_muestras = 0;
    int respaldo_resultados = 0;
    int instalado_muestras = 0;
    int instalado_resultados = 0;

    if (archivo_existe(ARCHIVO_MUESTRAS_BAK) ||
        archivo_existe(ARCHIVO_RESULTADOS_BAK)) {
        return 0;
    }

    habia_muestras = archivo_existe(ARCHIVO_MUESTRAS);
    habia_resultados = archivo_existe(ARCHIVO_RESULTADOS);

    if (habia_muestras) {
        if (rename(
                ARCHIVO_MUESTRAS,
                ARCHIVO_MUESTRAS_BAK) != 0) {
            return 0;
        }

        respaldo_muestras = 1;
    }

    if (habia_resultados) {
        if (rename(
                ARCHIVO_RESULTADOS,
                ARCHIVO_RESULTADOS_BAK) != 0) {
            goto restaurar;
        }

        respaldo_resultados = 1;
    }

    if (rename(
            ARCHIVO_MUESTRAS_TMP,
            ARCHIVO_MUESTRAS) != 0) {
        goto restaurar;
    }

    instalado_muestras = 1;

    if (rename(
            ARCHIVO_RESULTADOS_TMP,
            ARCHIVO_RESULTADOS) != 0) {
        goto restaurar;
    }

    instalado_resultados = 1;

    /*
     * La instalación ya terminó. Si no se puede eliminar un
     * respaldo, se conserva para no perder la copia anterior.
     */
    if (respaldo_muestras) {
        (void)remove(ARCHIVO_MUESTRAS_BAK);
    }

    if (respaldo_resultados) {
        (void)remove(ARCHIVO_RESULTADOS_BAK);
    }

    return 1;

restaurar:

    if (instalado_resultados) {
        (void)remove(ARCHIVO_RESULTADOS);
    }

    if (instalado_muestras) {
        (void)remove(ARCHIVO_MUESTRAS);
    }

    if (respaldo_resultados) {
        (void)rename(
            ARCHIVO_RESULTADOS_BAK,
            ARCHIVO_RESULTADOS);
    }

    if (respaldo_muestras) {
        (void)rename(
            ARCHIVO_MUESTRAS_BAK,
            ARCHIVO_MUESTRAS);
    }

    return 0;
}

/* ============================================================
 * ALMACENAMIENTO: GUARDAR
 * ============================================================ */

EstadoAlmacenamiento almacenamiento_guardar(
    const Muestra muestras[],
    const AnalisisMuestra analisis[],
    int cantidad
)
{
    if (cantidad < 0 || cantidad > MAX_MUESTRAS) {
        return ALMACENAMIENTO_ERROR_ARGUMENTO;
    }

    if (cantidad > 0 &&
        (muestras == NULL || analisis == NULL)) {
        return ALMACENAMIENTO_ERROR_ARGUMENTO;
    }

    if (!datos_validos(muestras, analisis, cantidad)) {
        return ALMACENAMIENTO_DATOS_INVALIDOS;
    }

    if (!crear_directorio_datos()) {
        return ALMACENAMIENTO_ERROR_APERTURA;
    }

    /*
     * No se sobrescribe un respaldo pendiente: podría ser la
     * única copia recuperable de una operación anterior.
     */
    if (archivo_existe(ARCHIVO_MUESTRAS_BAK) ||
        archivo_existe(ARCHIVO_RESULTADOS_BAK)) {
        return ALMACENAMIENTO_ERROR_ESCRITURA;
    }

    (void)remove(ARCHIVO_MUESTRAS_TMP);
    (void)remove(ARCHIVO_RESULTADOS_TMP);

    if (!escribir_archivo_muestras(
            ARCHIVO_MUESTRAS_TMP, muestras, cantidad)) {
        (void)remove(ARCHIVO_MUESTRAS_TMP);
        return ALMACENAMIENTO_ERROR_ESCRITURA;
    }

    if (!escribir_archivo_resultados(
            ARCHIVO_RESULTADOS_TMP,
            muestras,
            analisis,
            cantidad)) {
        (void)remove(ARCHIVO_MUESTRAS_TMP);
        (void)remove(ARCHIVO_RESULTADOS_TMP);
        return ALMACENAMIENTO_ERROR_ESCRITURA;
    }

    if (!instalar_temporales()) {
        (void)remove(ARCHIVO_MUESTRAS_TMP);
        (void)remove(ARCHIVO_RESULTADOS_TMP);
        return ALMACENAMIENTO_ERROR_ESCRITURA;
    }

    return ALMACENAMIENTO_OK;
}

/* ============================================================
 * LECTOR CSV
 * ============================================================ */

/*
 * Divide una línea CSV en campos y elimina las comillas
 * exteriores. Las comillas dobles internas se convierten
 * nuevamente en una sola comilla.
 *
 * La función modifica la línea recibida.
 */
static int analizar_linea_csv(
    char *linea,
    char *campos[],
    int capacidad_campos
)
{
    char *lectura;
    char *escritura;
    int cantidad = 0;

    if (linea == NULL ||
        campos == NULL ||
        capacidad_campos <= 0) {
        return -1;
    }

    lectura = linea;
    escritura = linea;

    while (*lectura != '\0') {
        int entre_comillas = 0;

        if (cantidad >= capacidad_campos) {
            return -1;
        }

        campos[cantidad++] = escritura;

        if (*lectura == '"') {
            entre_comillas = 1;
            lectura++;

            while (entre_comillas) {
                if (*lectura == '\0') {
                    return -1;
                }

                if (*lectura == '"') {
                    if (lectura[1] == '"') {
                        *escritura++ = '"';
                        lectura += 2;
                    } else {
                        lectura++;
                        entre_comillas = 0;
                    }
                } else {
                    *escritura++ = *lectura++;
                }
            }

            if (*lectura != ',' &&
                *lectura != '\n' &&
                *lectura != '\r' &&
                *lectura != '\0') {
                return -1;
            }
        } else {
            while (*lectura != ',' &&
                   *lectura != '\n' &&
                   *lectura != '\r' &&
                   *lectura != '\0') {
                if (*lectura == '"') {
                    return -1;
                }

                *escritura++ = *lectura++;
            }
        }

        *escritura++ = '\0';

        if (*lectura == ',') {
            lectura++;

            if (*lectura == '\0' ||
                *lectura == '\n' ||
                *lectura == '\r') {
                if (cantidad >= capacidad_campos) {
                    return -1;
                }

                campos[cantidad++] = escritura;
                *escritura++ = '\0';
                break;
            }
        } else {
            break;
        }
    }

    while (*lectura == '\n' || *lectura == '\r') {
        lectura++;
    }

    if (*lectura != '\0') {
        return -1;
    }

    return cantidad;
}

/*
 * Lee una línea completa dentro del límite establecido.
 * Devuelve:
 *   1: línea leída
 *   0: fin de archivo
 *  -1: error de lectura o línea demasiado larga
 */
static int leer_linea(FILE *archivo, char linea[TAM_LINEA_CSV])
{
    size_t longitud;

    if (archivo == NULL || linea == NULL) {
        return -1;
    }

    if (fgets(linea, TAM_LINEA_CSV, archivo) == NULL) {
        return feof(archivo) ? 0 : -1;
    }

    longitud = strlen(linea);

    if (longitud == TAM_LINEA_CSV - 1 &&
        linea[longitud - 1] != '\n' &&
        !feof(archivo)) {
        return -1;
    }

    return 1;
}

static int convertir_entero(const char *texto, int *valor)
{
    char *final;
    long numero;

    if (texto == NULL || valor == NULL || *texto == '\0') {
        return 0;
    }

    errno = 0;
    numero = strtol(texto, &final, 10);

    if (errno != 0 || *final != '\0' ||
        numero < -2147483647L - 1 ||
        numero > 2147483647L) {
        return 0;
    }

    *valor = (int)numero;
    return 1;
}

static int convertir_double(const char *texto, double *valor)
{
    char *final;
    double numero;

    if (texto == NULL || valor == NULL || *texto == '\0') {
        return 0;
    }

    errno = 0;
    numero = strtod(texto, &final);

    if (errno != 0 || *final != '\0' || !isfinite(numero)) {
        return 0;
    }

    *valor = numero;
    return 1;
}

/* ============================================================
 * LECTURA DEL ARCHIVO DE MUESTRAS
 * ============================================================ */

static int leer_muestras_csv(
    Muestra muestras[],
    int *cantidad
)
{
    FILE *archivo;
    char linea[TAM_LINEA_CSV];
    char *campos[MAX_CAMPOS_CSV];
    int estado;
    int total = 0;

    if (muestras == NULL || cantidad == NULL) {
        return -1;
    }

    archivo = fopen(ARCHIVO_MUESTRAS, "r");

    if (archivo == NULL) {
        return -1;
    }

    estado = leer_linea(archivo, linea);

    if (estado != 1 ||
        strcmp(
            linea,
            "codigo,nombre,fecha,lugar,fuente,uso\n") != 0) {
        /*
         * Se admite también un archivo con fin de línea CRLF.
         */
        if (estado != 1 ||
            strcmp(
                linea,
                "codigo,nombre,fecha,lugar,fuente,uso\r\n") != 0) {
            (void)cerrar_archivo(archivo);
            return -2;
        }
    }

    while ((estado = leer_linea(archivo, linea)) == 1) {
        int numero_campos;
        int fuente;
        int uso;
        Muestra nueva;

        numero_campos = analizar_linea_csv(
            linea, campos, MAX_CAMPOS_CSV);

        if (numero_campos != 6 ||
            total >= MAX_MUESTRAS) {
            (void)cerrar_archivo(archivo);
            return -2;
        }

        memset(&nueva, 0, sizeof(nueva));

        if (strlen(campos[0]) >= sizeof(nueva.codigo) ||
            strlen(campos[1]) >= sizeof(nueva.nombre) ||
            strlen(campos[2]) >= sizeof(nueva.fecha) ||
            strlen(campos[3]) >= sizeof(nueva.lugar) ||
            !convertir_entero(campos[4], &fuente) ||
            !convertir_entero(campos[5], &uso)) {
            (void)cerrar_archivo(archivo);
            return -2;
        }

        (void)strcpy(nueva.codigo, campos[0]);
        (void)strcpy(nueva.nombre, campos[1]);
        (void)strcpy(nueva.fecha, campos[2]);
        (void)strcpy(nueva.lugar, campos[3]);

        nueva.fuente = (TipoFuenteAgua)fuente;
        nueva.uso = (UsoPrevisto)uso;

        if (!muestra_valida(&nueva)) {
            (void)cerrar_archivo(archivo);
            return -2;
        }

        for (int i = 0; i < total; i++) {
            if (strcmp(
                    muestras[i].codigo,
                    nueva.codigo) == 0) {
                (void)cerrar_archivo(archivo);
                return -2;
            }
        }

        muestras[total++] = nueva;
    }

    if (estado < 0 || !cerrar_archivo(archivo)) {
        return -1;
    }

    *cantidad = total;
    return 1;
}

/* ============================================================
 * LECTURA DEL ARCHIVO DE RESULTADOS
 * ============================================================ */

static int leer_resultados_csv(
    const Muestra muestras[],
    AnalisisMuestra analisis[],
    int cantidad
)
{
    FILE *archivo;
    char linea[TAM_LINEA_CSV];
    char *campos[MAX_CAMPOS_CSV];
    unsigned char vistos[MAX_MUESTRAS][TOTAL_PARAMETROS] = {{0}};
    int estado;
    int filas = 0;
    int i;

    if (cantidad == 0) {
        /*
         * Incluso con cero muestras, el archivo de resultados
         * debe existir y contener su encabezado.
         */
    }

    archivo = fopen(ARCHIVO_RESULTADOS, "r");

    if (archivo == NULL) {
        return -1;
    }

    estado = leer_linea(archivo, linea);

    if (estado != 1 ||
        (strcmp(
            linea,
            "codigo,parametro,valor,estado,unidad\n") != 0 &&
         strcmp(
            linea,
            "codigo,parametro,valor,estado,unidad\r\n") != 0)) {
        (void)cerrar_archivo(archivo);
        return -2;
    }

    for (i = 0; i < cantidad; i++) {
        analisis_inicializar(&analisis[i]);
    }

    while ((estado = leer_linea(archivo, linea)) == 1) {
        int numero_campos;
        int parametro;
        int estado_resultado;
        int indice_muestra = -1;
        double valor;
        ResultadoAnalisis *resultado;

        numero_campos = analizar_linea_csv(
            linea, campos, MAX_CAMPOS_CSV);

        if (numero_campos != 5 ||
            !convertir_entero(campos[1], &parametro) ||
            !convertir_double(campos[2], &valor) ||
            !convertir_entero(
                campos[3], &estado_resultado) ||
            !parametro_valido((Parametro)parametro) ||
            !estado_resultado_valido(
                (EstadoResultado)estado_resultado)) {
            (void)cerrar_archivo(archivo);
            return -2;
        }

        if (strlen(campos[4]) >= MAX_UNIDAD) {
            (void)cerrar_archivo(archivo);
            return -2;
        }

        for (i = 0; i < cantidad; i++) {
            if (strcmp(
                    muestras[i].codigo,
                    campos[0]) == 0) {
                indice_muestra = i;
                break;
            }
        }

        if (indice_muestra < 0 ||
            vistos[indice_muestra][parametro]) {
            (void)cerrar_archivo(archivo);
            return -2;
        }

        resultado =
            &analisis[indice_muestra].resultados[parametro];

        resultado->parametro = (Parametro)parametro;
        resultado->valor = valor;
        resultado->estado =
            (EstadoResultado)estado_resultado;

        (void)strcpy(resultado->unidad, campos[4]);

        if (!resultado_valido(resultado, parametro)) {
            (void)cerrar_archivo(archivo);
            return -2;
        }

        vistos[indice_muestra][parametro] = 1;
        filas++;
    }

    if (estado < 0 || !cerrar_archivo(archivo)) {
        return -1;
    }

    if (filas != cantidad * TOTAL_PARAMETROS) {
        return -2;
    }

    for (i = 0; i < cantidad; i++) {
        int j;

        for (j = 0; j < TOTAL_PARAMETROS; j++) {
            if (!vistos[i][j]) {
                return -2;
            }
        }
    }

    return 1;
}

/* ============================================================
 * ALMACENAMIENTO: CARGAR
 * ============================================================ */

EstadoAlmacenamiento almacenamiento_cargar(
    Muestra muestras[],
    AnalisisMuestra analisis[],
    int *cantidad
)
{
    Muestra muestras_temp[MAX_MUESTRAS] = {0};
    AnalisisMuestra analisis_temp[MAX_MUESTRAS] = {0};
    int cantidad_temp = 0;
    int resultado;

    if (muestras == NULL ||
        analisis == NULL ||
        cantidad == NULL) {
        return ALMACENAMIENTO_ERROR_ARGUMENTO;
    }

    *cantidad = 0;

    if (!archivo_existe(ARCHIVO_MUESTRAS) ||
        !archivo_existe(ARCHIVO_RESULTADOS)) {
        return ALMACENAMIENTO_ERROR_APERTURA;
    }

    resultado = leer_muestras_csv(
        muestras_temp, &cantidad_temp);

    if (resultado == -1) {
        return ALMACENAMIENTO_ERROR_LECTURA;
    }

    if (resultado != 1) {
        return ALMACENAMIENTO_FORMATO_INVALIDO;
    }

    resultado = leer_resultados_csv(
        muestras_temp,
        analisis_temp,
        cantidad_temp);

    if (resultado == -1) {
        return ALMACENAMIENTO_ERROR_LECTURA;
    }

    if (resultado != 1) {
        return ALMACENAMIENTO_FORMATO_INVALIDO;
    }

    if (!datos_validos(
            muestras_temp,
            analisis_temp,
            cantidad_temp)) {
        return ALMACENAMIENTO_DATOS_INVALIDOS;
    }

    /*
     * Solo se copian los datos al destino después de haber
     * validado ambos archivos. Así se evita entregar una carga
     * parcial si alguno de los CSV está dañado.
     */
    if (cantidad_temp > 0) {
        memcpy(
            muestras,
            muestras_temp,
            (size_t)cantidad_temp * sizeof(Muestra));

        memcpy(
            analisis,
            analisis_temp,
            (size_t)cantidad_temp * sizeof(AnalisisMuestra));
    }

    *cantidad = cantidad_temp;

    return ALMACENAMIENTO_OK;
}

/* ============================================================
 * TEXTO DE LOS ESTADOS
 * ============================================================ */

const char *almacenamiento_estado_texto(
    EstadoAlmacenamiento estado
)
{
    switch (estado) {
        case ALMACENAMIENTO_OK:
            return "Operación de almacenamiento realizada correctamente.";

        case ALMACENAMIENTO_ERROR_ARGUMENTO:
            return "Se recibió un argumento inválido.";

        case ALMACENAMIENTO_ERROR_APERTURA:
            return "No se pudo abrir o preparar el almacenamiento.";

        case ALMACENAMIENTO_ERROR_LECTURA:
            return "Ocurrió un error al leer los archivos CSV.";

        case ALMACENAMIENTO_ERROR_ESCRITURA:
            return "Ocurrió un error al escribir o instalar los archivos CSV.";

        case ALMACENAMIENTO_FORMATO_INVALIDO:
            return "Los archivos CSV tienen un formato inválido o están incompletos.";

        case ALMACENAMIENTO_DATOS_INVALIDOS:
            return "Los datos recuperados o recibidos no son válidos.";

        default:
            return "Estado de almacenamiento desconocido.";
    }
}
