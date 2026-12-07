#include <stdio.h>
#include <stdlib.h>
#include "counter.h"
#include <immintrin.h>
#include <math.h>
#include <stdint.h>
#include <stdalign.h>

#define tol 1e-5
#define max_iter 15000
#define BLOCK_SIZE 64  // Tamaño de bloque para caché (ajustar según experimentos)
#define UNROLL 4 

//PARA COMPILAR ESTO HAY QUE USAR FLAGS ESPECIFICAS PARA PODER USAR LOS AVX


int n = 1;
int lda = 1;

/*
    Función que inicializa la matriz que se le pase como arg con valores aleatorios
*/
void inicializarMatriz(double *a) {
    for (int i = 0; i < n; i++) {
        double suma = 0.0;
        for (int j = 0; j < n; j++) {
            a[i*lda + j] = rand() / (double)RAND_MAX;
            suma += fabs(a[i*lda + j]);
        }
        for (int j = n; j < lda; j++) {
            a[i*lda + j] = 0.0;
        }
        a[i*lda + i] = suma + 1.0;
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

    fprintf(f, "v4,%d,%d,%.26f,%.0lf\n", n, iteraciones, norm2, cycles);
    fclose(f);
}


// -----------------------------------------------------------------------------------------------------------

int main(int argc, char* argv[]) {

    if (argc < 2) {
        // de aquí quité lo de c(opcional) porque en la experimentación del pdf pone que solo
        // se acepta como arg en la versión con OMP
        printf("Error. Uso: ./v4 n\n");
        exit(1);
    }
    if (argc >= 2) {
        n = atoi(argv[1]);
        if (n < 1) { printf("Introduce un tamaño válido.\n"); exit(1); }
    }

    lda = ((n + 3) / 4) * 4;

    double *a = reservarMemoriaAlineada((size_t)n * (size_t)lda * sizeof(double));
    double *b = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *x = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *x_new = reservarMemoriaAlineada((size_t)n * sizeof(double));
    double *inv_diag = reservarMemoriaAlineada((size_t)n * sizeof(double));

    if (!a || !b || !x || !x_new || !inv_diag) {
        printf("Error al reservar memoria.\n");
        free(a);
        free(b);
        free(x);
        free(x_new);
        free(inv_diag);
        exit(1);
    }

    inicializar(b, n);
    inicializarMatriz(a);
    inicializar(x, n);

    // precalcular inversos de la diagonal (reducción de instrucciones)
    for (int i = 0; i < n; i++) {
        inv_diag[i] = 1.0 / a[i*lda + i];
    }

    start_counter();

    double norm2;
    int iteraciones = 0;

    for (int iter = 0; iter < max_iter; iter++) {
        iteraciones = iter + 1;
        norm2 = 0.0;
    
        for (int i = 0; i < n; i++) {
    
            double sigma = 0.0;
            __m256d vsum = _mm256_setzero_pd();
    
            double *ai = &a[i*lda]; //puntero que apunta al inicio de la fila i de la matriz a

            //es una optimizacion que permite que no tengamos que ir calculando la posicion de a[i*n + j] cada vez, sino que con el puntero ai ya tenemos la fila i y solo tenemos que sumar j para acceder a cada elemento de esa fila i
    
            int j;
    
            // recorrido de la fila por bloques
            for (int jb = 0; jb < n; jb += BLOCK_SIZE) {
    
                int jend = (jb + BLOCK_SIZE < n) ? jb + BLOCK_SIZE : n; //si el tamaño de la fila no es múltiplo de BLOCK_SIZE, el último bloque puede ser más pequeño, por eso calculamos el final del bloque con esta expresión
    

                //jend por tanto es el inidicador del final de bloque para el propio bloque con el que estamos trabajando.

                //si jend esta al final de la fila y la fila no es multiplo de block size, solo llega hasta n.

            

                /* ---------------- PRE DIAGONAL ---------------- */
    
                int jend_pre = (i < jend) ? i : jend;
                
                j = jb;

                // Procesar elementos desalineados al inicio de cada bloque (escalar)
                for (; j < jend_pre && (((uintptr_t)(&ai[j])) % 32 != 0); j++) {
                    sigma += ai[j] * x[j];
                }

                //si el final del bloque esta despues de la diagonal, paramos en la diagonal, sino, mantenemos el final del bloque que establecimos antes
    
                for (; j + 4 <= jend_pre; j += 4) { //4 doubles son 4*8 bytes, que es el tamaño del registro avx, por eso el +4 en el bucle

                    //es como un unrollin +4 como el de v2 pero mejorado pq hay paralelismo de datos
    
                    __m256d va = _mm256_load_pd(&ai[j]);

                    //lo que estamos haciendo aquí es cargar en el registro avx los 4 elementos de la fila i que corresponden a las columnas j, j+1, j+2 y j+3. Es decir, estamos cargando un bloque de 4 elementos de la fila i a partir de la columna j.

                    __m256d vx = _mm256_load_pd(&x[j]);

                    //aqui estamos cargando en otro registro avx los 4 elementos del vector x que corresponden a las posiciones j, j+1, j+2 y j+3. Es decir, estamos cargando un bloque de 4 elementos del vector x a partir de la posición j.
    

                    // esto sigue respedanto el codigo de v1:  sigma += a[i*n + j] * x[j];

                    //simplemente primero estamos llevando a cabo las multiplicaciones para posteriormente hacer la suma acumulativa en el registro vsum
                    __m256d vmul = _mm256_mul_pd(va, vx);
    
                    vsum = _mm256_add_pd(vsum, vmul);
                }

                //procesamos los elementos previos a la diagonal que no pudieron ser procesados arriba pq el bloque no terminaba en la diagonal o porque el bloque es menor que 4 elementos 
    
                //esto se cumple por la condicion de antes de j+4 <= jend_pre porque deja pendientes los sigmas que quedan por calcular al comprobar j+4 antes de ejecutar los avx
                for (; j < jend_pre; j++) {
                    sigma += ai[j] * x[j];
                }
    
                /* ---------------- POST DIAGONAL ---------------- */
    
                //replicamos lo que hicimos antes

                int jstart_post = (i + 1 > jb) ? i + 1 : jb;  //si el inicio del bloque esta antes de la diagonal o en ella, empezamos en la diagonal +1, sino, mantenemos el inicio del bloque que establecimos antes
        
                j = jstart_post;

                // Escalar desalineados al inicio
                for (; j < jend && (((uintptr_t)(&ai[j])) % 32 != 0); j++) {
                    sigma += ai[j] * x[j];
                }

                for (; j + 4 <= jend; j += 4) {
    
                    __m256d va = _mm256_load_pd(&ai[j]); //esta funcion carga de 4 en 4 elementos directamente. Esto es asi pq se carga hasta llenarse y los datos estan alineados y son doubles
                    __m256d vx = _mm256_load_pd(&x[j]);
    
                    __m256d vmul = _mm256_mul_pd(va, vx);
    
                    vsum = _mm256_add_pd(vsum, vmul);

                    //como dijimos antes, respeta perfectamente el pseudocodigo pero hace todo de 4 en 4, multplicando el ai con el x antes de acumular los valores sumados
                }
    

                //volvemos a limpiar aquellas sumas que no se han podido hacer con avx por el tema de los bloques o porque el bloque no es múltiplo de 4, pero esta vez para la parte posterior a la diagonal

                for (; j < jend; j++) {
                    sigma += ai[j] * x[j];
                }
            }
    
            /* -------- reducción del vector AVX -------- */
    
            _Alignas(32) double temp[4]; // tuve que poner esta porque la que estaba antes no se puede usar según el enunciado 
            _mm256_store_pd(temp, vsum);
    
            sigma += temp[0] + temp[1] + temp[2] + temp[3];  //Primero volcamos en temp los 4 resultados obtenidos de las 4 operaciones paralelas por separado y las sumamos el conjunto volcando ese resultado en sigma
    
            /* -------- actualización Jacobi -------- */
    
            double xi_new = (b[i] - sigma) * inv_diag[i];
            double diff = xi_new - x[i];
    
            x_new[i] = xi_new;
    
            norm2 += diff * diff;
        }
    
        /* intercambio de vectores */
    
        double *tmp = x;
        x = x_new;
        x_new = tmp;
    
        if (norm2 < tol * tol) break;
    }

    double cycles = get_counter();

    printf("nº iteraciones: %d\n",    iteraciones);
    printf("Valor de norm2: %.26f\n", norm2);
    printf("nº de ciclos:   %lf\n",   cycles);

    guardarCSV("resultados_v4.csv", n, iteraciones, norm2, cycles);

    free(a);
    free(b);
    free(x);
    free(x_new);
    free(inv_diag);

    return 0;
}