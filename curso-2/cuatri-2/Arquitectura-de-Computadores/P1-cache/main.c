#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>
#include "counter.h"

/*
Para el experimento, se fijan 5 valores de D (potencias de 2).
Para cada D, se realizan 7 ejecuciones del programa, una por cada valor de L
(0.5·S1, 1.5·S1, 0.5·S2, 0.75·S2, 2·S2, 4·S2, 8·S2).
En cada ejecución se calcula el R necesario para que el número de líneas distintas
referenciadas sea aproximadamente L, y se mide el coste en ciclos por acceso.

Son 35 ejecuciones (7 ejecuciones por cada D y hay 5 D's)
*/

/* -------------------------------------- FUNCIONES ----------------------------------------*/

// Función que simplemente comprueba que se pasen bien los argumentos para el experimento
void comprobarArgs(int argc, char* argv[], int* D, int* L) {
    if (argc < 3) {
        printf("Para ejecutar el programa escribe: ./ejecutable <D> <L>\n");
        exit(1);
    }

    *D = atoi(argv[1]);
    *L = atoi(argv[2]);
    
    if (*D <= 0 || *L <= 0) {
        printf("Los valores D y L deben ser mayores que 0\n");
        exit(1);
    }
}

// Función que calcula R basado en D y L según las especificaciones
int calcularR(int D, int L) {
    if (D <= 8) {
        return (L * 8) / D;
    } else {
        return L;
    }

//evidentemente, si el espaciado es mayor al numero de elementos q caben en una linea, entonces el numero de lineas distintas referenciadas es igual al numero de accesos, es decir, R = L
}

// Función que calcula nA (tamaño A en cuanto a numero de elementos)
int calcularNA(int R, int D) {
    return (R - 1) * D + 1;
}

/*
Función que coge el vector A y lo rellena con doubles aleatorios en el rango [1,2)
*/
void rellenarVectorA(double* A, int nA) {
    for (int i = 0; i < nA; i++) {
        double e = 1.0 + (double)rand() / (RAND_MAX + 1.0);
        if (rand() & 1) e = -e; //varia el signo segun si coincide con 1 el último bit del numero aleatorio generado
        A[i] = e;
    }
}

/*
Función que inicializa los valores de ind, que es un vector que luego se usa para acceder
a los elementos de A de forma indirecta de la forma A[ind[i]]
*/
void inicializarInd(int* ind, int R, int D) {
    for (int i = 0; i < R; i++) {
        ind[i] = i * D;
    }
}

// Función que va accediendo indirectamente a los valores de A con ind[i] como posición y
///La reducción es una operación que recorre elementos de un vector y los acumula en un solo resultado a medida que los va sumando.

void reduccionSuma(double* A, int* ind, double* resultado, int R) {
    *resultado = 0.0;
    for (int i = 0; i < R; i++) {
        *resultado += A[ind[i]];
    }
}

void comprobacionMemoria(double* A, int* ind) {
    if (A == NULL || ind == NULL) {
        printf("Error en la asignación de memoria (A o ind)\n");
        exit(1);
    }
}

// Función que realiza la misma reducción 10 veces seguidas y almacena cada resultado en una posición
// del vector S (de cuyos elementos se hace un promedio luego)
void reduccionDiezVeces(double* A, int* ind, double* resultado, double S[10], int R) {
    for (int i = 0; i < 10; i++) {
        reduccionSuma(A, ind, resultado, R);
        S[i] = *resultado;
    }
}

// Función que itera sobre los elementos del vector S y los va sumando y guardando en una variable,
// cuando ya tiene el total divide entre 10 para calcular el promedio

//Me acabo de dar cuenta de que es totalmente inutil en el programa pq no se utiliza, pero quitarlo ahora me jode el codigo. Asi que aqui se queda
void promedioS(double* promedio, double S[10]) {
    double total = 0.0;
    for (int i = 0; i < 10; i++) {
        total += S[i];
    }
    *promedio = total / 10;
}

// Función para guardar resultados en CSV
void guardarCSV(const char* filename, int D, int L, int R, double ciclosPorAcceso) {
    FILE* file = fopen(filename, "a");
    if (file == NULL) {
        printf("Error al abrir el archivo CSV\n");
        exit(1);
    }
    
    fprintf(file, "%d,%d,%d,%.6f\n", D, L, R, ciclosPorAcceso);
    fclose(file);
}

void imprimirResultados(double promedio, double S[10], double ciclos, double ciclosPorAcceso, int D, int L) {
    printf("Suma = [");
    for (int i = 0; i < 10; i++) {
        printf("%.6f", S[i]);
        if (i < 9) printf(", ");
    }
    printf("]\n");

    printf("Tiempo medio por acceso a A[ind[i]]: %.6f ciclos\n", ciclosPorAcceso);
    printf("D=%d, L=%d, %.6f ciclos\n", D, L, ciclos);
}

/* ---------------------------------------------------------------------------------------- */

int main(int argc, char* argv[]) {
    int D, L, R, nA;
    double S[10], resultado;

    comprobarArgs(argc, argv, &D, &L);
    
    // Calcular R basado en D y L
    R = calcularR(D, L);
    nA = calcularNA(R, D);

    // Para que los números aleatorios sean distintos cada vez que se ejecute el programa:
    srand(time(NULL));

    // ASIGNACIÓN Y COMPROBACIÓN DE MEMORIA --------------------
    int bytes = nA * sizeof(double); //el tamaño en bytes del vector claramente parece ser el numero de huecos del vector por el tamaño de cada hueco
    int bytesRedondeados = ((bytes + 63) / 64) * 64; //redondeamos el tamaño pedido a un multiplo de 64 porque el alineamiento es de 64 bytes

//no partimos de un multiplo de 64 tras la primera linea pq nA no tiene pq ser multiplo de 64.

    double* A = aligned_alloc(64, bytesRedondeados); //aqui reservamos finalmente el tamaño de A teniendo los dos factores previos en cuenta
    int* ind = malloc(R * sizeof(int));
    comprobacionMemoria(A, ind);
    // ---------------------------------------------------------

    // INICIALIZACIÓN DE VECTORES Y REDUCCIÓN DE CALENTAMIENTO
    inicializarInd(ind, R, D);
    rellenarVectorA(A, nA);
    reduccionSuma(A, ind, &resultado, R);
    // ---------------------------------------------------------

    // MEDICIÓN DE LAS 10 REDUCCIONES y CÁLCULO DE CICLOS/ACCESO
    start_counter();
    reduccionDiezVeces(A, ind, &resultado, S, R);
    double ciclos = get_counter();
    double ciclosPorAcceso = ciclos / (10.0 * R); //divido entre 10 pq mido los ciclos de las 10 reducciones

    //sin embargo, nosotros queremos conocer los ciclos por reduccion, no por accesos.

    // ---------------------------------------------------------

    // CÁLCULO DEL PROMEDIO DE S ------------------------------
    double promedio;
    promedioS(&promedio, S);
    // ---------------------------------------------------------

    imprimirResultados(promedio, S, ciclos, ciclosPorAcceso, D, L);

    // GUARDAR RESULTADOS EN CSV
    guardarCSV("resultados.csv", D, L, R, ciclosPorAcceso);

    free(A);
    free(ind);

    return 0;
}

//alguna aclaracion obvia es que, ind es de enteros siempre pq hay que almacenar enteros en el ya que es 1*D, 2*D etc.

//eso no influye en que A sea de doubles, pq los valores de A se rellenan en las posiciones que indican ind[i] pero con doubles