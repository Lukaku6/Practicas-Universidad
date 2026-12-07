#include <stdio.h>
#include <stdlib.h>

#define TAM_MAX 5  // Tamaño máximo del array

// Definimos la estructura de la cola
typedef struct {
    int datos[TAM_MAX];  // Array para almacenar los elementos
    int frente;  // Índice del primer elemento
    int final;   // Índice del último elemento
    int cantidad; // Número de elementos en la cola
} ColaCircular;

// Función para inicializar la cola
void inicializarCola(ColaCircular *q) {
    q->frente = 0;
    q->final = -1;
    q->cantidad = 0;
}

// Verifica si la cola está vacía
int esColaVacia(ColaCircular *q) {
    return (q->cantidad == 0);
}

// Verifica si la cola está llena
int esColaLlena(ColaCircular *q) {
    return (q->cantidad == TAM_MAX);
}

// Función para añadir un elemento a la cola
void anadirElementoCola(ColaCircular *q, int elemento) {
    if (esColaLlena(q)) {
        printf("Error: La cola está llena\n");
        return;
    }
    
    // Ajustamos el índice final de manera circular
    q->final = (q->final + 1) % TAM_MAX;
    q->datos[q->final] = elemento;
    q->cantidad++;
}

// Función para eliminar un elemento de la cola
void suprimirElementoCola(ColaCircular *q) {
    if (esColaVacia(q)) {
        printf("Error: La cola está vacía\n");
        return;
    }

    // Ajustamos el índice del frente de manera circular
    q->frente = (q->frente + 1) % TAM_MAX;
    q->cantidad--;
}

// Función para obtener el primer elemento sin eliminarlo
int consultarPrimerElemento(ColaCircular *q) {
    if (esColaVacia(q)) {
        printf("Error: La cola está vacía\n");
        return -1;
    }
    return q->datos[q->frente];
}

// Función para imprimir la cola
void imprimirCola(ColaCircular *q) {
    if (esColaVacia(q)) {
        printf("La cola está vacía\n");
        return;
    }

    printf("Cola Circular: ");
    for (int i = 0; i < q->cantidad; i++) {
        int index = (q->frente + i) % TAM_MAX;
        printf("%d ", q->datos[index]);
    }
    printf("\n");
}

// Función principal para probar la cola circular
int main() {
    ColaCircular cola;
    inicializarCola(&cola);

    anadirElementoCola(&cola, 10);
    anadirElementoCola(&cola, 20);
    anadirElementoCola(&cola, 30);
    anadirElementoCola(&cola, 40);
    anadirElementoCola(&cola, 50);

    imprimirCola(&cola);

    suprimirElementoCola(&cola);
    suprimirElementoCola(&cola);

    imprimirCola(&cola);

    anadirElementoCola(&cola, 60);
    anadirElementoCola(&cola, 70);

    imprimirCola(&cola);

    return 0;
}
