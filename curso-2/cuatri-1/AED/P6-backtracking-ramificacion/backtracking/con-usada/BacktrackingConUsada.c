#include <stdio.h>
#include "BacktrackingConUsada.h"

// Variables globales
int nodosVisitados = 0;
int pasosCriterio = 0;
int pasosGenerar = 0;
int pasosSolucion = 0;
int pasosMasHermanos = 0;
int pasosRetroceder = 0;

// Verifica el criterio usando el vector de usadas

//si la ciudad asignada (s[nivel]) no ha sido usada (usada[s[nivel]] == 1)
//y todavia quedan opciones validas (s[nivel] < n), delvolvemos true 
//Evidentemente, no es posible tomar mas decisiones de las que asignaciones hay para una misma ciudad.
//mientras sea menor, seguiremos teniendo opciones validas.
int Criterio(int nivel, int s[], int usada[]) {
    pasosCriterio++;
    return (s[nivel] < n && usada[s[nivel]] == 1);
}

// Verifica si la solución es válida

//ultimo nivel alcanzado y se cumple el criterio

int Solucion(int nivel, int s[], int usada[]) {
    pasosSolucion++;
    return (nivel == n - 1 && Criterio(nivel, s, usada));
}

// Generar el siguiente nodo usando el vector de usadas
void GenerarConUsadas(int *nivel, int s[], int *bact, int B[][n], int usada[n]) {
    pasosGenerar++;
    if (s[*nivel] != -1) {
        usada[s[*nivel]]--;
    }
    s[*nivel] = s[*nivel] + 1;
    if (s[*nivel] < n) {
        usada[s[*nivel]]++;
    }
    if (s[*nivel] == 0) {
        *bact = *bact + B[*nivel][s[*nivel]];
    } else {
        *bact = *bact + B[*nivel][s[*nivel]] - B[*nivel][s[*nivel] - 1];
    }

    for(int i = 0; i < (*nivel); i++){
        if(s[*nivel] == s[i]) return;
    }
    nodosVisitados++;//si cumple el criterio se cuenta como nodo visitado
}



// Verifica si hay más hermanos

//al ser arbol permutacional, en el ultimo nivel nunca va a haber mas hermanos
int masHermanos(int nivel, int s[]) {
    pasosMasHermanos++;
    return s[nivel] < n - 1;
}

// Retrocede en el árbol de decisiones usando vector de usadas
void Retroceder(int *nivel, int s[], int *bact, int B[][n], int usada[n]) {
    pasosRetroceder++;
    *bact = *bact - B[*nivel][s[*nivel]];
    usada[s[*nivel]]--;
    s[*nivel] = -1;
    *nivel = *nivel - 1;
}

// Imprime la solución encontrada
void imprimirSolucion(int voa, int soa[]) {
    printf("Usando vector de usadas\n");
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

// Algoritmo de Backtracking usando vector de usadas
void BacktrackingConUsadas(int sInicial[], int B[][n]) {
    int nivel = 0;
    int s[n];
    for (int i = 0; i < n; i++) s[i] = sInicial[i];

    nodosVisitados++;

    int usada[n];
    for (int i = 0; i < n; i++) usada[i] = 0;

    int voa = -1;
    int soa[n];
    for (int i = 0; i < n; i++) soa[i] = -1;

    int bact = 0;

    while (nivel != -1) {
        GenerarConUsadas(&nivel, s, &bact, B, usada);
        
        //comprobamos si es solución
        if (Solucion(nivel, s, usada) && (bact > voa)) {
            voa = bact;
            for (int i = 0; i < n; i++) soa[i] = s[i];
        }
        //comprobamos si se cumple el criterio
        if (Criterio(nivel, s, usada) && (nivel < n - 1)) {
            nivel++;
        }
        //si no hay más hermanos retrocedemos
        while (!masHermanos(nivel, s) && (nivel >= 0)) {
            Retroceder(&nivel, s, &bact, B, usada);
        }
    }

    imprimirSolucion(voa, soa);

}

/*
Generar: Intenta asignar un nuevo valor al nivel actual

Criterio: Verifica si la asignación es válida

Si es válida: Avanza al siguiente nivel

Si no es válida: Busca más hermanos o retrocede

Si es solución: Guarda la mejor encontrada

*/