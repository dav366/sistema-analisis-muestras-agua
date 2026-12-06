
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
 * Lee y valida una opción numérica dentro de un rango.
 *
 * Retorna:
 *  1: lectura correcta.
 *  0: fin de la entrada.
 * -1: entrada inválida.
 */
static int leer_opcion(int *opcion, int minimo, int maximo)
{
    char entrada[100];
    char *fin;
    long valor;

    if (opcion == NULL || minimo > maximo) {
        return -1;
    }

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 0;
    }

    if (strchr(entrada, '\n') == NULL && !feof(stdin)) {
        int caracter;

        while ((caracter = getchar()) != '\n' && caracter != EOF) {
            /* Descarta el resto de la entrada. */
        }

        return -1;
    }

    errno = 0;
    valor = strtol(entrada, &fin, 10);

    if (entrada == fin || errno == ERANGE) {
        return -1;
    }

    while (isspace((unsigned char)*fin)) {
        fin++;
    }

    if (*fin != '\0' || valor < minimo || valor > maximo) {
        return -1;
    }

    *opcion = (int)valor;

    return 1;
}

/* ============================================================
 *  3. MENÚ PRINCIPAL
 * ============================================================ */

/*
 * Muestra las opciones principales del sistema.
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

        estado_lectura = leer_opcion(&opcion, 1, 5);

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
 *  4. ESTRUCTURA GENERAL DE LOS SUBMENÚS
 * ============================================================ */

/*
 * Muestra un submenú y valida la opción seleccionada.
 *
 * La última opción siempre corresponde a regresar.
 */
static int mostrar_submenu(
    const char *titulo,
    const char *opciones[],
    int cantidad_opciones
)
{
    int opcion;
    int estado_lectura;

    if (titulo == NULL || opciones == NULL || cantidad_opciones < 1) {
        return 0;
    }

    do {
        printf("\n");
        printf("==================================================\n");
        printf("  %s\n", titulo);
        printf("==================================================\n");

        for (int i = 0; i < cantidad_opciones; i++) {
            printf("  %d. %s\n", i + 1, opciones[i]);
        }

        printf("==================================================\n");
        printf("Seleccione una opcion: ");
        fflush(stdout);

        estado_lectura = leer_opcion(
            &opcion,
            1,
            cantidad_opciones
        );

        if (estado_lectura == 0) {
            return cantidad_opciones;
        }

        if (estado_lectura == -1) {
            printf("\nEntrada invalida. Seleccione una opcion disponible.\n");
        }

    } while (estado_lectura != 1);

    return opcion;
}

/* ============================================================
 *  5. SUBMENÚ DE GESTIÓN DE MUESTRAS
 * ============================================================ */

static void menu_muestras(void)
{
    const char *opciones[] = {
        "Registrar nueva muestra",
        "Consultar muestras",
        "Eliminar muestra",
        "Volver al menu principal"
    };

    int opcion;

    do {
        opcion = mostrar_submenu(
            "GESTION DE MUESTRAS",
            opciones,
            4
        );

        switch (opcion) {
            case 1:
                printf("\nRegistro de muestras seleccionado.\n");
                break;

            case 2:
                printf("\nConsulta de muestras seleccionada.\n");
                break;

            case 3:
                printf("\nEliminacion de muestras seleccionada.\n");
                break;

            case 4:
                printf("\nRegresando al menu principal...\n");
                break;

            default:
                break;
        }

    } while (opcion != 4);
}

/* ============================================================
 *  6. SUBMENÚ DE GESTIÓN DE ANÁLISIS
 * ============================================================ */

static void menu_analisis(void)
{
    const char *opciones[] = {
        "Seleccionar muestra",
        "Registrar resultado de analisis",
        "Consultar resultados",
        "Marcar parametro como no aplicable",
        "Volver al menu principal"
    };

    int opcion;

    do {
        opcion = mostrar_submenu(
            "GESTION DE ANALISIS",
            opciones,
            5
        );

        switch (opcion) {
            case 1:
                printf("\nSeleccion de muestra.\n");
                break;

            case 2:
                printf("\nRegistro de resultados seleccionado.\n");
                break;

            case 3:
                printf("\nConsulta de resultados seleccionada.\n");
                break;

            case 4:
                printf("\nRegistro de parametros no aplicables seleccionado.\n");
                break;

            case 5:
                printf("\nRegresando al menu principal...\n");
                break;

            default:
                break;
        }

    } while (opcion != 5);
}

/* ============================================================
 *  7. SUBMENÚ DE DIAGNÓSTICO
 * ============================================================ */

static void menu_diagnostico(void)
{
    const char *opciones[] = {
        "Evaluar muestra",
        "Volver al menu principal"
    };

    int opcion;

    do {
        opcion = mostrar_submenu(
            "DIAGNOSTICO DE MUESTRAS",
            opciones,
            2
        );

        switch (opcion) {
            case 1:
                printf("\nEvaluacion de muestra seleccionada.\n");
                break;

            case 2:
                printf("\nRegresando al menu principal...\n");
                break;

            default:
                break;
        }

    } while (opcion != 2);
}

/* ============================================================
 *  8. SUBMENÚ DE GENERACIÓN DE INFORMES
 * ============================================================ */

static void menu_informes(void)
{
    const char *opciones[] = {
        "Mostrar informe por consola",
        "Guardar informe en archivo",
        "Volver al menu principal"
    };

    int opcion;

    do {
        opcion = mostrar_submenu(
            "GENERACION DE INFORMES",
            opciones,
            3
        );

        switch (opcion) {
            case 1:
                printf("\nVisualizacion de informes seleccionada.\n");
                break;

            case 2:
                printf("\nGuardado de informes seleccionado.\n");
                break;

            case 3:
                printf("\nRegresando al menu principal...\n");
                break;

            default:
                break;
        }

    } while (opcion != 3);
}

/* ============================================================
 *  9. FUNCIÓN PRINCIPAL
 * ============================================================ */

int main(void)
{
    int opcion;

    printf("\nInicializando el sistema...\n");

    do {
        opcion = mostrar_menu();

        switch (opcion) {
            case 1:
                menu_muestras();
                break;

            case 2:
                menu_analisis();
                break;

            case 3:
                menu_diagnostico();
                break;

            case 4:
                menu_informes();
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