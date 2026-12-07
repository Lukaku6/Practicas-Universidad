#include <stdlib.h>

//Implementacion TAD pila

//CONTENIDO DE CADA ELEMENTO DE LA PILA
//MODIFICAR: PARA LA PILA DE OPERADORES: char
//MODIFICAR: PARA LA PILA DE OPERANDOS: abin
typedef char tipoelemPilaOperador;
///////////////////////////////////////////////////////

//Definicion del tipo de datos pila
struct tipo_celda {
    tipoelemPilaOperador elemento;
    struct tipo_celda * sig;
};

typedef struct tipo_celda * pila;
/////////////////////////////////////////////////////////

void crearPilaOperador(pila *P) {
    *P = NULL;
}

void destruirPilaOperador(pila *P) {
    pila aux;
    aux = *P;
    while (aux != NULL) {
        aux = aux->sig;
        free(*P);
        *P = aux;
    }
}

unsigned esVaciaPilaOperador(pila P) {
    return P == NULL;
}

tipoelemPilaOperador topeOperador(pila P) {
    if (!esVaciaPilaOperador(P)) /*si pila no vacia*/
        return P->elemento;
}

void pushOperador(pila *P, tipoelemPilaOperador E) {
    pila aux;
    aux = (pila) malloc(sizeof (struct tipo_celda));
    aux->elemento = E;
    aux->sig = *P;
    *P = aux;
}

void popOperador(pila *P) {
    pila aux;
    if (!esVaciaPilaOperador(*P)) /*si pila no vacia*/ {
        aux = *P;
        *P = (*P)->sig;
        free(aux);
    }
}
