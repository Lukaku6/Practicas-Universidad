#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "grafo.h"

#define MAX_NODOS 100
#define INF 1e9 // Representa infinito para distancias

//FUNCIONES DEL PROGRAMA DE PRUEBA DE GRAFOS
//Opción a del menú, introducir un vertice en el grafo
void introducir_vertice(grafo *G);

//Opción b del menú, eliminar un vértice del grafo
void eliminar_vertice(grafo *G);

//Opción c del menú, crear una relación entre dos vértices
void nuevo_arco(grafo *G);

//Opción d del menú, eliminar una relación entre dos vértices
void eliminar_arco(grafo *G);

//Opción i del menú, imprimir el grafo
void imprimir_grafo(grafo G);

//Función para leer un archivo CSV y cargar los datos en el grafo
void leerCSV(const char *nombreArchivo, grafo *G);

//funcion para leer un archivo CSV y cargar los datos en el grafo
void escribirCSV(const char *nombreArchivoSalida, grafo *G);

//Funcion para calcular el camino mas corto en distancia e imprimirlo
void imprimirRutaCorta(grafo G);

//funcion para calcular el camino mas corto en tiempo e imprimirlo
void imprimirRutaRapida(grafo G);

//funcion para calcular el árbol de expansión mínima e imprimirlo. Es decir, como se conectarían todos los nodos con el coste mínimo.
void ArbolExpansionMinima(grafo G);

#endif	/* FUNCIONES_H */

