
#include <stdio.h>
#include "../../src/tipos.h"

/* Verifica las estructuras y enumeraciones del sistema. */
int main(void) {

    /* Inicializa las estructuras de prueba. */
    Muestra muestra = {0};
    AnalisisMuestra analisis = {0};

    /* Asigna valores de prueba a la muestra. */
    muestra.fuente = FUENTE_RIO;
    muestra.uso = USO_CONSUMO_HUMANO;

    /* Calcula la cantidad de resultados disponibles. */
    int cantidad_resultados =
        sizeof(analisis.resultados) /
        sizeof(analisis.resultados[0]);

    /* Comprueba la inicialización del primer resultado. */
    printf("Estructuras cargadas correctamente.\n");
    printf("Total de parametros: %d\n", TOTAL_PARAMETROS);
    printf("Fuente asignada: %d\n", muestra.fuente);
    printf("Uso previsto: %d\n", muestra.uso);
    printf("Cantidad de resultados: %d\n", cantidad_resultados);
    printf("Estado inicial del primer resultado: %d\n",
           analisis.resultados[0].estado);

    return 0;
}
