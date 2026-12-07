#include <stdio.h>
#include "Backtracking.h"

// Variables globales
int nodosVisitados = 0;
int pasosCriterio = 0;
int pasosGenerar = 0;
int pasosSolucion = 0;
int pasosMasHermanos = 0;
int pasosRetroceder = 0;

// Verifica el criterio sin usar el vector de usadas (comprobando repeticiones con bucles)
int Criterio(int nivel, int s[]) {
    for (int i = 0; i < nivel; i++) {
        pasosCriterio++;
        if (s[nivel] == s[i]) return 0; //recorro todos para ver si esa fue asignada con anterioridad
    }
    return 1;
}

// Verifica si la solución es válida
int Solucion(int nivel, int s[]) {
    pasosSolucion++;
    return (nivel == n - 1 && Criterio(nivel, s));
}

// Generar el siguiente nodo sin usar el vector de usadas
void GenerarSinUsadas(int *nivel, int s[], int *bact, int B[][n]) {
    pasosGenerar++;
    s[*nivel] = s[*nivel] + 1;
    if (s[*nivel] == 0) {
        *bact = *bact + B[*nivel][s[*nivel]];
    } else {
        *bact = *bact + B[*nivel][s[*nivel]] - B[*nivel][s[*nivel] - 1];
    }

    for(int i=0; i< (*nivel); i++){ //recorro todos para saber si esa fue asignada con anterioridad
        if(s[*nivel]==s[i]) return;
    }
    nodosVisitados++;//si cumple el criterio se cuenta como nodo visitado
}


// Verifica si hay más hermanos
int masHermanos(int nivel, int s[]) {
    pasosMasHermanos++;
    return s[nivel] < n - 1;
}

// Retrocede en el árbol de decisiones sin usar vector de usadas
void Retroceder(int *nivel, int s[], int *bact, int B[][n]) {
    pasosRetroceder++;
    *bact = *bact - B[*nivel][s[*nivel]];
    s[*nivel] = -1;
    *nivel = *nivel - 1;
}

// Imprime la solución encontrada
void imprimirSolucion(int voa, int soa[]) {
    printf("Sin usar vector de usadas\n");
    printf("Tamaño del problema: %d\n", n);
    printf("Mejor beneficio: %d\n", voa);
    printf("Mejor solución: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", soa[i] + 1);
    }
    printf("\n");


    printf("Nº nodos visitados: %d\n", nodosVisitados);
    printf("Nº pasos Criterio: %d\n", pasosCriterio);
    printf("Nº pasos Generar: %d\n", pasosGenerar);
    printf("Nº pasos Solución: %d\n", pasosSolucion);
    printf("Nº pasos MasHermanos: %d\n", pasosMasHermanos);
    printf("Nº pasos Retroceder: %d\n", pasosRetroceder);
    printf("\n");
}

// Algoritmo de Backtracking sin usar vector de usadas
void BacktrackingSinUsadas(int sInicial[], int B[][n]) {
    int nivel = 0;
    int s[n];
    for (int i = 0; i < n; i++) s[i] = sInicial[i];

    nodosVisitados++;

    int voa = -1;
    int soa[n];
    for (int i = 0; i < n; i++) soa[i] = -1;

    int bact = 0;

    while (nivel != -1) {
        GenerarSinUsadas(&nivel, s, &bact, B);
        
        //comprobamos si es solución
        if (Solucion(nivel, s) && (bact > voa)) {
            voa = bact;
            for (int i = 0; i < n; i++) soa[i] = s[i];
        }
        //comprobamos si se cumple el criterio
        if (Criterio(nivel, s) && (nivel < n - 1)) {
            nivel++;
        }
        //si no hay más hermanos retrocedemos
        while (!masHermanos(nivel, s) && (nivel >= 0)) {
            Retroceder(&nivel, s, &bact, B);
        }
    }

    imprimirSolucion(voa, soa);
}
