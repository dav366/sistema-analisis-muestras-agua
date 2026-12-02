
#include <stdio.h>
#include "../src/tipos.h"

int main(void) {
    Muestra muestra = {0};

    muestra.fuente = FUENTE_RIO;
    muestra.uso = USO_CONSUMO_HUMANO;

    AnalisisMuestra analisis = {0};

    printf("Estructuras cargadas correctamente.\n");
    printf("Total de parametros: %d\n", TOTAL_PARAMETROS);

    return 0;
}