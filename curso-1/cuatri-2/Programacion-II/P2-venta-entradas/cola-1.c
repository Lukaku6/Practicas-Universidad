#include <stdlib.h>
#include <stdio.h>

#define TAM_MAX 255

//modifico el tipo elemento que es el unico cambio que puedo hacer
typedef struct{
    char email[TAM_MAX];
}TIPOELEMENTOCOLA;


typedef struct nodoCola {
    TIPOELEMENTOCOLA dato; //direccion de memoria actual
    struct nodoCola *sig; //direccion de memoria del siguiente elemento
} STNODOCOLA;

/** Estructura para la cola **/
typedef struct {
    STNODOCOLA *principio; //apuntar al primer elemento
    STNODOCOLA *final;      //apuntar al ultimo elemento
} STCOLA;
typedef STCOLA *TCOLA;


/**
 * Reserva memoria para una cola de datos con el tipo [TIPOELEMENTOCOLA].
 *
 * @param q puntero a la cola a crear.
 */

void crearCola(TCOLA *q) {
    *q = (TCOLA) malloc(sizeof(STCOLA)); //reservo memoria para 

    (*q)->final = NULL;       //principio y final al mismo punto pq aun está vacía pq la acabamos de crear
    (*q)->principio = NULL;              
}

/**
 * Comprueba si la cola [q] esta vacia.
 *
 * @param q cola a comprobar si esta vacia.
 * @return 1 si la cola esta vacia, 0 si no.
 */
int esColaVacia(TCOLA q) {
    return (q->final == NULL) && (q->principio == NULL); //si el principio y el finall estan ambos a null, la lista esta vacía
}

/**
 * Consulta el primer elemento de la cola [q], de haberlo, y lo almacena en [e], sin eliminarlo de la cola.
 *
 * @param q cola de la cual extraer el primer elemento.
 * @param e variable donde almacenar el primer elemento de la cola.
 */


void consultarPrimerElementoCola(TCOLA q, TIPOELEMENTOCOLA *e) {
    if (esColaVacia(q)) {
        printf("\nERROR, la cola no tiene elementos\n");
    } else {
        *e = (q->principio)->dato; //esto creo que asume el elemento [0] lo guarda en elemento cola

        // es (q->principio)->dato porque (q->principio) apunta al primer nodo de la cola. Se puede acceder del 3º struct
        //al primero porque estan las structs enlazadas, STcola la más grande,general,básica
            }
}

/**
 * Destruye (libera la memoria reservada) del primer elemento de la cola.
 *
 * @param q cola de la cual destruir el primer elemento.
 */

void suprimirElementoCola(TCOLA *q) {
    STNODOCOLA *aux;

    if (esColaVacia(*q)) {
        printf("\nERROR, la cola no tiene elementos\n");
    } else {
        aux = (*q)->principio;
        (*q)->principio = aux->sig;
        if ((*q)->principio == NULL) {
            (*q)->final = NULL;
        }
        free(aux);
    }

//aux apunta al principio, el principio lo desplazo al siguiente de aux. puedo ahora liberar aux

//si el principio apunta a null, abremos vaciado la cola

}

/**
 * Anhade el elemento [e] a la cola [q].
 *
 * @param q cola a la cual anhadirle el elemento.
 * @param e elemento a anhadir.
 */
void anadirElementoCola(TCOLA *q, TIPOELEMENTOCOLA e) {
    STNODOCOLA *aux;

    aux = (STNODOCOLA *) malloc(sizeof(STNODOCOLA)); //reservo memoria para struct, ya que cada elemento 

    //requiere dato de email y puntero que apunta al siguiente

    aux->dato = e; //le añadimos el email a dato
    aux->sig = NULL;  

    if (esColaVacia(*q)) {
        (*q)->principio = aux;  //si la cola está vacía, el nuevo elemento es el primero
    } else {
        (*q)->final->sig = aux; //si la cola tiene elementos, el nuevo elemento se inserta al final
    }
    (*q)->final = aux; //ultimo elemento siempre es el mas nuevo
}

/**
 * Destruye (libera la memoria reservada) la cola [q] y todos los elementos que almacena.
 *
 * @param q cola a destruir.
 */
void destruirCola(TCOLA *q) {
    while (!esColaVacia(*q)) { //mientras que no esta vacia
        suprimirElementoCola(q); //elimino el primer elemento de la cola
    }
    free(*q); //libero la variable TCOLA
}
