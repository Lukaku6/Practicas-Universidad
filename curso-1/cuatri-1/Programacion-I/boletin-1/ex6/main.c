/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 28 de septiembre de 2024, 16:53
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
 * 
 */
int main(int argc, char** argv) {
    
    char cadena[100];
    printf("Introduce una palabra, cadena de caracteres o frase y obtendrás la longitud del mismo:");
    fgets(cadena, sizeof(cadena), stdin);
    printf("La longitud de la frase es de: %d",strlen(cadena));
    
    return (EXIT_SUCCESS);
}

