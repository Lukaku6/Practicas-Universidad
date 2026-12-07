/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 11 de octubre de 2024, 15:39
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int main(int argc, char** argv) {
   
   
    int elementos,i;
    printf("Introduce el número de elementos del vector: \n");
    scanf("%d",&elementos);
    int v[elementos];
    printf("Introduce los elementos del vector: \n");
    for(i=0;i<elementos;i++){
        scanf("%d",&v[i]);
    }
    int max= v[0];
    int min= v[0];
    int contadormin=0;
    int contadormax=1;
    for (i=0;i<elementos;i++){
        if (v[i]>max){
            max=v[i];
            contadormax=1;
        }else if (v[i] == max) {
            contadormax++;   }        
        if (v[i]<min){
                min=v[i];
                contadormin=1;
        }else if (v[i]==min){
            contadormin++;
        }
    }
printf("El maximo es %d y se repite %d veces.",max,contadormax);
printf("El minimo es %d y se repite %d veces.",min,contadormin);

        
        
  
    
    return (EXIT_SUCCESS);
}

