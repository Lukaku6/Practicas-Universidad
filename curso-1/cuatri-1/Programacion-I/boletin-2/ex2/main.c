/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 4 de octubre de 2024, 16:13
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int main(int argc, char** argv) {
    int x;
    printf("Escribe un ano e revisará se é bisiesto ou non:");
    scanf("%d",&x);
    if (x%4==0 && x%100!=0 || x%400==0){
            printf("Ese ano é bisiesto");
    }
    else{
        printf("Ese ano non é bisiesto");}
   return (EXIT_SUCCESS);
}

