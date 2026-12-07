#include <stdio.h>
#include <stdlib.h>
#include "counter.h"
#include <math.h>

/*
    OPTIMIZACIÓN 1: Reducción del número total de instrucciones
    ---------------------------------------------------------------
    Respecto a la versión base (v0), se aplican los siguientes cambios:

    a) Precálculo de los inversos de la diagonal (inv_diag[i] = 1/a[i*n+i]).
       La división es una operación costosa; si el divisor no cambia entre
       iteraciones del lazo externo (iter), podemos calcularla una sola vez
       antes del bucle principal y reutilizarla.
         BASE:    x_new[i] = (b[i] - sigma) / a[i*n+i];   ← división en cada iter
         OPT:     x_new[i] = (b[i] - sigma) * inv_diag[i]; ← multiplicación

    b) pow(diff, 2) → diff*diff.
       pow() llama a una función de biblioteca con overhead; una multiplicación
       simple es equivalente y mucho más barata.
         BASE:    norm2 += pow(diff, 2);
         OPT:     norm2 += diff * diff;

    c) Intercambio de punteros en lugar de copiar el vector (O(1) vs O(n)).
         BASE:    for(i) x[i] = x_new[i];
         OPT:     double *tmp = x; x = x_new; x_new = tmp;

    d) Comparación al cuadrado para evitar sqrt().
         BASE:    if (sqrt(norm2) < tol)
         OPT:     if (norm2 < tol*tol)

    El lazo interno sigue con el 'if (j != i)' de la versión base.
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
    fprintf(f, "v1ReducInstr,%d,%d,%.26f,%.0lf\n", n, iteraciones, norm2, cycles);
    fclose(f);
}

// -----------------------------------------------------------------------------------------------------------

int main(int argc, char* argv[]) {

    if (argc < 2) { printf("Error. Uso: ./v1 n\n"); exit(1); }
    n = atoi(argv[1]);
    if (n < 1) { printf("Introduce un tamaño válido.\n"); exit(1); }

    double *a        = reservarMemoriaAlineada((size_t)n * (size_t)n * sizeof(double));
    double *b        = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *x        = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *x_new    = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *inv_diag = reservarMemoriaAlineada((size_t)n * sizeof(double)); // OPT 1a

    inicializar(b, n);
    inicializarMatriz(a);
    inicializar(x, n);

    // OPT 1a: precalcular inversos de la diagonal una sola vez
    for (int i = 0; i < n; i++) {
        inv_diag[i] = 1.0 / a[i*n + i];
    }

    start_counter();

    double norm2;
    int iteraciones = 0;

    for (int iter = 0; iter < max_iter; iter++) {
        norm2 = 0.0;

        for (int i = 0; i < n; i++) {
            double sigma = 0.0;

            // Lazo base: todavía con if dentro (sin división de lazos aún)
            for (int j = 0; j < n; j++) {
                if (j != i) {
                    sigma += a[i*n + j] * x[j];
                }
            }

            // OPT 1a: multiplicación por inverso en lugar de división
            x_new[i] = (b[i] - sigma) * inv_diag[i];

            double diff = x_new[i] - x[i];
            norm2 += diff * diff; // OPT 1b: diff*diff en lugar de pow(diff,2)
        }

        iteraciones++;

        // OPT 1c: intercambio de punteros en lugar de copia O(n)
        double *tmp = x;
        x     = x_new;
        x_new = tmp;

        if (norm2 < tol*tol) break; // OPT 1d: sin sqrt()
    }

    double cycles = get_counter();

    printf("nº iteraciones: %d\n",    iteraciones);
    printf("Valor de norm2: %.26f\n", norm2);
    printf("nº de ciclos:   %lf\n",   cycles);

    guardarCSV("v2Reduccion.csv", n, iteraciones, norm2, cycles);

    free(a);
    free(b);
    free(x);
    free(x_new);
    free(inv_diag);

    return 0;
}