#include <stdio.h>
#include <stdlib.h>
#include "counter.h"
#include <math.h>

/*
    OPTIMIZACIÓN 4: Realización de operaciones por bloques (cache blocking)
    ---------------------------------------------------------------
    Respecto a la versión base (v0), se aplica un único cambio:

    El lazo interno sobre j se subdivide en bloques de tamaño BLOCK_SIZE.
    En lugar de recorrer toda la fila i de una vez (j = 0..n), se hacen
    sub-recorridos de longitud BLOCK_SIZE:
        for (jb = 0; jb < n; jb += BLOCK_SIZE)
            procesar j en [jb, min(jb+BLOCK_SIZE, n))

    Esto mejora la localidad espacial en caché: los BLOCK_SIZE elementos
    de x[] y de la fila i de a[] que se usan en cada sub-lazo caben en
    caché L1/L2 y se reutilizan antes de ser desalojados.

    Dentro de cada bloque se mantiene el 'if (j != i)' de la versión base
    para no mezclar con la optimización de división de lazos.

    El resto de la versión es idéntico a v0 (sin precálculo de inversos,
    sin desenrollamiento).
*/

#define tol        1e-5
#define max_iter   15000
#define BLOCK_SIZE 64   // ajustar según la caché L1 de la máquina objetivo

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
    fprintf(f, "v4Bloques,%d,%d,%.26f,%.0lf\n", n, iteraciones, norm2, cycles);
    fclose(f);
}

// -----------------------------------------------------------------------------------------------------------

int main(int argc, char* argv[]) {

    if (argc < 2) { printf("Error. Uso: ./v4 n\n"); exit(1); }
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

            // OPT 4: recorrido de la fila i por bloques de BLOCK_SIZE
            for (int jb = 0; jb < n; jb += BLOCK_SIZE) {
                int jend = (jb + BLOCK_SIZE < n) ? jb + BLOCK_SIZE : n;

                for (int j = jb; j < jend; j++) {
                    if (j != i) {            // base: if dentro del lazo
                        sigma += a[i*n + j] * x[j];
                    }
                }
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

    guardarCSV("v2Bloques.csv", n, iteraciones, norm2, cycles);

    free(a);
    free(b);
    free(x);
    free(x_new);

    return 0;
}