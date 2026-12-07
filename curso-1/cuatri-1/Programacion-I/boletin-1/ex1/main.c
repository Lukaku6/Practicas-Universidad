/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 27 de septiembre de 2024, 15:44
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int main(int argc, char** argv) 
{
    int num1,num2;
    int division,resto;
    printf("Introduza o primeiro número:");
    scanf("%d",&num1);
    printf("Introduza o segundo número:");
    scanf("%d",&num2);
    division = num1/num2;
    resto = num1%num2;
    printf("O resultado da división enteira é:%d\n",division);
    printf("O resto de dita división é:%d",resto);
    return (EXIT_SUCCESS);
}

