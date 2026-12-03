
#include <stdio.h>
#include <string.h>

#include "../src/muestras.h"

/* Verifica las funciones de administración de muestras. */
int main(void) {

    /* Inicializa el arreglo de muestras y su contador. */
    Muestra muestras[MAX_MUESTRAS] = {0};
    int cantidad = 0;

    /* Inicializa las muestras para las pruebas. */
    Muestra primera = {0};
    Muestra segunda = {0};
    Muestra duplicada = {0};
    Muestra invalida = {0};

    /* Asigna los datos de la primera muestra. */
    snprintf(primera.codigo, sizeof(primera.codigo), "M-001");
    snprintf(primera.nombre, sizeof(primera.nombre), "Muestra del rio");
    snprintf(primera.fecha, sizeof(primera.fecha), "2026-12-02");
    snprintf(primera.lugar, sizeof(primera.lugar), "Santo Domingo");
    primera.fuente = FUENTE_RIO;
    primera.uso = USO_CONSUMO_HUMANO;

    /* Asigna los datos de la segunda muestra. */
    snprintf(segunda.codigo, sizeof(segunda.codigo), "M-002");
    snprintf(segunda.nombre, sizeof(segunda.nombre), "Muestra del pozo");
    snprintf(segunda.fecha, sizeof(segunda.fecha), "2026-12-02");
    snprintf(segunda.lugar, sizeof(segunda.lugar), "Santo Domingo");
    segunda.fuente = FUENTE_POZO;
    segunda.uso = USO_RIEGO;

    /* Crea una muestra con un código duplicado. */
    duplicada = primera;
    snprintf(duplicada.nombre, sizeof(duplicada.nombre),
             "Muestra duplicada");

    /* Crea una muestra con datos inválidos. */
    invalida = primera;
    invalida.codigo[0] = '\0';

    /* Registra la primera muestra. */
    EstadoMuestras resultado = muestras_registrar(
        muestras, &cantidad, &primera
    );

    printf("Registro de primera muestra: %s\n",
           resultado == MUESTRAS_OK ? "CORRECTO" : "ERROR");

    /* Registra la segunda muestra. */
    resultado = muestras_registrar(
        muestras, &cantidad, &segunda
    );

    printf("Registro de segunda muestra: %s\n",
           resultado == MUESTRAS_OK ? "CORRECTO" : "ERROR");

    /* Comprueba el rechazo de códigos duplicados. */
    resultado = muestras_registrar(
        muestras, &cantidad, &duplicada
    );

    printf("Rechazo de codigo duplicado: %s\n",
           resultado == MUESTRAS_CODIGO_DUPLICADO ?
           "CORRECTO" : "ERROR");

    /* Comprueba el rechazo de datos inválidos. */
    resultado = muestras_registrar(
        muestras, &cantidad, &invalida
    );

    printf("Rechazo de muestra invalida: %s\n",
           resultado == MUESTRAS_DATOS_INVALIDOS ?
           "CORRECTO" : "ERROR");

    /* Busca una muestra registrada. */
    const Muestra *encontrada = muestras_buscar(
        muestras, cantidad, "M-001"
    );

    printf("Busqueda de muestra existente: %s\n",
           encontrada != NULL ? "CORRECTO" : "ERROR");

    /* Busca una muestra que no está registrada. */
    encontrada = muestras_buscar(
        muestras, cantidad, "M-999"
    );

    printf("Busqueda de muestra inexistente: %s\n",
           encontrada == NULL ? "CORRECTO" : "ERROR");

    /* Elimina una muestra registrada. */
    resultado = muestras_eliminar(
        muestras, &cantidad, "M-001"
    );

    printf("Eliminacion de muestra existente: %s\n",
           resultado == MUESTRAS_OK ? "CORRECTO" : "ERROR");

    /* Comprueba la eliminación de una muestra inexistente. */
    resultado = muestras_eliminar(
        muestras, &cantidad, "M-999"
    );

    printf("Rechazo de eliminacion inexistente: %s\n",
           resultado == MUESTRAS_NO_ENCONTRADA ?
           "CORRECTO" : "ERROR");

    /* Verifica la cantidad y reorganización del arreglo. */
    printf("Cantidad final de muestras: %s\n",
           cantidad == 1 ? "CORRECTA" : "ERROR");

    return 0;
}
