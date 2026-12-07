#include <stdio.h>
#include <stdlib.h>

// Definición de la estructura de un nodo
typedef int TELEMENTO;
typedef struct Nodo {
    TELEMENTO dato;
    struct Nodo* anterior;
} Nodo;

// Definición de la estructura de la pila
typedef Nodo* Pila;

// Función para inicializar la pila
void inicializarPila(Pila* pila) {
    *pila = NULL;
}

// Función para verificar si la pila está vacía
int esVacia(Pila pila) {
    return pila == NULL;
}

// Función para apilar (push)
void push(Pila* pila, TELEMENTO dato) {
    Nodo* nuevoNodo = (Nodo*)malloc(sizeof(Nodo));
    if (nuevoNodo == NULL) {
        printf("Error: No se pudo asignar memoria\n");
        return;
    }
    nuevoNodo->dato = dato;
    nuevoNodo->anterior = *pila;
    *pila = nuevoNodo;
}

// Función para desapilar (pop)
TELEMENTO pop(Pila* pila) {
    if (esVacia(*pila)) {
        printf("Error: La pila está vacía\n");
        return -1; // Valor de error
    }
    Nodo* temp = *pila;
    TELEMENTO dato = temp->dato;
    *pila = temp->anterior;
    free(temp);
    return dato;
}

// Función para obtener el elemento en la cima sin desapilar
TELEMENTO cima(Pila pila) {
    if (esVacia(pila)) {
        printf("Error: La pila está vacía\n");
        return -1; // Valor de error
    }
    return pila->dato;
}

// Función para liberar la memoria de la pila
// TODO: Implementar la función destruirPila, ha de ser tipo void

