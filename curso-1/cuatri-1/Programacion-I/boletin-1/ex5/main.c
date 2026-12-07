/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 28 de septiembre de 2024, 16:23
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * 
 */
int main(int argc, char** argv) {
    char cadena[100];
    printf("Introduce una palabra o cadena de caracteres y obtendrás la longitud del mismo:");
    scanf("%s",cadena);
    printf("La longitud de la cadena es de: %d",strlen(cadena));
    return (EXIT_SUCCESS);
}

