#include <stdio.h>
#include "Pila.h"
int main() {
    Pila pila;
    inicializarPila(&pila);
    
    push(&pila, 10);
    push(&pila, 20);
    push(&pila, 30);
    
    printf("Cima: %d\n", cima(pila)); // 30
    printf("Desapilado: %d\n", pop(&pila)); // 30
    printf("Desapilado: %d\n", pop(&pila)); // 20
    printf("Cima: %d\n", cima(pila)); // 10
    
    destruirPila(&pila);
    return 0;
}

// --- Ejercicio --- 
// Implementa una función para imprimir los elementos de la pila sin modificarla
// void imprimirPila(Pila pila);
















void imprimirPila(Pila pila){
    Pila aux;
    inicializarPila(&aux);
    // Desapilamos la primera pila y guardamos los datos en la segunda
    while(!esVacia(pila)){
        TELEMENTO dato = pop(&pila);
        printf("%d\n", dato);
        push(&aux, dato);
    }

    // Restauramos la pila original
    while(!esVacia(aux)){
        push(&pila, pop(&aux));
    }

    // Destruimos la pila auxiliar
    destruirPila(&aux);
}
