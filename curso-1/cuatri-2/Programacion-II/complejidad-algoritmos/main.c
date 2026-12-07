#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void inicializaVectorRand2(int *v1, int tam) {
    for (int i = 0; i < tam; i++) {
        v1[i] = rand() % 10000;
    }
}

void inicializaVectorRand(int *v1, int tam) {
    for (int i = 0; i < tam; i++) {
        v1[i] = rand() % 100;
    }
}

void insertionSort(int array[], int size) {
    for (int step = 1; step < size; step++) {
        int key = array[step];
        int j = step - 1;
        while (j >= 0 && key < array[j]) {
            array[j + 1] = array[j];
            --j;
        }
        array[j + 1] = key;
    }
}

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int partition(int array[], int low, int high) {
    int pivot = array[high];
    int i = (low - 1);
    for (int j = low; j < high; j++) {
        if (array[j] <= pivot) {
            i++;
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[high]);
    return (i + 1);
}

void quickSort(int array[], int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

void buscarParesSuma(int *v, int tam, int sumaObjetivo) {
    int contador = 0;
    for (int i = 0; i < tam - 1; i++) {
        for (int j = i + 1; j < tam; j++) {
            if (v[i] + v[j] == sumaObjetivo) {
                printf("Par encontrado: (%d, %d)\n", v[i], v[j]);
                contador++;
            }
        }
    }
    printf("Total de pares que suman %d: %d\n", sumaObjetivo, contador);
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    clock_t inicio = -1, fin = -1;
    int opcion;

    printf("=========================== MENU ===========================\n");
    printf("1. Búsqueda de pares\n");
    printf("2. Quick Sort\n");
    printf("3. Inserción\n");
    printf("Opcion: ");
    scanf("%d", &opcion);

    int inicioTam, finTam, pasoTam;

    switch (opcion) {
        case 1: {
            int numPares;
            printf("Escriba el número que desea buscar por suma de pares en el vector: ");
            scanf("%d", &numPares);

            printf("Ingrese tamaño inicial del vector: ");
            scanf("%d", &inicioTam);
            printf("Ingrese tamaño final del vector: ");
            scanf("%d", &finTam);
            printf("Ingrese paso del vector: ");
            scanf("%d", &pasoTam);

            FILE *pares = fopen("tiemposPares.txt", "w");
            for (int tam = inicioTam; tam <= finTam; tam += pasoTam) {
                int *vector = malloc(tam * sizeof(int));
                inicializaVectorRand(vector, tam);
                printf("Vector de tamaño %d creado\n", tam);

                inicio = clock();
                buscarParesSuma(vector, tam, numPares);
                fin = clock();

                fprintf(pares, "%d\t%.4lf\n", tam, (fin - inicio) / (double)CLOCKS_PER_SEC);
                free(vector);
            }
            fclose(pares);
            printf("FIN\n");
            break;
        }
        case 2: {
            printf("Ingrese tamaño inicial del vector: ");
            scanf("%d", &inicioTam);
            printf("Ingrese tamaño final del vector: ");
            scanf("%d", &finTam);
            printf("Ingrese paso del vector: ");
            scanf("%d", &pasoTam);

            FILE *quick = fopen("tiemposQuick.txt", "w");
            for (int tam = inicioTam; tam <= finTam; tam += pasoTam) {
                int *vector = malloc(tam * sizeof(int));
                inicializaVectorRand2(vector, tam);
                printf("Vector de tamaño %d creado\n", tam);

                inicio = clock();
                quickSort(vector, 0, tam - 1);
                fin = clock();

                fprintf(quick, "%d\t%.4lf\n", tam, (fin - inicio) / (double)CLOCKS_PER_SEC);
                free(vector);
            }
            fclose(quick);
            printf("FIN\n");
            break;
        }
        case 3: {
            printf("Ingrese tamaño inicial del vector: ");
            scanf("%d", &inicioTam);
            printf("Ingrese tamaño final del vector: ");
            scanf("%d", &finTam);
            printf("Ingrese paso del vector: ");
            scanf("%d", &pasoTam);

            FILE *insert = fopen("tiemposInsertion.txt", "w");
            for (int tam = inicioTam; tam <= finTam; tam += pasoTam) {
                int *vector = malloc(tam * sizeof(int));
                inicializaVectorRand(vector, tam);
                printf("Vector de tamaño %d creado\n", tam);

                inicio = clock();
                insertionSort(vector, tam);
                fin = clock();

                fprintf(insert, "%d\t%.4lf\n", tam, (fin - inicio) / (double)CLOCKS_PER_SEC);
                free(vector);
            }
            fclose(insert);
            printf("FIN\n");
            break;
        }
        default:
            printf("Opción no válida\n");
            break;
    }

    return 0;
}
