/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 28 de septiembre de 2024, 16:09
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
 * 
 */
int main(int argc, char** argv) {
    float positivo,negativo;
    printf("Introduzca un número positivo: ");
    scanf("%f",&positivo);
    printf("Introduzca un número negativo: ");
    scanf("%f",&negativo);
    printf("El redondeo de sus numeros es %f y %f.\n", round(positivo),round(negativo));
    printf("El suelo de sus numeros es %f y %f. \n", floor(positivo),floor(negativo));
    printf("El techo de sus numeros es %f y %f.\n", ceil(positivo),ceil(negativo));
    return (EXIT_SUCCESS);
}

