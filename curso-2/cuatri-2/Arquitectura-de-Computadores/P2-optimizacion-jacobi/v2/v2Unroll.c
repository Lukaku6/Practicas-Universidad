#include <stdio.h>
#include <stdlib.h>
#include "counter.h"
#include <math.h>

/*
    OPTIMIZACIÓN 3: Desenrollamiento de lazos (loop unrolling, factor x4)
    ---------------------------------------------------------------
    Respecto a la versión base (v0), se aplica un único cambio:

    El cuerpo del lazo interno se replica 4 veces por iteración
    (UNROLL = 4), de forma que el procesador puede emitir múltiples
    operaciones de punto flotante en vuelo sin esperar al incremento
    del índice ni a la comprobación de la condición de salida.

    Para poder desenrollar sin un 'if' en el medio, primero se divide
    el recorrido en los dos tramos que bordean la diagonal (igual que
    en v2), ya que de otro modo no se puede controlar cuándo saltarse j==i
    con granularidad de 4 elementos. Esta división es un prerrequisito
    técnico del desenrollamiento, no la optimización que se mide aquí.

    El lazo principal queda:
        for (j = 0; j + 4 <= i; j += 4) { 4 acumulaciones }
        for (; j < i; j++)                { resto sin desenrollar }
        // salta j == i
        for (j = i+1; j + 4 <= n; j += 4) { 4 acumulaciones }
        for (; j < n; j++)                  { resto sin desenrollar }

    El resto de la versión es idéntico a v0 (sin precálculo de inversos,
    sin bloques de caché).
*/

#define tol      1e-5
#define max_iter 15000
#define UNROLL   4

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
    fprintf(f, "v3Desenroll,%d,%d,%.26f,%.0lf\n", n, iteraciones, norm2, cycles);
    fclose(f);
}

// -----------------------------------------------------------------------------------------------------------

int main(int argc, char* argv[]) {

    if (argc < 2) { printf("Error. Uso: ./v3 n\n"); exit(1); }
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
            int j;

            // OPT 3: desenrollamiento x4 — tramo PRE-diagonal
            for (j = 0; j + UNROLL <= i; j += UNROLL) {
                sigma += a[i*n + j]   * x[j];
                sigma += a[i*n + j+1] * x[j+1];
                sigma += a[i*n + j+2] * x[j+2];
                sigma += a[i*n + j+3] * x[j+3];
            }
            for (; j < i; j++) { // resto pre-diagonal sin desenrollar
                sigma += a[i*n + j] * x[j];
            }

            // j == i se salta (prerrequisito para poder desenrollar)

            // OPT 3: desenrollamiento x4 — tramo POST-diagonal
            for (j = i + 1; j + UNROLL <= n; j += UNROLL) {
                sigma += a[i*n + j]   * x[j];
                sigma += a[i*n + j+1] * x[j+1];
                sigma += a[i*n + j+2] * x[j+2];
                sigma += a[i*n + j+3] * x[j+3];
            }
            for (; j < n; j++) { // resto post-diagonal sin desenrollar
                sigma += a[i*n + j] * x[j];
            }

            // Sin precálculo de inverso (base)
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

    guardarCSV("v2Unroll.csv", n, iteraciones, norm2, cycles);

    free(a);
    free(b);
    free(x);
    free(x_new);

    return 0;
}