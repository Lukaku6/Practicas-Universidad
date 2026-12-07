#include <stdio.h>
#include <stdlib.h>

typedef int TELEMENTO;
typedef struct Nodo {
    TELEMENTO dato;          //defino nodo que guarda el numero de la pila y un puntero a otro nodo. Enlazada
    struct Nodo* anterior;
} Nodo;

typedef Nodo* Pila;

void inicializarPila(Pila* pila) {
    *pila = NULL;
}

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
    nuevoNodo->anterior = *pila; //como se introduce en la cima, ponemos como elemento anteriorr toda la pila 
                                    //que teniamos hasta el momento. Además, pila es puntero al elemento de la cima, con lo cual,hemos puesto de anterior al elemento que era antes la cima
    *pila = nuevoNodo;              //el puntero pila apunta a la cima
}

TELEMENTO pop(Pila* pila) {
    if (esVacia(*pila)) {
        printf("Error: La pila está vacía\n");
        return -1; // Valor de error
    }
    Nodo* temp = *pila;             //en temp guardamos la dirección de memoria de la cima. No reservamos memoria pq temp no almacena nada, solo apunta a un nodo. Esta definido como tal. Puntero a nodo
    TELEMENTO dato = temp->dato;    //en dato guardamos el dato que tiene dentro temp
    *pila = temp->anterior;         //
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
void destruirPila(Pila* pila) {
    while (!esVacia(*pila)) {
        pop(pila);
    }
}
