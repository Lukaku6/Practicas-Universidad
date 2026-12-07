#include <stdlib.h>
#include <stdio.h>
#include "recorridos.h"
#include "abin.h"
#include "FuncionesExpresion.h"

int main(int argc, char** argv) {
    char expresion[30];
    printf("Introduce la expresion aritmetica infija:\n");
    scanf("%s", expresion);   

    // Creo el arbol de expresion
    abin arbol = arbolExpresion(expresion);


    //llamo a las funciones de recorridos para expresarlo en prefija y postfija

    printf("La expresion prefija correspondiente es: \n");
    preorden(arbol);

    printf("\nLa expresion postfija correspondiente es: \n");
    postorden(arbol);

    return 0;
}
