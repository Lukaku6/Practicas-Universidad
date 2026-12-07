#include <stdio.h>
#include <stdlib.h>

#define TAM_MAX 255

// Estructura del elemento de la cola con prioridad
typedef struct {
    char email[TAM_MAX];
    int prioridad; // 0 = baja, 1 = media, 2 = alta
} TIPOELEMENTOCOLA;

// Nodo de la cola
typedef struct nodoCola {
    TIPOELEMENTOCOLA dato;
    struct nodoCola *sig;
} STNODOCOLA;

// Estructura de la cola
typedef struct {
    STNODOCOLA *principio;
    STNODOCOLA *final;
} STCOLA;
typedef STCOLA *TCOLA;

// Función para crear la cola
void crearCola(TCOLA *q) {
    *q = (TCOLA) malloc(sizeof(STCOLA));
    (*q)->final = NULL;
    (*q)->principio = NULL;
}

// Verifica si la cola está vacía
int esColaVacia(TCOLA q) {
    return (q->principio == NULL);
}

// Inserta un elemento en la posición correcta según la prioridad
void anadirElementoCola(TCOLA *q, TIPOELEMENTOCOLA e) {
    STNODOCOLA *nuevo = (STNODOCOLA *) malloc(sizeof(STNODOCOLA));
    nuevo->dato = e;
    nuevo->sig = NULL;

    if (esColaVacia(*q)) {
        // Si la cola está vacía, el nuevo elemento es el primero y el último
        (*q)->principio = nuevo;
        (*q)->final = nuevo;
    } else {
        // Insertar en la posición correcta según la prioridad
        STNODOCOLA *actual = (*q)->principio;
        STNODOCOLA *anterior = NULL;

        while (actual != NULL && actual->dato.prioridad >= e.prioridad) {
            anterior = actual;
            actual = actual->sig;
        }

        if (anterior == NULL) {
            // Insertar al principio si tiene la prioridad más alta
            nuevo->sig = (*q)->principio;
            (*q)->principio = nuevo;
        } else {
            // Insertar en medio o al final
            anterior->sig = nuevo;
            nuevo->sig = actual;
            if (actual == NULL) {
                (*q)->final = nuevo; // Si es el último, actualizar final
            }
        }
    }
}

// Consulta el primer elemento sin eliminarlo
void consultarPrimerElementoCola(TCOLA q, TIPOELEMENTOCOLA *e) {
    if (esColaVacia(q)) {
        printf("\nERROR: La cola está vacía\n");
    } else {
        *e = q->principio->dato;
    }
}

// Elimina el primer elemento de la cola
void suprimirElementoCola(TCOLA *q) {
    if (esColaVacia(*q)) {
        printf("\nERROR: La cola está vacía\n");
        return;
    }

    STNODOCOLA *aux = (*q)->principio;
    (*q)->principio = aux->sig;

    if ((*q)->principio == NULL) {
        (*q)->final = NULL;
    }

    free(aux);
}

// Destruye la cola y libera la memoria
void destruirCola(TCOLA *q) {
    while (!esColaVacia(*q)) {
        suprimirElementoCola(q);
    }
    free(*q);
}

// Función para imprimir la cola
void imprimirCola(TCOLA q) {
    STNODOCOLA *actual = q->principio;
    printf("\nCola de Prioridad:\n");
    while (actual != NULL) {
        printf("Email: %s | Prioridad: %d\n", actual->dato.email, actual->dato.prioridad);
        actual = actual->sig;
    }
}

