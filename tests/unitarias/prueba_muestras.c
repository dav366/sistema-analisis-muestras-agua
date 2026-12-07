
#include <stdio.h>
#include <string.h>

#include "../../src/muestras.h"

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

    verificar("Registro de primera muestra",
              resultado == MUESTRAS_OK && cantidad == 1);

    /* Registra la segunda muestra. */
    resultado = muestras_registrar(
        muestras, &cantidad, &segunda
    );

    verificar("Registro de segunda muestra",
              resultado == MUESTRAS_OK && cantidad == 2);

    /* Comprueba el rechazo de códigos duplicados. */
    resultado = muestras_registrar(
        muestras, &cantidad, &duplicada
    );

    verificar("Rechazo de codigo duplicado",
              resultado == MUESTRAS_CODIGO_DUPLICADO &&
              cantidad == 2);

    /* Comprueba el rechazo de datos inválidos. */
    resultado = muestras_registrar(
        muestras, &cantidad, &invalida
    );

    verificar("Rechazo de muestra invalida",
              resultado == MUESTRAS_DATOS_INVALIDOS &&
              cantidad == 2);

    /* Busca una muestra registrada. */
    const Muestra *encontrada = muestras_buscar(
        muestras, cantidad, "M-001"
    );

    verificar("Busqueda de muestra existente",
              encontrada != NULL);

    /* Busca una muestra que no está registrada. */
    encontrada = muestras_buscar(
        muestras, cantidad, "M-999"
    );

    verificar("Busqueda de muestra inexistente",
              encontrada == NULL);

    /* Elimina una muestra registrada. */
    resultado = muestras_eliminar(
        muestras, &cantidad, "M-001"
    );

    verificar("Eliminacion de muestra existente",
              resultado == MUESTRAS_OK && cantidad == 1);

    /* Comprueba la eliminación de una muestra inexistente. */
    resultado = muestras_eliminar(
        muestras, &cantidad, "M-999"
    );

    verificar("Rechazo de eliminacion inexistente",
              resultado == MUESTRAS_NO_ENCONTRADA &&
              cantidad == 1);

    /* Verifica que el arreglo conserve la muestra restante. */
    verificar("Conservacion de la muestra restante",
              strcmp(muestras[0].codigo, "M-002") == 0);

    /* Presenta el resumen de las pruebas. */
    printf("\nResultados de las pruebas:\n");
    printf("Aprobadas: %d\n", aprobadas);
    printf("Fallidas: %d\n", fallidas);

    /* Devuelve un código de error si alguna prueba falla. */
    return fallidas == 0 ? 0 : 1;
}
