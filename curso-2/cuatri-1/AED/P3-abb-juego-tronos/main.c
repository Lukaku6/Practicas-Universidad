#include <stdio.h>
#include <stdlib.h>
#include "lista.h"
#include "abb.h"
#include <string.h>
#include "juegodetronos.h"

TABB arbolGlobal = NULL;


int main(int argc, char const *argv[])
{

    crearAbb(&arbolGlobal);

    if(argc<3){
        printf("No se ha pasado por argumento ningún archivo, se iniciará el programa sin cargar datos previos.\n");
    }else{
        const char *nombreArchivo = argv[2];
        cargarArchivo(nombreArchivo, &arbolGlobal);
        printf("Archivo cargado con éxito.\n");
    }

    FILE *archivoSalida = fopen("salida.txt", "w");
    if (archivoSalida==NULL){
        printf("\nError al intentar crear el archivo de salida que guardará los datos que se realicen sobre el árbol.\n");
        exit(EXIT_FAILURE);
    }


    char seleccion;

    

    while(1){

        printf("Seleccione una opcion:\n");
        printf("a/A) Agregar personaje\n");
        printf("l/L) Listar personajes\n");
        printf("e/E) Eliminar personaje\n");
        printf("b/B) Buscar personaje\n");
        printf("t/T) Listar por Tipo de personaje\n");
        printf("m/M) Modificar personaje\n");
        printf("s/S) Salir\n");

        scanf(" %c",&seleccion);
        while(getchar()!='\n');

        switch (seleccion)
        {
        case 'a':case 'A':
            anhadirPersonaje(&arbolGlobal);
            break;
        
        case 'l':case 'L':
            printf("Impresion de los personajes almacenados hasta el momento:\n");
            listadoPersonajes(arbolGlobal);
            break;

        case 'e':case 'E':
            eliminarPersonaje(&arbolGlobal);
            break;

        case 's':case 'S':
            printf("Saliendo\n");
            preorden(arbolGlobal,archivoSalida);
            destruirAbb(&arbolGlobal);
            return 0;

        case 't':case 'T':
            printf("Listado por tipo de personaje:\n");
            char tipo[50]; // Cadena para almacenar el tipo de personaje introducido por el usuario

            printf("Introduce el tipo de personaje a listar (persona, gigante, lobo, dragon, criatura): ");
            scanf(" %[^\n]", tipo);


            listarPorTipo(arbolGlobal,tipo);
            break;

        case 'b':case 'B':
            printf("Busqueda de personaje:\n");
            buscarPersonaje(arbolGlobal);
            
            break;

        case 'm':case 'M':
            printf("Modificar personaje:\n");
            modificarPersonaje(&arbolGlobal);

            break;

        default:
            printf("Opcion no valida\n");
            break;
        }
    }

    return 0;
    

    fclose(archivoSalida);
}
