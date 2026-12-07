/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 13 de diciembre de 2024, 18:41
 */

/*
 * 
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estructura para dividir el nombre del archivo
typedef struct {
    char nombre_base[256];  // Parte del nombre antes del punto
    char extension[256];    // Parte después del punto, si existe
} Archivo;

// Función para separar el nombre del archivo y la extensión
void separar_nombre_extension(const char *nombre_archivo, Archivo *archivo) {
    const char *punto = strrchr(nombre_archivo, '.'); // Encuentra el último punto en el nombre del archivo

    if (punto == NULL) { // Si no hay un punto, no hay extensión
        strcpy(archivo->nombre_base, nombre_archivo);
        archivo->extension[0] = '\0'; // Deja la extensión vacía
    } else {
        size_t base_length = punto - nombre_archivo; // Calcula la longitud del nombre base
        strncpy(archivo->nombre_base, nombre_archivo, base_length); //copiamos en la structura el nombre introducido hasta donde está el puntero situado en el punto para quedarnos solo con el nombre base
        archivo->nombre_base[base_length] = '\0'; // Termina el string del nombre base

        strcpy(archivo->extension, punto + 1); // Copia la extensión sin el punto. Copia todo a partir del puntero pq señala al primner elemento despues del punto
    }
}

// Función para abrir y mostrar el contenido del archivo
void mostrar_contenido_archivo(const Archivo *archivo) {
    char nombre_completo[512];
    FILE *file = NULL;

    // Construye el nombre completo del archivo con extensión
    if (archivo->extension[0] != '\0') { //si el archivo tiene extension
        snprintf(nombre_completo, sizeof(nombre_completo), "%s.%s", archivo->nombre_base, archivo->extension);//escribimos en el array nombre_completo nombre_base.nombre_extension , es decir, el nombre del archivo completo
    } else { //en caso de que no tenga extension, copiar en Nombre_completo solo el nombre sin punto ni extension
        snprintf(nombre_completo, sizeof(nombre_completo), "%s",archivo->nombre_base);
    }

    // Intenta abrir el archivo con nombre completo (nombre + extensión)
    file = fopen(nombre_completo, "r"); //nombre completo es un archivo que contiene el nombre del archivo y si al leerse completo falla, pribamos a leerlo sin extension
    //si aun así, el archivo no se puede leer, error
    if (file == NULL) {
        // Si falla, intenta abrir el archivo solo con el nombre base
        snprintf(nombre_completo, sizeof(nombre_completo), "%s", archivo->nombre_base);
        file = fopen(nombre_completo, "r");

        if (file == NULL) {
            printf("No se pudo abrir el archivo: %s\n", archivo->nombre_base);

        }
    }

    printf("Contenido del archivo %s:\n", nombre_completo);

    // Lee y muestra el contenido del archivo línea por línea
    char linea[1024];
    while (fgets(linea, sizeof(linea), file)) {
        printf("%s", linea);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) { //si se pasan un numero de argumentos incorrecto en la terminal, que es ./programa.... y archivo.txt o lo que sea
        //por tanto, aun faltaría el nombre del archivo
        printf("Uso: %s <nombre_del_archivo>\n", argv[0]);
        return 1;
    }

    Archivo archivo; //llamamos a las funciones y habilitamos que se pueda introducir el nombre del archivo desde la terminal
    separar_nombre_extension(argv[1], &archivo);

    printf("Nombre base: %s\n", archivo.nombre_base);
    printf("Extensión: %s\n", archivo.extension[0] != '\0' ? archivo.extension : "(sin extensión)");

    mostrar_contenido_archivo(&archivo);

    return 0;
}
//strrchr busca el ultimo punto que aparece en el nombre del archivo
//ARGC es el numero de arguments y argv el array de puntero a los argumentos
//argv se usa para que el programa pueda recibir el nombre del archivo desde la linea de comandos