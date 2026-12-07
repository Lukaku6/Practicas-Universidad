#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "abin.h"
#include "pilaOperandos.h"
#include "pilaOperadores.h"
//Devuelve la prioridad del operador dentro de la pila.
//Prioridad('(')=0
int prioridadDentro(char op) {
    int prior;
    switch (op) {
        case '^': prior = 3;
            break;
        case '*': case '/': prior = 2;
            break;
        case '+': case '-': prior = 1;
            break;
        case '(': prior = 0; //nunca va a entrar en la pila, provoca vaciado
            break;
    }
    return prior;
}

//Devuelve la prioridad del operador fuera de la pila.
//Prioridad('(')=4
int prioridadFuera(char op) {
    int prior;
    switch (op) {
        case '^': prior = 3;
            break;
        case '*': case '/': prior = 2;
            break;
        case '+': case '-': prior = 1;
            break;
        case '(': prior = 4; //para que SIEMPRE entre en la pila
            break;
    }
    return prior;
}

//Devuelve 1 si c es un operador: +, -, /, *, ^, ()
unsigned esOperador(char c) {
    unsigned ope;
    switch (c) {
        case '^': case '*': case '/': case '+': case '-': case '(':
            ope = 1;
            break;
        default:
            ope = 0;
    }
    return ope;
}

//Devuelve 1 si c es un operando: mayúsculas y minúsculas
//completar para caracteres 0 a 9
unsigned esOperando(char c) {
    if ((c >= 65 && c <= 90) || (c >= 97 && c <= 122) || (c >=49 && c <=57))
        return 1;
    else
        return 0;
}

//Recibe una cadena de caracteres y devuelve el arbol de expresion


abin arbolExpresion(char *expr_infija) {
    pilaOperando pabin;
    pilaOperador pchar;
    abin arbol_final;

    crearPilaOperando(&pabin);
    crearPilaOperador(&pchar);

    for (int i = 0; i < strlen(expr_infija); i++) {
        char c = expr_infija[i];

        // Caso 1: es un operando
        if (esOperando(c)) {
            abin aux_local;
            crear(&aux_local);
            insizq(&aux_local, c);      // da igual izq o der, será la raíz
            pushOperando(&pabin, aux_local);

        // Caso 2: es un operador
        } else if (esOperador(c)) {
            while (!esVaciaPilaOperador(pchar) &&
                   prioridadFuera(c) <= prioridadDentro(topeOperador(pchar))) {
                
                char caux = topeOperador(pchar);
                popOperador(&pchar);

                abin aux_local;
                crear(&aux_local);
                insizq(&aux_local, caux);   // raíz con el operador

                insArbolder(&aux_local, topeOperando(pabin)); // hijo derecho
                popOperando(&pabin);

                insArbolizq(&aux_local, topeOperando(pabin)); // hijo izquierdo
                popOperando(&pabin);

                pushOperando(&pabin, aux_local);
            }
            pushOperador(&pchar, c);

        // Caso 3: paréntesis derecho
        } else if (c == ')') {
            while (topeOperador(pchar) != '(') {
                char caux = topeOperador(pchar);
                popOperador(&pchar);

                abin aux_local;
                crear(&aux_local);
                insizq(&aux_local, caux);

                insArbolder(&aux_local, topeOperando(pabin));
                popOperando(&pabin);

                insArbolizq(&aux_local, topeOperando(pabin));
                popOperando(&pabin);

                pushOperando(&pabin, aux_local);
            }
            popOperador(&pchar); // eliminar el '('
        }
    }

    // Vaciar pila de operadores
    while (!esVaciaPilaOperador(pchar)) {
        char caux = topeOperador(pchar);
        popOperador(&pchar);

        abin aux_local;
        crear(&aux_local);
        insizq(&aux_local, caux);

        insArbolder(&aux_local, topeOperando(pabin));
        popOperando(&pabin);

        insArbolizq(&aux_local, topeOperando(pabin));
        popOperando(&pabin);

        pushOperando(&pabin, aux_local);
    }

    //liberamos la memoria de las pilas y guardamos el arbol antes de borrar la ultima pila

    destruirPilaOperador(&pchar);

    arbol_final = topeOperando(pabin);
    destruirPilaOperando(&pabin);

    return arbol_final;
}

