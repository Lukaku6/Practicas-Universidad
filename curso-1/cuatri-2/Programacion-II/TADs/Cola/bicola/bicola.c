#include <stdlib.h>
#include <stdio.h>

#define TAM_MAX 255

// Estructura modificada para bicola
typedef struct{
    char email[TAM_MAX];
}TIPOELEMENTOCOLA;

typedef struct nodoCola {
    TIPOELEMENTOCOLA dato;
    struct nodoCola *sig;  // Puntero al siguiente nodo
    struct nodoCola *ant;  // Puntero al nodo anterior (para bicola)
} STNODOCOLA;

// Estructura para la bicola
typedef struct {
    STNODOCOLA *principio;  
    STNODOCOLA *final;        //tal y como esta definido principio y final son elementos de la bicola. Implementación supongo
} STBICOLA;
typedef STBICOLA *TBICOLA;

// Crear la bicola
void crearBicola(TBICOLA *q) {
    *q = (TBICOLA) malloc(sizeof(STBICOLA));
    (*q)->final = NULL;       
    (*q)->principio = NULL;              
}

// Verificar si la bicola está vacía
int esBicolaVacia(TBICOLA q) {
    return (q->final == NULL) && (q->principio == NULL);
}

// Consultar primer elemento
void consultarPrimerElementoBicola(TBICOLA q, TIPOELEMENTOCOLA *e) {
    if (esBicolaVacia(q)) {
        printf("\nERROR, la bicola no tiene elementos\n");
    } else {
        *e = (q->principio)->dato;
    }
}

// Consultar el último elemento
void consultarUltimoElementoBicola(TBICOLA q, TIPOELEMENTOCOLA *e) {
    if (esBicolaVacia(q)) {
        printf("\nERROR, la bicola no tiene elementos\n");
    } else {
        *e = (q->final)->dato;
    }
}

// Suprimir elemento al principio
void suprimirElementoPrincipio(TBICOLA *q) {
    STNODOCOLA *aux;

    if (esBicolaVacia(*q)) {
        printf("\nERROR, la bicola no tiene elementos\n");
    } else {
        aux = (*q)->principio;
        (*q)->principio = aux->sig;

        if ((*q)->principio != NULL) {
            (*q)->principio->ant = NULL;
        } else {
            (*q)->final = NULL;
        }

        free(aux);
    }
}

// Suprimir elemento al final
void suprimirElementoFinal(TBICOLA *q) {
    STNODOCOLA *aux;

    if (esBicolaVacia(*q)) {
        printf("\nERROR, la bicola no tiene elementos\n");
    } else {
        aux = (*q)->final;
        (*q)->final = aux->ant;

        if ((*q)->final != NULL) {
            (*q)->final->sig = NULL;
        } else {
            (*q)->principio = NULL;
        }

        free(aux);
    }
}

// Añadir elemento al final (como en la cola original)
void anadirElementoFinal(TBICOLA *q, TIPOELEMENTOCOLA e) {
    STNODOCOLA *aux;

    aux = (STNODOCOLA *)malloc(sizeof(STNODOCOLA));
    aux->dato = e;
    aux->sig = NULL; 
    aux->ant = (*q)->final;

    if (esBicolaVacia(*q)) {
        (*q)->principio = aux;
    } else {
        (*q)->final->sig = aux;
    }
    (*q)->final = aux;
}

// Añadir elemento al principio (nuevo para bicola)
void anadirElementoInicio(TBICOLA *q, TIPOELEMENTOCOLA e) {
    STNODOCOLA *aux;

    aux = (STNODOCOLA *)malloc(sizeof(STNODOCOLA));
    aux->dato = e;
    aux->sig = (*q)->principio;
    aux->ant = NULL;

    if (esBicolaVacia(*q)) {
        (*q)->final = aux;
    } else {
        (*q)->principio->ant = aux;
    }
    (*q)->principio = aux;
}

// Destruir toda la bicola
void destruirBicola(TBICOLA *q) {
    while (!esBicolaVacia(*q)) {
        suprimirElementoPrincipio(q);
    }
    free(*q);
}


