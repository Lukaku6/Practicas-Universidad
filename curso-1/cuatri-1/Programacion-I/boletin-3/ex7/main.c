/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 16 de noviembre de 2024, 19:53
 */
//mirar ej nuria porque este está con Memmove.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { //creamos estructura par almacenar el año de inicion, año de fin y el país, que son 4 caracteres.
    char pais[4];
    int inicio;
    int fin;
} Pais_Intervalo;

// Función para leer el encabezado del archivo CSV y extraer información relevante
Pais_Intervalo Leer_pais_intervalo(FILE *csv) {
    Pais_Intervalo todo;
    char cabeza[1024];

    if (fgets(cabeza, sizeof(cabeza), csv) != NULL) { // Leer la primera línea (encabezado)
        // Leer la primera fila real con los datos del país y el intervalo
        sscanf(cabeza, "\"%3s\",%d,%d", todo.pais, &todo.inicio, &todo.fin);
    } else {
        printf("Error leyendo la primera línea del archivo\n");
    }
    return todo;
}

// Función para procesar el archivo CSV y generar un archivo TXT
void xera_txt(FILE *csv) { 
    FILE *salida = fopen("AUT_jobs_2007_2016.txt", "w+");
    if (salida == NULL) {
        printf("No se pudo abrir el archivo de salida.\n");
        return;
    }

    char linea[1024];

    // Leer y escribir la primera línea (encabezado) en el archivo de salida
    if (fgets(linea, sizeof(linea), csv) != NULL) {
        // Procesar la primera línea (encabezado)
        for (char *p = linea; *p != '\0'; p++) {
            if (*p == ',') { 
                *p = ' '; // Reemplazar comas por espacios
            }
            if (*p == '"') {
                memmove(p, p + 1, strlen(p)); // Eliminar comillas
                p--; // Ajustar el puntero para no omitir el siguiente caracter
            }
        }
        fprintf(salida, "%s", linea);  // Escribir la línea modificada
    }

    // Procesar todas las líneas restantes del archivo CSV
    while (fgets(linea, sizeof(linea), csv) != NULL) {
        // Limpiar y formatear la línea
        for (char *p = linea; *p != '\0'; p++) {
            if (*p == ',') { 
                *p = ' '; // Reemplazar comas por espacios
            }
            if (*p == '"') {
                memmove(p, p + 1, strlen(p)); // Eliminar comillas
                p--; 
            }
        }

        // Verificar si la línea contiene datos válidos
        if (strlen(linea) > 1 && linea[0] != '\n') {
            fprintf(salida, "%s", linea);
        }
    }

    fclose(salida);
    printf("Archivo 'AUT_jobs_2007_2016.txt' generado exitosamente.\n");
}

int main(int argc, char** argv) {
    // Abrir el archivo CSV
    FILE *entrada = fopen("AUT_jobs_2007_2016.csv", "r");
    if (entrada == NULL) {
        printf("Error al abrir el archivo CSV.\n");
        return 1;
    }

    // Leer información inicial del país y rango de años
    Pais_Intervalo todo = Leer_pais_intervalo(entrada); //almaceno en la variable de tipo struct la info del archivo
    printf("País: %s\n", todo.pais);
    printf("Año de inicio: %d\n", todo.inicio);
    printf("Año de fin: %d\n", todo.fin);

    // Generar el archivo TXT a partir del CSV
    xera_txt(entrada);

    fclose(entrada);
    return 0;
}

//el programa de nuria en main() unicamente abre el archivo y llama a la funcion y hace fclose.
//xera_txt es una funcion que salta la primera linea y mientras las restantes lineas no tengan "Data from Database " ni "Last...", sino que tengan valores, pues las recorre
//al recorrerlas una por una, analiza cada elemento y si es una , o una " la sustituye y cada línea que modifica la escribe en un archivo txt.
//strstr busca una subcadena y si la encuentra posiciona un puntero a su primer elemento. Por tanto, en las condiciones del programa, si encuentra una subcadena coincidente, no se ejecuta (esta igualado a NULL)
//fputs sirve para escribir una cadena de caracteres en un archivo de salida estandar, pero no añade \n.

//diferencias entre fputs, fprintf y fwrite:
/*
 La función fputs se utiliza para escribir una cadena de caracteres en un archivo o en la salida estándar.
 * 
 Escribe datos en un archivo con formato específico (como printf en consola). (hay que especificar int, float y todo eso a través de %d,%f...)
 
 Escribe datos binarios (bloques de memoria) en un archivo.
 
 */