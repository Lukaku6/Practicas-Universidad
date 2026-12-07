/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 8 de noviembre de 2024, 16:55
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
void max(int lista[],int tam){
    int maxi,i;
    maxi=lista[0];
    for(i=0;i<tam;i++){
        if (lista[i]>maxi){
            maxi=lista[i];
        }
     
    }
printf("El máximo es: %d ",maxi);
}

void min(int lista[],int tam){
    int mini,i;
    mini=lista[0];
    for(i=0;i<tam;i++){
        if (lista[i]< mini){
            mini=lista[i];
        }
    
    }
printf("El mínimo es: %d ",mini);
}

void media(int lista[],float tam){
    int i;
    float suma;
    float medias;
    suma=0;
    for(i=0;i<tam+1;i++){
        suma+=lista[i];
    }
    medias=suma/tam;
    printf("La media es: %f ",medias);
}
int main(int argc, char** argv) {

    int n;
    int tam;//tamaño de la lista
    
    printf("Introduzca el número de elementos del vector que quiere crear: \n");
    scanf("%d",&tam);
    
    int lista[tam]; //lista original donde leemos los datos de un vector
    
    printf("Introduzca los números del vector: \n");
    for(n=0; n<tam ;n++){
        scanf("%d",&lista[n]);
    }
    max(lista,tam);
    min(lista,tam);
    media(lista,tam);
    
    
    
return (EXIT_SUCCESS); 
    }
