
/*****************************************************************************************************/
/*           Programación para Mecatrónicos                                                          */
/* Nombre:    Omar David Guzmán Guerrero                                                             */
/* Matrícula: 2024-1884                                                                              */
/* Correo:    20241884@itla.edu.do                                                                   */
/* Sección:   Sábados                                                                                */
/* Proyecto:  Sistema de Análisis de Muestras de Agua                                                */
/* Link:      https://github.com/omardavidguzman/sistema-analisis-muestras-agua                      */
/* Fecha de entrega: Según planificación del proyecto                                                */
/*****************************************************************************************************/

/* SISTEMA DE ANÁLISIS DE MUESTRAS DE AGUA */

/* ============================================================
 *  1. BIBLIOTECAS Y MÓDULOS
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#include "tipos.h"
#include "muestras.h"
#include "analisis.h"
#include "diagnostico.h"
#include "informes.h"
#include "almacenamiento.h"

/* ============================================================
 *  2. FUNCIONES AUXILIARES
 * ============================================================ */

/*
 * Lee y valida una opción numérica introducida por el usuario.
 *
 * Retorna:
 *  1: lectura correcta.
 *  0: fin de la entrada.
 * -1: entrada inválida.
 */
static int leer_opcion(int *opcion)
{
    char entrada[100];
    char *fin;
    long valor;

    if (opcion == NULL) {
        return -1;
    }

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 0;
    }

    /* Comprueba si la entrada excedió el tamaño del buffer. */
    if (strchr(entrada, '\n') == NULL && !feof(stdin)) {
        int caracter;

        while ((caracter = getchar()) != '\n' && caracter != EOF) {
            /* Descarta el resto de la entrada. */
        }

        return -1;
    }

    errno = 0;
    valor = strtol(entrada, &fin, 10);

    /* Comprueba que se haya introducido un número válido. */
    if (entrada == fin || errno == ERANGE) {
        return -1;
    }

    /* Permite espacios después del número. */
    while (isspace((unsigned char)*fin)) {
        fin++;
    }

    if (*fin != '\0' || valor < 1 || valor > 5) {
        return -1;
    }

    *opcion = (int)valor;

    return 1;
}

/* ============================================================
 *  3. MENÚ PRINCIPAL
 * ============================================================ */

/*
 * Muestra las opciones disponibles y solicita una selección.
 */
static int mostrar_menu(void)
{
    int opcion;
    int estado_lectura;

    do {
        printf("\n");
        printf("==================================================\n");
        printf("       SISTEMA DE ANALISIS DE MUESTRAS DE AGUA\n");
        printf("==================================================\n");
        printf("  1. Gestion de muestras\n");
        printf("  2. Gestion de analisis\n");
        printf("  3. Diagnostico de muestras\n");
        printf("  4. Generacion de informes\n");
        printf("  5. Salir\n");
        printf("==================================================\n");
        printf("Seleccione una opcion: ");
        fflush(stdout);

        estado_lectura = leer_opcion(&opcion);

        if (estado_lectura == 0) {
            return 5;
        }

        if (estado_lectura == -1) {
            printf("\nEntrada invalida. Introduzca un numero del 1 al 5.\n");
        }

    } while (estado_lectura != 1);

    return opcion;
}

/* ============================================================
 *  4. FUNCIÓN PRINCIPAL
 * ============================================================ */

int main(void)
{
    int opcion;

    printf("\nInicializando el sistema...\n");

    do {
        opcion = mostrar_menu();

        switch (opcion) {
            case 1:
                printf("\nGestion de muestras seleccionada.\n");
                break;

            case 2:
                printf("\nGestion de analisis seleccionada.\n");
                break;

            case 3:
                printf("\nDiagnostico de muestras seleccionado.\n");
                break;

            case 4:
                printf("\nGeneracion de informes seleccionada.\n");
                break;

            case 5:
                printf("\nCerrando el sistema. Hasta pronto.\n");
                break;

            default:
                break;
        }

    } while (opcion != 5);

    return 0;
}