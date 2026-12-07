/* Practica 1: Prueba de manejo de Arboles Binarios  */
#include <stdlib.h>
#include <stdio.h>

#include "abin.h"
#include "recorridos.h"
#include "funcionesArboles.h"

int main(int argc, char** argv) {

    abin Arbol, aux;

    //Creo el Arbol
    crear(&Arbol);
    printf("Arbol creado \n");

    //raiz y otros nodos
    insizq(&Arbol, 'J');
    insder(&Arbol, 'M');
    insizq(&Arbol, 'F');
    aux=der(Arbol);
    insizq(&aux,'K');
    insder(&aux,'W');
    aux=izq(Arbol);
    insder(&aux,'G');
    insizq(&aux,'D');
    aux=izq(izq(Arbol));
    insder(&aux,'E');
    insizq(&aux,'B');
    aux=der(izq(Arbol));
    insder(&aux,'H');



    //altura
    printf("\nAltura de arbol %d\n", AlturaArbol(Arbol));

    // Mostramos los elementos del arbol con pila InOrden:

    printf("\nInorden no recursivo (usa pilas): \n"); inordenNR(Arbol);

    //eliminamos derecha F: con Ampliacion. La otra forma la dejé comentada


    aux=NULL;
    buscar(Arbol,'F',&aux);
    supder(&aux);
    printf("\nArbol derecha F eliminado\n");

    //alternativa anterior sin ampliacion la dejo comentada
/*
    aux = izq(Arbol);
    supder(&aux);
    printf("\nArbol derecha F eliminado\n");
*/




    //recorrido Indorden tras eliminacion.

    printf("\nInorden recursivo: \n");     inorden(Arbol);

    //altura de nuevo
    printf("\nAltura de arbol %d\n", AlturaArbol(Arbol));

    //numero nodos
    printf("\nNumero de nodos: %d\n", NumeroNodos(Arbol));

    // Liberamos memoria asociada al arbol:
    destruir(&Arbol);

    return (EXIT_SUCCESS);
}

/*


la unica forma que pare la recursividad es que cambie el valor de aux

llamada desde main (pq esta funcion iria en funcionesArboles.c) se escribiria buscar(A,'F',&aux) //previamente tendria 
que haber hecho aux=NULL


*/