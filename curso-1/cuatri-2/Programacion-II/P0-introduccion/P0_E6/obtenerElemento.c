#include "matriz.h"

float obtenerElemento(int fila, int columna, matriz *M) {
    int x;

    if (M != 0) {
        if ((fila < 0 || fila > M->filas) || (columna < 0 || columna > M->columnas)) {
            printf("Ese elemento no existe\n");
            return 0;
        }
         fila--; //porque los subindices empiezan en cero
        columna--; //porque los subindices empiezan en cero
        x = *((M->datos) + fila * M->columnas + columna);
        return x;
    } else{ //importante el uso de llaves en el else para no depender de la sangria
        printf("La matriz no existe\n");
        return 0; //para evitar warnings con el makefile
    }
        
}

