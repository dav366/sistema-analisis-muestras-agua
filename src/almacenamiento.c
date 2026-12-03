
#include "almacenamiento.h"

#include <ctype.h>
#include <math.h>
#include <stddef.h>

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Módulo de almacenamiento persistente.
 *
 *  PARTE 1: VALIDACIÓN DE DATOS
 * ============================================================ */

/* ============================================================
 *  1. VALIDACIÓN DE CADENAS
 * ============================================================ */

/* Comprueba que una cadena termine dentro de su capacidad
 * y que contenga al menos un carácter distinto de espacio. */
static int texto_valido(const char *texto, size_t capacidad)
{
    if (texto == NULL || capacidad == 0) {
        return 0;
    }

    size_t longitud = 0;

    while (longitud < capacidad && texto[longitud] != '\0') {
        longitud++;
    }

    if (longitud == capacidad) {
        return 0;
    }

    for (size_t i = 0; i < longitud; i++) {
        if (!isspace((unsigned char)texto[i])) {
            return 1;
        }
    }

    return 0;
}

/* Comprueba que una cadena no contenga saltos de línea,
 * para evitar registros CSV mal formados. */
static int campo_csv_valido(const char *texto, size_t capacidad)
{
    if (!texto_valido(texto, capacidad)) {
        return 0;
    }

    for (size_t i = 0; texto[i] != '\0'; i++) {
        if (texto[i] == '\n' || texto[i] == '\r') {
            return 0;
        }
    }

    return 1;
}

/* ============================================================
 *  2. VALIDACIÓN DE ENUMERACIONES
 * ============================================================ */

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
    return parametro >= PARAM_TEMPERATURA &&
           parametro < TOTAL_PARAMETROS;
}

static int estado_valido(EstadoResultado estado)
{
    return estado >= RESULTADO_NO_ANALIZADO &&
           estado <= RESULTADO_NO_APLICA;
}

/* ============================================================
 *  3. VALIDACIÓN DE UNIDADES
 * ============================================================ */

static int unidad_valida(const char *unidad)
{
    return campo_csv_valido(unidad, MAX_UNIDAD);
}

/* ============================================================
 *  4. VALIDACIÓN DE MUESTRAS
 * ============================================================ */

static int muestra_valida(const Muestra *muestra)
{
    if (muestra == NULL) {
        return 0;
    }

    return campo_csv_valido(muestra->codigo, MAX_CODIGO) &&
           campo_csv_valido(muestra->nombre, MAX_NOMBRE) &&
           campo_csv_valido(muestra->fecha, MAX_FECHA) &&
           campo_csv_valido(muestra->lugar, MAX_LUGAR) &&
           fuente_valida(muestra->fuente) &&
           uso_valido(muestra->uso);
}

/* ============================================================
 *  5. VALIDACIÓN DE RESULTADOS
 * ============================================================ */

static int resultado_valido(const ResultadoAnalisis *resultado)
{
    if (resultado == NULL ||
        !parametro_valido(resultado->parametro) ||
        !estado_valido(resultado->estado)) {
        return 0;
    }

    switch (resultado->estado) {

        case RESULTADO_NO_ANALIZADO:
        case RESULTADO_NO_APLICA:
            return resultado->valor == 0.0 &&
                   resultado->unidad[0] == '\0';

        case RESULTADO_ANALIZADO:
            return isfinite(resultado->valor) &&
                   unidad_valida(resultado->unidad);

        default:
            return 0;
    }
}

/* ============================================================
 *  6. VALIDACIÓN DEL CONJUNTO DE DATOS
 * ============================================================ */

static int datos_validos(
    const Muestra muestras[],
    const AnalisisMuestra analisis[],
    int cantidad
)
{
    if (cantidad < 0 || cantidad > MAX_MUESTRAS) {
        return 0;
    }

    if (cantidad > 0 &&
        (muestras == NULL || analisis == NULL)) {
        return 0;
    }

    Muestra registradas[MAX_MUESTRAS];
    int cantidad_registradas = 0;

    for (int i = 0; i < cantidad; i++) {

        if (!muestra_valida(&muestras[i])) {
            return 0;
        }

        /* Reutiliza la validación del módulo de muestras.
         * También detecta códigos duplicados. */
        if (muestras_registrar(
                registradas,
                &cantidad_registradas,
                &muestras[i]
            ) != MUESTRAS_OK) {
            return 0;
        }

        for (int j = 0; j < TOTAL_PARAMETROS; j++) {

            const ResultadoAnalisis *resultado =
                &analisis[i].resultados[j];

            /* Cada resultado debe corresponder a su posición. */
            if (resultado->parametro != (Parametro)j ||
                !resultado_valido(resultado)) {
                return 0;
            }
        }
    }

    return 1;
}
