/*
RESUMEN: el programa se basa un algoritmo voraz pero tiene que tener 2 modos. Tengo un txt con 2 columnas que contienen los procesos y el peso/tiempo de cada uno y leo todo el txt y lo guardo en structs y tengo que crear el 
algoritmo para que , segun el modo, escoja el orden preferible de los procesos para que, al hacer la suma de los tiempos acumulativos (LEER PDF Y VER TABLA), se seleccione el orden más pequeño de estos tiempos acumulativos o el
más grande.

No sirve con cojer el mejor orden y ponerlo al revés pq creo q no siempre se cumple esa relacion. 

Aclaracion: los tiempos que ponemos en el txt son como lo que tarda en empezarse un proceso por tener que esperar al anterior
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TAM_MAX 255

//defino la structura en la que almacenaré lo del txt

typedef struct {
    char nombreProceso[TAM_MAX];
    int tiempo;
} Proceso;


// esta funcion es para imprimir lo del txt por pantalla y asi tener la referencia de cuanto tarda cada proceso antes de que me lo de ordenado

void mostrarProcesos(Proceso *procesos, int n) {
    printf("\n");
    printf("Lista de procesos cargados:");
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("  %s - %d unidades de tiempo\n", procesos[i].nombreProceso, procesos[i].tiempo);
    }
    printf("\n");
}

//hago la suma de tiempos y por otra parte creo lo de acumulativo cuando vaya a mostrar los datos

int compararCreciente(const void *a, const void *b) {
    return ((Proceso *)a)->tiempo - ((Proceso *)b)->tiempo;
}

int compararDecreciente(const void *a, const void *b) {
    return ((Proceso *)b)->tiempo - ((Proceso *)a)->tiempo;
}

//el rewind es para poner el puntero al principio de nuevo y, tras haber contado todas las lineas, poder volver al principio del txt

int contarLineasFichero(FILE *f) {
    int count = 0;
    char buffer[TAM_MAX];
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        count++;
    }
    rewind(f);
    return count;
}

// Esta es la parte acumulativa de los tiempos calculados antes

void mostrarResultados(Proceso *procesos, int cantidadProcesos) {
    int tiempoEspera = 0;
    int esperaAcumulada = 0;
    printf("\n");
    printf("Orden de atención:");
    printf("\n");

    for (int i = 0; i < cantidadProcesos; i++) {
        printf("%s ", procesos[i].nombreProceso);
        if (i < cantidadProcesos - 1) {
            tiempoEspera += procesos[i].tiempo;
            esperaAcumulada += tiempoEspera;
        }
    }
    printf("\n");
    printf("Tiempo total de espera: %d\n\n", esperaAcumulada);
}

int main() {

    FILE *f = fopen("ListaProcesos.txt", "r");
    if (!f) {
        printf("Error al abrir el archivo");
        return 1;
    }

    int cantidadProcesos = contarLineasFichero(f);
    Proceso *procesos = malloc(cantidadProcesos * sizeof(Proceso));
    if (!procesos) {
        printf("Error al reservar memoria para el vector de procesos\n");
        fclose(f);
        return 1;
    }

    for (int i = 0; i < cantidadProcesos; i++) {
        fscanf(f, "%s %d", procesos[i].nombreProceso, &procesos[i].tiempo);
    }
    fclose(f);

    int opcion;
    
    mostrarProcesos(procesos, cantidadProcesos);
//MENU
    do {

        printf("Seleccione el modo de ordenación:\n");
        printf("1. Orden creciente\n");
        printf("2. Orden decreciente\n");
        printf("0. Salir\n");
        printf("Opción: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:

            //el quicksort es precisamente para ordenar el campo de tiempo de forma creciente o decreciente

                qsort(procesos, cantidadProcesos, sizeof(Proceso), compararCreciente);
                mostrarResultados(procesos, cantidadProcesos);
                break;
            case 2:
                qsort(procesos, cantidadProcesos, sizeof(Proceso), compararDecreciente);
                mostrarResultados(procesos, cantidadProcesos);
                break;
            case 0:
                printf("Fin de ejecucion");
                break;
            default:
                printf("Opción inválida. Intente de nuevo.");
                printf("\n");

        }

    } while (opcion != 0);
//importante liberar memoria
    free(procesos);
    return 0;
}

