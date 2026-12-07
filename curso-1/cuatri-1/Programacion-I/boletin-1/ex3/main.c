/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 27 de septiembre de 2024, 17:27
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
/*
 * 
 */
int main(int argc, char** argv) {
    
    char letra;
    printf("Introduce una letra y la convertirá en mayúscula:%c",letra);
    scanf("%c",&letra);
    letra = toupper(letra);
    printf("Su letra mayúscula es: %c",letra);
    
    return (EXIT_SUCCESS);
}

