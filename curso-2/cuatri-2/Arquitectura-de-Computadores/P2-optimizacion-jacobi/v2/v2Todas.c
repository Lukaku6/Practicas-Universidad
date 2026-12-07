#include <stdio.h>
#include <stdlib.h>
#include "counter.h"
#include <immintrin.h>
#include <omp.h>
#include <math.h>

#define tol 1e-5
#define max_iter 15000
#define BLOCK_SIZE 64  // Tamaño de bloque para caché (ajustar según experimentos)
#define UNROLL 4       // Factor de desenrollamiento

int n = 1;
int c = 1; //no hace falta hasta que no hagamos lo de OpenMP

/*
    Función que inicializa la matriz que se le pase como arg con valores aleatorios
*/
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

/*
    Función que inicializa el vector que se le pase como arg con valores aleatorios
*/
void inicializar(double *b, int n) {
    for (int i = 0; i < n; i++) {
        b[i] = rand() / (double)RAND_MAX;
    }
}

/*
    Función que reserva la memoria necesaria para las variables que tenemos, redondeando al siguiente múltiplo
    de 64. Lo ponemos como función auxiliar para que el main quede más legible y no repetir código.
*/
void *reservarMemoriaAlineada(size_t bytes) {
    size_t bytes_redondeados = ((bytes + 63) / 64) * 64;
    return aligned_alloc(64, bytes_redondeados);
}

void guardarCSV(const char *nombre_fichero, int n, int iteraciones, double norm2, double cycles) {
    FILE *f = fopen(nombre_fichero, "a");

    if (f == NULL) {
        printf("Error al abrir el fichero CSV.\n");
        return;
    }

    fprintf(f, "v2Todas,%d,%d,%.26f,%.0lf\n", n, iteraciones, norm2, cycles);
    fclose(f);
}


// -----------------------------------------------------------------------------------------------------------

int main(int argc, char* argv[]) {

    if (argc < 2) {
        // de aquí quité lo de c(opcional) porque en la experimentación del pdf pone que solo
        // se acepta como arg en la versión con OMP
        printf("Error. Uso: ./v2 n\n");
        exit(1);
    }
    if (argc >= 2) {
        n = atoi(argv[1]);
        if (n < 1) { printf("Introduce un tamaño válido.\n"); exit(1); }
    }

    double *a = reservarMemoriaAlineada((size_t)n * (size_t)n * sizeof(double));
    double *b = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *x = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *x_new = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *inv_diag = reservarMemoriaAlineada((size_t)n * sizeof(double));

    inicializar(b, n);
    inicializarMatriz(a);
    inicializar(x, n);

    // precalcular inversos de la diagonal (reducción de instrucciones)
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
            int j;

            // recorrido de la fila i por bloques
            for (int jb = 0; jb < n; jb += BLOCK_SIZE) { //en lugar de hacer de j=0 a n, hacemos de jb=0 a block_size, y luego de block_size a 2*block_size, etc
                int jend = jb + BLOCK_SIZE < n ? jb + BLOCK_SIZE : n; //para que no sobrepase el tamaño de la matriz, si el tamaño de jb + block_size es mayor que n, entonces jend será n.

                // división de lazos: separamos j==i del resto
                // tramo antes de la diagonal
                int jend_pre = (i < jend) ? i : jend;

                // desenrollamiento x4 del tramo pre-diagonal
                for (j = jb; j + UNROLL <= jend_pre; j += UNROLL) { // podríamos aumentar el tamaño del unroll si lo vemos conveniente
                    sigma += a[i*n + j]   * x[j];
                    sigma += a[i*n + j+1] * x[j+1];
                    sigma += a[i*n + j+2] * x[j+2];
                    sigma += a[i*n + j+3] * x[j+3];
                }
                for (; j < jend_pre; j++) { // resto sin desenrollar
                    sigma += a[i*n + j] * x[j];
                }

                // saltamos j==i (división de lazo: evitamos el if dentro)
                // tramo después de la diagonal
                int jstart_post = (i + 1 > jb) ? i + 1 : jb;
                if (jstart_post < jb) jstart_post = jb;

                // OPT 3: desenrollamiento x4 del tramo post-diagonal
                for (j = jstart_post; j + UNROLL <= jend; j += UNROLL) {
                    sigma += a[i*n + j]   * x[j];
                    sigma += a[i*n + j+1] * x[j+1];
                    sigma += a[i*n + j+2] * x[j+2];
                    sigma += a[i*n + j+3] * x[j+3];
                }
                for (; j < jend; j++) { // resto sin desenrollar
                    sigma += a[i*n + j] * x[j];
                }
            }

            // usamos inverso precalculado en lugar de dividir
            x_new[i] = (b[i] - sigma) * inv_diag[i];
            double diff = x_new[i] - x[i];
            norm2 += diff * diff; // pow(x,2) → x*x
        }

        iteraciones++;

        // intercambio de punteros en lugar de copiar (O(1) en vez de O(n))
        double *tmp = x;
        x     = x_new;
        x_new = tmp;

        /*
        En lugar de hacer:
        for(int i = 0; i < n; i++){
            x[i] = x_new[i];
        }
        hacemos un simple intercambio de punteros, lo que es mucho más eficiente y no afecta al conteo de ciclos del bucle principal.
        */

        if ((norm2) < tol*tol) break; //eliminamos sqrt que es una operación costosa
    }

    double cycles = get_counter();

    printf("nº iteraciones: %d\n",    iteraciones);
    printf("Valor de norm2: %.26f\n", norm2);
    printf("nº de ciclos:   %lf\n",   cycles);

    guardarCSV("resultados_v2.csv", n, iteraciones, norm2, cycles);

    free(a);
    free(b);
    free(x);
    free(x_new);
    free(inv_diag);

    return 0;
}