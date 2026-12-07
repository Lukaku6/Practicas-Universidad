#include <stdio.h>
#include <stdlib.h>
#include "counter.h"
#include <math.h>

/*
    OPTIMIZACIÓN 2: División de lazos
    ---------------------------------------------------------------
    Respecto a la versión base (v0), se aplica un único cambio:

    El lazo interno sobre j contenía un 'if (j != i)' para saltarse
    el elemento diagonal. Esa condición se evalúa n veces por fila y
    rompe el flujo predecible del bucle (dependencia de control).

    La división de lazos elimina el 'if' partiendo el recorrido en dos
    tramos contiguos que rodean el índice diagonal:
        - Tramo pre-diagonal:  j = 0  .. i-1
        - Salto explícito de j == i
        - Tramo post-diagonal: j = i+1 .. n-1

    De este modo el procesador no necesita evaluar ninguna condición
    dentro del cuerpo del bucle.

    El resto de la versión es idéntico a v0 (sin precálculo de inversos,
    sin desenrollamiento, sin bloques).
*/

#define tol      1e-5
#define max_iter 15000

int n = 1;

void inicializarMatriz(double *a) {
    for (int i = 0; i < n; i++) {
        double suma = 0.0;
        for (int j = 0; j < n; j++) {
            a[i*n + j] = rand() / (double)RAND_MAX;
            suma += fabs(a[i*n + j]);
        }
        a[i*n + i] = suma + 1.0;
    }
}

void inicializar(double *b, int n) {
    for (int i = 0; i < n; i++) {
        b[i] = rand() / (double)RAND_MAX;
    }
}

void *reservarMemoriaAlineada(size_t bytes) {
    size_t bytes_redondeados = ((bytes + 63) / 64) * 64;
    return aligned_alloc(64, bytes_redondeados);
}

void guardarCSV(const char *nombre_fichero, int n, int iteraciones, double norm2, double cycles) {
    FILE *f = fopen(nombre_fichero, "a");
    if (f == NULL) { printf("Error al abrir el fichero CSV.\n"); return; }
    fprintf(f, "v2DivLazos,%d,%d,%.26f,%.0lf\n", n, iteraciones, norm2, cycles);
    fclose(f);
}

// -----------------------------------------------------------------------------------------------------------

int main(int argc, char* argv[]) {

    if (argc < 2) { printf("Error. Uso: ./v2 n\n"); exit(1); }
    n = atoi(argv[1]);
    if (n < 1) { printf("Introduce un tamaño válido.\n"); exit(1); }

    double *a     = reservarMemoriaAlineada((size_t)n * (size_t)n * sizeof(double));
    double *b     = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *x     = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *x_new = reservarMemoriaAlineada((size_t)n * sizeof(double));

    inicializar(b, n);
    inicializarMatriz(a);
    inicializar(x, n);

    start_counter();

    double norm2;
    int iteraciones = 0;

    for (int iter = 0; iter < max_iter; iter++) {
        norm2 = 0.0;

        for (int i = 0; i < n; i++) {
            double sigma = 0.0;

            // OPT 2: división de lazos — tramo PRE-diagonal (j < i)
            for (int j = 0; j < i; j++) {
                sigma += a[i*n + j] * x[j];
            }
            // j == i se salta implícitamente (no hay if)

            // OPT 2: tramo POST-diagonal (j > i)
            for (int j = i + 1; j < n; j++) {
                sigma += a[i*n + j] * x[j];
            }

            // Sin precálculo de inverso (versión base)
            x_new[i] = (b[i] - sigma) / a[i*n + i];

            double diff = x_new[i] - x[i];
            norm2 += pow(diff, 2); // base: pow
        }

        iteraciones++;

        // Copia explícita (base, sin intercambio de punteros)
        for (int i = 0; i < n; i++) {
            x[i] = x_new[i];
        }

        if (sqrt(norm2) < tol) break; // base: con sqrt
    }

    double cycles = get_counter();

    printf("nº iteraciones: %d\n",    iteraciones);
    printf("Valor de norm2: %.26f\n", norm2);
    printf("nº de ciclos:   %lf\n",   cycles);

    guardarCSV("v2DivisionLazo.csv", n, iteraciones, norm2, cycles);

    free(a);
    free(b);
    free(x);
    free(x_new);

    return 0;
}