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

// Para DOUBLE (8 bytes --> 8 elementos por línea de 64B) 
int calcularR(int D, int L) {
    if (D <= 8)
        return (L * 8) / D;
    else
        return L;
}

int calcularNA(int R, int D) {
    return (R - 1) * D + 1;
}

// Rellenar vector A con doubles aleatorios en el rango [1,2)
void rellenarVectorA(double* A, int nA) {
    for (int i = 0; i < nA; i++) {
        double e = 1.0 + (double)rand() / (RAND_MAX + 1.0);
        if (rand() & 1) e = -e;
        A[i] = e;
    }
}

// Reducción con acceso DIRECTO 
void reduccionSuma(double* A, double* resultado, int R, int D) {
    *resultado = 0.0;
    for (int i = 0; i < R; i++) {
        *resultado += A[i * D];
    }
}



//comprobación de que la memoria se ha asignado correctamente, si no es así se muestra un mensaje de error y se termina el programa
void comprobacionMemoria(double* A) {
    if (A == NULL) {
        printf("Error de memoria\n");
        exit(1);
    }
}

void reduccionDiezVeces(double* A, double* resultado, double S[10], int R, int D) {
    for (int i = 0; i < 10; i++) {
        reduccionSuma(A, resultado, R, D);
        S[i] = *resultado;
    }
}

void promedioS(double* promedio, double S[10]) {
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

void imprimirResultados(double promedio, double S[10],
                        double ciclos, double ciclosPorAcceso, int D, int L) {

    printf("Suma = [");
    for (int i = 0; i < 10; i++) {
        printf("%.6f", S[i]);
        if (i < 9) printf(", ");
    }
    printf("]\n");

    printf("Tiempo medio por acceso a A[i * D]: %.6f ciclos\n", ciclosPorAcceso);
    printf("D=%d, L=%d, %.6f ciclos\n", D, L, ciclos);
}

/* -------------------------------- MAIN -------------------------------- */

int main(int argc, char* argv[]) {

    int D, L, R, nA;
    double S[10], resultado;

    comprobarArgs(argc, argv, &D, &L);

    R = calcularR(D, L);
    nA = calcularNA(R, D);

    srand(time(NULL));

    /* Memoria alineada */
    int bytes = nA * sizeof(double);
    int bytesRedondeados = ((bytes + 63) / 64) * 64;

    double* A = aligned_alloc(64, bytesRedondeados);
    comprobacionMemoria(A);

    /* Inicialización */
    rellenarVectorA(A, nA);

    reduccionSuma(A, &resultado, R, D); // calentamiento

    /* Medición */
    start_counter();
    reduccionDiezVeces(A, &resultado, S, R, D);
    double ciclos = get_counter();
    double ciclosPorAcceso = ciclos / (10.0 * R);

    /* Promedio */
    double promedio;
    promedioS(&promedio, S);

    imprimirResultados(promedio, S, ciclos, ciclosPorAcceso, D, L);
    
    guardarCSV("resultadosDirecta.csv", D, L, R, ciclosPorAcceso);

    free(A);

    return 0;
}