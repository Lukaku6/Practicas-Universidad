#include <stdlib.h>
#include "abin.h"
//Implementacion TAD pila

//CONTENIDO DE CADA ELEMENTO DE LA PILA
//MODIFICAR: PARA LA PILA DE OPERADORES: char
//MODIFICAR: PARA LA PILA DE OPERANDOS: abin
typedef abin tipoelemPilaOperando;
///////////////////////////////////////////////////////

//Definicion del tipo de datos pila
struct tipo_celda {
    tipoelemPilaOperando elemento;
    struct tipo_celda * sig;
};

typedef struct tipo_celda * pila;
/////////////////////////////////////////////////////////

void crearPilaOperando(pila *P) {
    *P = NULL;
}

void destruirPilaOperando(pila *P) {
    pila aux;
    aux = *P;
    while (aux != NULL) {
        aux = aux->sig;
        free(*P);
        *P = aux;
    }
}

unsigned esVaciaPilaOperando(pila P) {
    return P == NULL;
}

tipoelemPilaOperando topeOperando(pila P) {
    if (!esVaciaPilaOperando(P)) /*si pila no vacia*/
        return P->elemento;
}

void pushOperando(pila *P, tipoelemPilaOperando E) {
    pila aux;
    aux = (pila) malloc(sizeof (struct tipo_celda));
    aux->elemento = E;
    aux->sig = *P;
    *P = aux;
}

void popOperando(pila *P) {
    pila aux;
    if (!esVaciaPilaOperando(*P)) /*si pila no vacia*/ {
        aux = *P;
        *P = (*P)->sig;
        free(aux);
    }
}
