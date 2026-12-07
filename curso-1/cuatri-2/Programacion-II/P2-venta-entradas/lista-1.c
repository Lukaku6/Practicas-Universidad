#include <stdio.h>
#include <stdlib.h>
#include "clave.h"

///////////////////////////////////////////////////
#define TAM_MAX 255
typedef struct{
    char email[TAM_MAX];
    char nombre[TAM_MAX];
    char apellidos[TAM_MAX];
    int edad;
    clave clave; //cambio esto para no tener que definir la clave cifrada y el numero de cifrado por separado

    //pq en el P1 clave ya lo almacenaba así.

}TIPOELEMENTOLISTA;



typedef struct nodoLista {
    TIPOELEMENTOLISTA elemento;
    struct nodoLista *sig;
} STNODOLISTA;
typedef STNODOLISTA *TPOSICION;


typedef struct {
    TPOSICION inicio;
    int longitud;
    TPOSICION fin;
} STLISTA;
typedef STLISTA *TLISTA;


/**
 * Reserva memoria para una lista de datos con el tipo [TIPOELEMENTOLISTA].
 *
 * @param q puntero a la lista a crear.
 */


void crearLista(TLISTA *l) {
    *l = (TLISTA) malloc(sizeof(STLISTA));
    (*l)->inicio = (TPOSICION) malloc(sizeof(STNODOLISTA));
    (*l)->inicio->sig = NULL;
    (*l)->fin = (*l)->inicio;
    (*l)->longitud = 0;

//reservo memoria para los datos de cada individuo de la lista.

//dps reservo para el inicio porque el inicio
}

/**
 * Destruye (libera la memoria reservada) la lista [l] y todos los elementos que almacena.
 *
 * @param l puntero a la lista a destruir.
 */
void destruirLista(TLISTA *l) {
    (*l)->fin = (*l)->inicio;
    while ((*l)->fin != NULL) {
        (*l)->fin = (*l)->fin->sig;
        free((*l)->inicio);
        (*l)->inicio = (*l)->fin;
    }
    free(*l);
}

/**
 * Comprueba si la lista [l] esta vacia.
 *
 * @param l lista a comprobar si esta vacia.
 * @return 1 si la lista esta vacia, 0 en otro caso.
 */
int esListaVacia(TLISTA l) {
    return (l->longitud == 0);
}

/**
 * Recupera la primera posicion de la lista.
 *
 * @param l lista de la cual recuperar la primera posicion.
 * @return la primera posicion tipo [TPOSICION] de la lista [l].
 */
TPOSICION primeroLista(TLISTA l) {
    return l->inicio;
}

/**
 * Recupera la posicion del fin de la lista.
 *
 * @param l lista de la cual recuperar su final.
 * @return la posicion del fin tipo [TPOSICION] de la lista [l].
 */
TPOSICION finLista(TLISTA l) {
    return l->fin;
}

/**
 * Devuelve la posicion siguiente a [p] en la lista [l].
 *
 * @param l lista en la cual se va a buscar la siguiente posicion.
 * @param p posicion referencia para devolver la siguiente.
 * @return la posicion siguiente a [p].
 */
TPOSICION siguienteLista(TLISTA l, TPOSICION p) {
    return p->sig;
}

/**
 * Recupera el elemento almacenado en la posicion [p] pasada por argumento.
 *
 * @param l lista de la cual recuperar el elemento.
 * @param p posicion de la cual recuperar el elemento.
 * @param e puntero a la variable en la cual almacenar el elemento recuperado.
 */
void recuperarElementoLista(TLISTA l, TPOSICION p, TIPOELEMENTOLISTA *e){
    *e = p->sig->elemento;
}

/**
 * Consulta la longitud de la lista [l].
 *
 * @param l lista de la cual consultar la longitud.
 * @return entero con el valor de la longitud de la lista.
 */
int longitudLista(TLISTA l) {
    return l->longitud;
}

/**
 * Inserta el elemento [e] en la posicion siguiente a la posicion [p] de la lista [l].
 *
 * @param l puntero a la lista en la cual se va a insertar el elemento.
 * @param p posicion despues de la cual se insertara el elemento.
 * @param e elemento a insertar.
 */
void insertarElementoLista(TLISTA *l, TPOSICION p, TIPOELEMENTOLISTA e){
    TPOSICION q = p->sig; //primero guardo la posicion de memoria del siguiente a p
    p->sig = (STNODOLISTA *) malloc(sizeof(STNODOLISTA));  //creo memoria para el nuevo elemento que quiero crear
    p->sig->elemento = e; //almaceno en esa memoria los datos que me han dado
    p->sig->sig = q; //le digo que el siguiente del siguiente pasará a ser q, porque q era el siguiente de p al principio, es decir

//desplazo el elemento de despues de p para introducir uno entre medias de esos 2

    if (q == NULL) {
        (*l)->fin = p->sig;
    }
    (*l)->longitud++;
} //esto funciona correctamente porque en el malloc obtenemos una nueva direccion de memoria que ponemos a apuntar a p->sig
//no modificamos la posicion de memoria anterior que habia en p->sig.

/**
 * Suprime el elemento en posicion [p] de la lista [l].
 *
 * @param l puntero a la lista de la que se suprimira el elemento.
 * @param p posicion del elemento a suprimir.
 */
void suprimirElementoLista(TLISTA *l, TPOSICION p){
    TPOSICION q;

    q = p->sig;
    p->sig = q->sig;
    if (p->sig == NULL) {
        (*l)->fin = p;
    }
    free(q);
    (*l)->longitud--;
} //tambien muy logico, si lo dibujas lo ves, q se elimina y p->sig ya no puede apuntar a q, sino al siguiente de q, pq q se elimina

/**
 * Modifica el valor del elemento almacenado en la posicion [p] guardando el nuevo elemento [e].
 *
 * @param l puntero a la lista de la cual se va a modificar el elemento.
 * @param p posicion del valor que se va a modificar.
 * @param e nuevo valor a guardar en la posicion [p].
 */
void modificarElementoLista(TLISTA *l, TPOSICION p, TIPOELEMENTOLISTA e){
    p->sig->elemento = e; 
}
//pq modifica el siguiente en vez de el propio p? Por implementacion. La posicion x apunta a x-1 creo.