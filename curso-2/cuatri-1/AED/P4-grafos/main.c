#include <stdio.h>
#include <stdlib.h>
#include "JdTMap.h"

/*
 * Programa que muestra el uso del TAD grafo de números enteros
 */


int main(int argc, char** argv) {
    //Grafo de números enteros
    grafo G; //grafo
    char opcion;

   
    //Creo el grafo
    crear_grafo(&G);


    if(argc < 3){
        printf("No se ha pasado el archivo de entrada, por lo que no se han cargado datos.\n");
    }else{
        const char *nombreArchivo = argv[2];
        leerCSV(nombreArchivo,&G);
    }


    do {
        printf("\n\na. Insertar nuevo vertice\n");
        printf("b. Eliminar vertice\n");
        printf("c. Crear arco\n");
        printf("d. Eliminar arco\n");
        printf("i. Imprimir grafo\n");
        printf("f. Calcular camino mas corto en distancia\n");
        printf("t. Calcular camino mas corto en tiempo\n");
        printf("p. Obtener árbol de expansión de coste mínimo\n");
        printf("s. Salir\n");

        printf("Opcion: ");
        scanf(" %c", &opcion); 

        switch (opcion) {
            case 'a':case'A':
                introducir_vertice(&G);
                break;
            case 'b':case 'B':
                eliminar_vertice(&G);
                break;
            case 'c': case 'C':
                nuevo_arco(&G);
                break;
            case 'd': case 'D':
                eliminar_arco(&G);
                break;
            case 'i': case 'I':
                imprimir_grafo(G);
                break;
            case 's': case 'S':
                opcion='s';
                const char *nombreArchivoSalida = "salida.csv";

                escribirCSV(nombreArchivoSalida,&G);
                
                break;
            case 'f': case 'F':
                imprimirRutaCorta(G);
                break;
            case 't': case 'T':
                imprimirRutaRapida(G);
                break;  
            case 'p': case 'P':
                ArbolExpansionMinima(G);
                break;
                
            default:
                printf("Opción equivocada\n");
        }
    } while (opcion != 's');

    //Al salir, liberamos la memoria del TAD, lo destruimos
    borrar_grafo(&G);

    return (EXIT_SUCCESS);
}

