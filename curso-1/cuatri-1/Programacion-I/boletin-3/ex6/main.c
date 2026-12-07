/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 15 de noviembre de 2024, 16:27
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    char pais[4];
    int inicio;
    int fin;
} Pais_Intervalo;

Pais_Intervalo Leer_pais_intervalo(FILE *csv) {
    Pais_Intervalo todo;
    char cabeza[1024];

    if (fgets(cabeza, sizeof(cabeza), csv)!=NULL) { //Si se puede leer la primera linea, haz lo siguiente:

        //va anidado porque si no se puede leer la primera linea, no se va a poder leer la segunda tampoco
        
        fgets(todo.pais, sizeof(todo.pais),csv); //esta linea sola sin nada mas ya almacena el pais, que son los primeros 4 caracteres de la siguiente linea. No necesita nada mas
        
        //a partir de aqui empezamos a leer el año de inicio y fin, recordando que al no llevar sangría, estamos trabajando en el fgets de cabeza, es decir, en la primera línea.
        
        int contador = 0;
        char *fin = NULL;
        char *principio = strchr(cabeza, '"');
        while ((fin = strchr(principio,'"'))!=NULL) { //mientras la comilla en la que nos situamos tenga una comilla despues, el bucle se sigue ejecutando
            principio+=4;  //avanzamos posiciones para volver a asignar una comilla
            fin = strchr(principio, '"'); //el puntero debe actualizarse para que el bucle no sea infinito. Saltamos a la siguiente comilla
            
            if (fin!=NULL){  //cuando todavía haya comillas después, que se ejecute lo siguiente:

                if (contador==1) {  //Establecemos el primer elemento porque el contador solo aumentara cuando hayamos saltado el primer par de comillas
                    todo.inicio = atoi(principio);
                }
                else {
                    todo.fin = atoi(principio);  //establecemos el ultimo elemento porque sobreescribimos este elemento todas las veces que el bucle se ejecuta.
                    //se queda con el valor del bucle la ultima vez que contenia valores validos
                    
                }
                contador++;
                principio = fin + 1;

            }
        }
    }
    else {
        printf("Error leyendo la primera linea del archivo\n");
    }
    return todo;
}


int main(void) {
    FILE* entrada = fopen("AUT_jobs_2007_2016.csv", "r");
    if (entrada == NULL) {
        printf("Error ao abrir o arquivo");
        return 1;
    }
    Pais_Intervalo todo = Leer_pais_intervalo(entrada);
    printf("Pais: %s\n", todo.pais );
    printf("Ano de inicio: %d\n", todo.inicio);
    printf("Ano de fin: %d\n", todo.fin);
    fclose(entrada);
    return 0;
}

