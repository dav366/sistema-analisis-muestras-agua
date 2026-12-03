
#include <ctype.h>
#include <string.h>

#include "muestras.h"

/* ============================================================
 *  SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA
 *  Implementación del módulo de administración de muestras.
 * ============================================================ */

/* ============================================================
 *  1. FUNCIONES AUXILIARES
 * ============================================================ */

/* Comprueba que un texto esté terminado correctamente y no esté vacío. */
static int texto_valido(const char *texto, size_t capacidad) {

    if (texto == NULL || capacidad == 0) {
        return 0;
    }

    size_t longitud = 0;

    /* Busca el terminador sin superar la capacidad disponible. */
    while (longitud < capacidad && texto[longitud] != '\0') {
        longitud++;
    }

    /* Rechaza textos que no estén terminados dentro de su capacidad. */
    if (longitud == capacidad) {
        return 0;
    }

    /* Comprueba que exista al menos un carácter que no sea un espacio. */
    for (size_t i = 0; i < longitud; i++) {

        if (!isspace((unsigned char)texto[i])) {
            return 1;
        }
    }

    return 0;
}

/* Valida los campos obligatorios y las enumeraciones de una muestra. */
static int muestra_valida(const Muestra *muestra) {

    if (muestra == NULL) {
        return 0;
    }

    if (!texto_valido(muestra->codigo, sizeof(muestra->codigo)) ||
        !texto_valido(muestra->nombre, sizeof(muestra->nombre)) ||
        !texto_valido(muestra->fecha, sizeof(muestra->fecha)) ||
        !texto_valido(muestra->lugar, sizeof(muestra->lugar))) {
        return 0;
    }

    if (muestra->fuente < FUENTE_RIO ||
        muestra->fuente > FUENTE_OTRA) {
        return 0;
    }

    if (muestra->uso < USO_CONSUMO_HUMANO ||
        muestra->uso > USO_OTRO) {
        return 0;
    }

    return 1;
}

/* ============================================================
 *  2. BÚSQUEDA DE MUESTRAS
 * ============================================================ */

/* Busca una muestra mediante su código identificador. */
const Muestra *muestras_buscar(
    const Muestra muestras[],
    int cantidad,
    const char *codigo
) {

    if (muestras == NULL || codigo == NULL ||
        cantidad < 0 || cantidad > MAX_MUESTRAS) {
        return NULL;
    }

    if (!texto_valido(codigo, MAX_CODIGO)) {
        return NULL;
    }

    for (int i = 0; i < cantidad; i++) {

        if (strcmp(muestras[i].codigo, codigo) == 0) {
            return &muestras[i];
        }
    }

    return NULL;
}

/* ============================================================
 *  3. REGISTRO DE MUESTRAS
 * ============================================================ */

/* Registra una nueva muestra si sus datos son válidos. */
EstadoMuestras muestras_registrar(
    Muestra muestras[],
    int *cantidad,
    const Muestra *nueva
) {

    if (muestras == NULL || cantidad == NULL || nueva == NULL) {
        return MUESTRAS_ERROR_ARGUMENTO;
    }

    if (*cantidad < 0 || *cantidad > MAX_MUESTRAS) {
        return MUESTRAS_ERROR_ARGUMENTO;
    }

    if (!muestra_valida(nueva)) {
        return MUESTRAS_DATOS_INVALIDOS;
    }

    if (*cantidad == MAX_MUESTRAS) {
        return MUESTRAS_LIMITE_ALCANZADO;
    }

    if (muestras_buscar(muestras, *cantidad, nueva->codigo) != NULL) {
        return MUESTRAS_CODIGO_DUPLICADO;
    }

    muestras[*cantidad] = *nueva;
    (*cantidad)++;

    return MUESTRAS_OK;
}

/* ============================================================
 *  4. ELIMINACIÓN DE MUESTRAS
 * ============================================================ */

/* Elimina una muestra y reorganiza las posiciones del arreglo. */
EstadoMuestras muestras_eliminar(
    Muestra muestras[],
    int *cantidad,
    const char *codigo
) {

    if (muestras == NULL || cantidad == NULL || codigo == NULL) {
        return MUESTRAS_ERROR_ARGUMENTO;
    }

    if (*cantidad < 0 || *cantidad > MAX_MUESTRAS) {
        return MUESTRAS_ERROR_ARGUMENTO;
    }

    if (!texto_valido(codigo, MAX_CODIGO)) {
        return MUESTRAS_DATOS_INVALIDOS;
    }

    for (int i = 0; i < *cantidad; i++) {

        if (strcmp(muestras[i].codigo, codigo) == 0) {

            for (int j = i; j < *cantidad - 1; j++) {
                muestras[j] = muestras[j + 1];
            }

            (*cantidad)--;

            return MUESTRAS_OK;
        }
    }

    return MUESTRAS_NO_ENCONTRADA;
}
