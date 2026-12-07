#include <stdio.h>
#include <stdlib.h>
#include "counter.h"
#include <immintrin.h>
#include <omp.h>
#include <math.h>

#define tol 1e-5
#define max_iter 15000

int n=1;
int c=1;

void inicializarMatriz(double *a){

    for (int i = 0; i < n; i++) {
        double suma = 0.0;
        for (int j = 0; j < n; j++) {
            a[i*n + j] = rand() / (double)RAND_MAX;
            suma += fabs(a[i*n + j]);
        }
        // Diagonal dominante: el elemento diagonal supera la suma del resto
        a[i*n + i] = suma + 1.0;
    }

}


void inicializar(double *b, int n){
    for (int i = 0; i < n; i++) {
        b[i] = rand()/(double)RAND_MAX;
    }
}

void guardarCSV(const char *nombre_fichero, int n, int iteraciones, double norm2, double cycles) {
    FILE *f = fopen(nombre_fichero, "a");

    if (f == NULL) {
        printf("Error al abrir el fichero CSV.\n");
        return;
    }

    fprintf(f, "v1,%d,%d,%.26f,%.0lf\n", n, iteraciones, norm2, cycles);
    fclose(f);
}

// ------------------------------------------------------------------------------------------------

int main(int argc, char* argv[]) {
    
    // recibidos por argumento: n (tamaño) y c (número de hilos)
    if (argc < 2) {
        printf("Error. Uso: ./v1 n\n");
        exit(1);
    }

    if(argc == 2){
      
        n = atoi(argv[1]);
        if (n <= 1) {
            printf("Introduce un tamaño válido.\n");
            exit(1);
        }
    }else if(argc == 3){
        n = atoi(argv[1]);
        if (n < 1) {
        printf("Introduce un tamaño válido.\n");
        exit(1);
    }
    }

    //valores de n a probar:  n=1250 (pequeño), 2000 (mediano), 3200 (grande)

    /*
    Una matriz cuadrada es diagonal dominante si en cada fila, el valor absoluto del elemento 
    de la diagonal principal es mayor o igual a la suma de los valores absolutos de los demás elementos de esa misma fila
    por tanto, el valor de la diagonal tiene que ser mucho mayor al resto de valores de la misma fila
    */

    double *a = malloc(n * n * sizeof(double));
    double *b = malloc(n * sizeof(double));
    double *x = malloc(n * sizeof(double));
    double *x_new = malloc(n * sizeof(double));

    double norm2;

    inicializar(b, n);
    inicializarMatriz(a);

    /* inicializar vector x */
    inicializar(x, n);

    start_counter();

    int iteraciones = 0;
    for (int iter = 0; iter < max_iter; iter++) {
        norm2 = 0;

        for (int i = 0; i < n; i++) {
            double sigma = 0.0;
            for (int j = 0; j < n; j++) {
                if (i != j) {
                    sigma += a[i*n + j] * x[j];

                }
            }
            x_new[i] = (b[i] - sigma) / a[i*n + i];
            norm2 += pow((x_new[i] - x[i]), 2);
        }

        iteraciones++;
        /* copiar x_new en x */
        for(int i = 0; i < n; i++){
            x[i] = x_new[i];
        }

        if (sqrt(norm2) < tol) { //cuando la norma sea excesivamente pequeña, dejamos de iterar pq no es necesario alcanzar el max_iter
            break;
        }
    }
    
    double cycles = get_counter();

    printf("\nnº iteraciones: %d\n", iteraciones);
    printf("Valor de norm2: %.26f\n", norm2);
    printf ("nº de ciclos: %lf\n", cycles);

    guardarCSV("resultados_v1.csv", n, iteraciones, norm2, cycles);

    free(a);
    free(b);
    free(x);
    free(x_new);

    return 0;
}