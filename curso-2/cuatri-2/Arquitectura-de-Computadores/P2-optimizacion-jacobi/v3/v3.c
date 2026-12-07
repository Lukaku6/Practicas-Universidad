#include <stdio.h>
#include <stdlib.h>
#include "counter.h"
#include <immintrin.h>
#include <omp.h>
#include <math.h>

#define tol 1e-5
#define max_iter 15000

int n = 1;
int c = 1;

void inicializarMatriz(double *a){
    for (int i = 0; i < n; i++) {
        double suma = 0.0;
        for (int j = 0; j < n; j++) {
            a[i*n + j] = rand() / (double)RAND_MAX;
            suma += fabs(a[i*n + j]);
        }
        a[i*n + i] = suma + 1.0;
    }
}

void inicializar(double *b, int n){
    for (int i = 0; i < n; i++) {
        b[i] = rand() / (double)RAND_MAX;
    }
}

void guardarCSV(const char *nombre_fichero, int n, int c, int iteraciones, double norm2, double cycles) {
    FILE *f = fopen(nombre_fichero, "a");

    if (f == NULL) {
        printf("Error al abrir el fichero CSV.\n");
        return;
    }

    fprintf(f, "v3,%d,%d,%d,%.26f,%.0lf\n", n, c, iteraciones, norm2, cycles);
    fclose(f);
}

int main(int argc, char* argv[]) {

    if (argc <= 1) {
        printf("Error, uso: ./ejecutable n c(opcional)\n");
        exit(1);
    }

    n = atoi(argv[1]);
    if (n <= 1) {
        printf("Introduce un tamaño válido.\n");
        exit(1);
    }

    if (argc >= 3) {
        c = atoi(argv[2]);
        if (c < 1) {
            printf("Introduce un número de hilos válido.\n");
            exit(1);
        }
    } else {
        c = 1;
    }

    double *a = malloc(n * n * sizeof(double));
    double *b = malloc(n * sizeof(double));
    double *x = malloc(n * sizeof(double));
    double *x_new = malloc(n * sizeof(double));

    if (a == NULL || b == NULL || x == NULL || x_new == NULL) {
        printf("Error reservando memoria.\n");
        free(a);
        free(b);
        free(x);
        free(x_new);
        exit(1);
    }

    double norm2;

    inicializar(b, n);
    inicializarMatriz(a);
    inicializar(x, n);

    start_counter();

    int iteraciones = 0;
    omp_set_num_threads(c);

    for (int iter = 0; iter < max_iter; iter++) {
        norm2 = 0.0;

        #pragma omp parallel for reduction(+:norm2) schedule(static)
        for (int i = 0; i < n; i++) {
            double sigma = 0.0;

            for (int j = 0; j < n; j++) {
                if (i != j) {
                    sigma += a[i*n + j] * x[j];
                }
            }

            x_new[i] = (b[i] - sigma) / a[i*n + i];
            double diff = x_new[i] - x[i];
            norm2 += diff * diff;
        }

        iteraciones++;

        #pragma omp parallel for schedule(static)
        for (int i = 0; i < n; i++) {
            x[i] = x_new[i];
        }

        if (sqrt(norm2) < tol) {
            break;
        }
    }

    double cycles = get_counter();

    printf("\nnº iteraciones: %d\n", iteraciones);
    printf("Valor de norm2: %.26f\n", norm2);
    printf("nº de ciclos: %lf\n", cycles);

    guardarCSV("resultados_v3_reduction_static.csv", n, c, iteraciones, norm2, cycles);

    free(a);
    free(b);
    free(x);
    free(x_new);

    return 0;
}