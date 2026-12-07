#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "counter.h"

/* -------------------------------- FUNCIONES -------------------------------- */

void comprobarArgs(int argc, char* argv[], int* D, int* L) {
    if (argc < 3) {
        printf("Uso: ./ejecutable <D> <L>\n");
        exit(1);
    }

    *D = atoi(argv[1]);
    *L = atoi(argv[2]);

    if (*D <= 0 || *L <= 0) {
        printf("D y L deben ser > 0\n");
        exit(1);
    }
}

/* Para INT (4 bytes --> 16 elementos por línea de 64 bytes) */
int calcularR(int D, int L) {
    if (D <= 16)
        return (L * 16) / D;
    else
        return L;
}

int calcularNA(int R, int D) {
    return (R - 1) * D + 1;
}

/* Rellenar vector A con enteros aleatorios */
void rellenarVectorA(int* A, int nA) {
    for (int i = 0; i < nA; i++) {
        int e = rand() % 100 + 1;
        if (rand() & 1) e = -e;
        A[i] = e;
    }
}

void inicializarInd(int* ind, int R, int D) {
    for (int i = 0; i < R; i++) {
        ind[i] = i * D;
    }
}

/* Reducción suma sobre INT */
void reduccionSuma(int* A, int* ind, long long* resultado, int R) {
    *resultado = 0;
    for (int i = 0; i < R; i++) {
        *resultado += A[ind[i]];
    }
}

void comprobacionMemoria(int* A, int* ind) {
    if (A == NULL || ind == NULL) {
        printf("Error de memoria\n");
        exit(1);
    }
}

void reduccionDiezVeces(int* A, int* ind, long long* resultado,
                        long long S[10], int R) {
    for (int i = 0; i < 10; i++) {
        reduccionSuma(A, ind, resultado, R);
        S[i] = *resultado;
    }
}

void promedioS(double* promedio, long long S[10]) {
    double total = 0;
    for (int i = 0; i < 10; i++)
        total += S[i];
    *promedio = total / 10.0;
}

void guardarCSV(const char* filename, int D, int L, int R, double ciclosPorAcceso) {
    FILE* file = fopen(filename, "a");
    if (file == NULL) {
        printf("Error al abrir el archivo CSV\n");
        exit(1);
    }
    
    fprintf(file, "%d,%d,%d,%.6f\n", D, L, R, ciclosPorAcceso);
    fclose(file);
}

void imprimirResultados(double promedio, long long S[10],
                        double ciclos, double ciclosPorAcceso, int D, int L) {

    printf("Suma = [");
    for (int i = 0; i < 10; i++) {
        printf("%lld", S[i]);
        if (i < 9) printf(", ");
    }
    printf("]\n");

    printf("Tiempo medio por acceso a A[ind[i]]: %.6f ciclos\n", ciclosPorAcceso);
    printf("D=%d, L=%d, %.6f ciclos\n", D, L, ciclos);
}

/* -------------------------------- MAIN -------------------------------- */

int main(int argc, char* argv[]) {

    int D, L, R, nA;
    long long S[10], resultado;

    comprobarArgs(argc, argv, &D, &L);

    R = calcularR(D, L);
    nA = calcularNA(R, D);

    srand(time(NULL));

    /* Memoria alineada */
    int bytes = nA * sizeof(int);
    int bytesRedondeados = ((bytes + 63) / 64) * 64;

    int* A = aligned_alloc(64, bytesRedondeados);
    int* ind = malloc(R * sizeof(int));

    comprobacionMemoria(A, ind);

    /* Inicialización */
    inicializarInd(ind, R, D);
    rellenarVectorA(A, nA);

    reduccionSuma(A, ind, &resultado, R); // calentamiento

    /* Medición */
    start_counter();
    reduccionDiezVeces(A, ind, &resultado, S, R);
    double ciclos = get_counter();
    double ciclosPorAcceso = ciclos / (10.0 * R);

    /* Promedio */
    double promedio;
    promedioS(&promedio, S);

    imprimirResultados(promedio, S, ciclos, ciclosPorAcceso, D, L);

    guardarCSV("resultadosInt.csv", D, L, R, ciclosPorAcceso);

    free(A);
    free(ind);

    return 0;
}