#include <stdlib.h>
#include <stdio.h>

#define TAM_MAX 255

// Estructura del elemento con prioridad
typedef struct {
    char email[TAM_MAX];
    int prioridad; // 1 = Alta, 2 = Media, 3 = Baja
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

// Estructura para la cola de prioridad con 3 niveles
typedef struct {
    TCOLA alta;
    TCOLA media;
    TCOLA baja;
} STCOLAPRIORIDAD;
typedef STCOLAPRIORIDAD *TCOLAPRIORIDAD;

// Crear una cola normal
void crearCola(TCOLA *q) {
    *q = (TCOLA) malloc(sizeof(STCOLA));
    (*q)->final = NULL;
    (*q)->principio = NULL;
}

// Verificar si la cola está vacía
int esColaVacia(TCOLA q) {
    return (q->final == NULL) && (q->principio == NULL);
}

// Añadir elemento a una cola específica
void anadirElementoCola(TCOLA *q, TIPOELEMENTOCOLA e) {
    STNODOCOLA *aux = (STNODOCOLA *)malloc(sizeof(STNODOCOLA));
    aux->dato = e;
    aux->sig = NULL;

    if (esColaVacia(*q)) {
        (*q)->principio = aux;
    } else {
        (*q)->final->sig = aux;
    }
    (*q)->final = aux;
}

// Extraer el primer elemento de una cola
int suprimirElementoCola(TCOLA *q, TIPOELEMENTOCOLA *e) {
    if (esColaVacia(*q)) {
        return 0; // No hay elementos
    }

    STNODOCOLA *aux = (*q)->principio;
    *e = aux->dato;

    (*q)->principio = aux->sig;
    if ((*q)->principio == NULL) {
        (*q)->final = NULL;
    }

    free(aux);
    return 1; // Elemento extraído con éxito
}

// Crear la cola de prioridad
void crearColaPrioridad(TCOLAPRIORIDAD *q) {
    *q = (TCOLAPRIORIDAD)malloc(sizeof(STCOLAPRIORIDAD));
    crearCola(&((*q)->alta));
    crearCola(&((*q)->media));
    crearCola(&((*q)->baja));
}

// Añadir un elemento con prioridad
void anadirElementoPrioridad(TCOLAPRIORIDAD *q, TIPOELEMENTOCOLA e){
        if (e.prioridad == 1) {
            anadirElementoCola(&((*q)->alta), e);
        } else if (e.prioridad == 2) {
            anadirElementoCola(&((*q)->media), e);
        } else {
            anadirElementoCola(&((*q)->baja), e);
        }
}


// Extraer el siguiente elemento según prioridad
int suprimirElementoPrioridad(TCOLAPRIORIDAD *q, TIPOELEMENTOCOLA *e) {
    if (suprimirElementoCola(&((*q)->alta), e)) return 1;
    if (suprimirElementoCola(&((*q)->media), e)) return 1;
    if (suprimirElementoCola(&((*q)->baja), e)) return 1;
    return 0; // No hay elementos
}

// Destruir una cola normal
void destruirCola(TCOLA *q) {
    TIPOELEMENTOCOLA e;
    while (suprimirElementoCola(q, &e));
    free(*q);
}

// Destruir la cola de prioridad
void destruirColaPrioridad(TCOLAPRIORIDAD *q) {
    destruirCola(&((*q)->alta));
    destruirCola(&((*q)->media));
    destruirCola(&((*q)->baja));
    free(*q);
}