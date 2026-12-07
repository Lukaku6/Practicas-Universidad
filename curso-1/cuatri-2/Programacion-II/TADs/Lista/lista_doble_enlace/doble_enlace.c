#include <stdio.h>
#include <stdlib.h>
#include "clave.h"

#define TAM_MAX 255

typedef struct {
    char email[TAM_MAX];
    char nombre[TAM_MAX];
    char apellidos[TAM_MAX];
    int edad;
    clave clave;
} TIPOELEMENTOLISTA;

typedef struct nodoLista {
    TIPOELEMENTOLISTA elemento;
    struct nodoLista *sig;  // Next pointer
    struct nodoLista *ant;  // Previous pointer (new for doubly-linked)
} STNODOLISTA;
typedef STNODOLISTA *TPOSICION;

typedef struct {
    TPOSICION inicio;
    TPOSICION fin;
    int longitud;
} STLISTA;
typedef STLISTA *TLISTA;

// Creates an empty list
void crearLista(TLISTA *l) {
    *l = (TLISTA)malloc(sizeof(STLISTA));
    (*l)->inicio = NULL;
    (*l)->fin = NULL;
    (*l)->longitud = 0;
}

// Destroys the list and frees all memory
void destruirLista(TLISTA *l) {
    TPOSICION actual = (*l)->inicio;
    while (actual != NULL) {
        TPOSICION temp = actual;
        actual = actual->sig;
        // Free the clave if necessary (assuming clave has its own destructor)
        liberar(&(temp->elemento.clave));
        free(temp);
    }
    free(*l);
    *l = NULL;
}

// Checks if the list is empty
int esListaVacia(TLISTA l) {
    return (l->longitud == 0);
}

// Returns the first position in the list
TPOSICION primeroLista(TLISTA l) {
    return l->inicio;
}

// Returns the position after the last element
TPOSICION finLista(TLISTA l) {
    return NULL; // In doubly-linked list, fin is actual last node
}

// Returns the last element position
TPOSICION ultimoLista(TLISTA l) {
    return l->fin;
}

// Gets the next position
TPOSICION siguienteLista(TLISTA l, TPOSICION p) {
    if (p == NULL) return NULL;
    return p->sig;
}

// Gets the previous position (new for doubly-linked)
TPOSICION anteriorLista(TLISTA l, TPOSICION p) {
    if (p == NULL) return NULL;
    return p->ant;
}

// Retrieves the element at position p
void recuperarElementoLista(TLISTA l, TPOSICION p, TIPOELEMENTOLISTA *e) {
    if (p == NULL) return;
    *e = p->elemento;
}

// Returns the length of the list
int longitudLista(TLISTA l) {
    return l->longitud;
}

// Inserts an element after position p
void insertarElementoLista(TLISTA *l, TPOSICION p, TIPOELEMENTOLISTA e) {
    STNODOLISTA *nuevo = (STNODOLISTA *)malloc(sizeof(STNODOLISTA));
    nuevo->elemento = e;
    nuevo->sig = NULL;
    nuevo->ant = NULL;

    if (esListaVacia(*l)) {
        // First element in empty list
        (*l)->inicio = nuevo;
        (*l)->fin = nuevo;
    } else if (p == NULL) {
        // Insert at beginning
        nuevo->sig = (*l)->inicio;
        (*l)->inicio->ant = nuevo;
        (*l)->inicio = nuevo;
    } else {
        // Insert after p
        nuevo->sig = p->sig;
        nuevo->ant = p;
        if (p->sig != NULL) {
            p->sig->ant = nuevo;
        } else {
            (*l)->fin = nuevo; // Updating tail if inserting at end
        }
        p->sig = nuevo;
    }
    (*l)->longitud++;
}

// Deletes the element at position p
void suprimirElementoLista(TLISTA *l, TPOSICION p) {
    if (p == NULL || esListaVacia(*l)) return;

    // Update surrounding nodes' pointers
    if (p->ant != NULL) {
        p->ant->sig = p->sig;
    } else {
        (*l)->inicio = p->sig; // Was first element
    }

    if (p->sig != NULL) {
        p->sig->ant = p->ant;
    } else {
        (*l)->fin = p->ant; // Was last element
    }

    // Free memory
    liberar(&(p->elemento.clave));
    free(p);
    (*l)->longitud--;
}

// Modifies the element at position p
void modificarElementoLista(TLISTA *l, TPOSICION p, TIPOELEMENTOLISTA e) {
    if (p == NULL) return;
    
    // Free old clave if needed
    liberar(&(p->elemento.clave));
    
    // Assign new element
    p->elemento = e;
}

// Additional utility function for doubly-linked list
void insertarAntes(TLISTA *l, TPOSICION p, TIPOELEMENTOLISTA e) {
    if (p == NULL) {
        insertarElementoLista(l, (*l)->fin, e); // Insert at end
        return;
    }
    
    STNODOLISTA *nuevo = (STNODOLISTA *)malloc(sizeof(STNODOLISTA));
    nuevo->elemento = e;
    nuevo->sig = p;
    nuevo->ant = p->ant;
    
    if (p->ant != NULL) {
        p->ant->sig = nuevo;
    } else {
        (*l)->inicio = nuevo; // Inserting before first element
    }
    
    p->ant = nuevo;
    (*l)->longitud++;
}