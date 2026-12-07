/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 8 de noviembre de 2024, 15:45
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int main(int argc, char** argv) {
    int n,s;
    int tam;//tamaño de la lista
    
    printf("Introduzca el número de elementos del vector que quiere crear: \n");
    scanf("%d",&tam);
    
    int lista[tam]; //lista original donde leemos los datos de un vector
    int  prov=0;//variable provisional donde en cada bucle guardamos las permutaciones de dos numeros hasta que esté la lista ordenada
    
    printf("Introduzca los números del vector para que sea ordenado: \n");
    for(n=0; n<tam ;n++){
        scanf("%d",&lista[n]);
    }
    ordenar(lista,tam);
    printf("Os números ordenados son os seguintes:");
    for (s=0;s<tam;s++){
      printf("%d",lista[s]) ;
    }
    
    return 0;
}

void ordenar(int lista[],int tam){
int i,j,n,prov;
for (i=0; i<tam; i++){   //recorremos la lista tantas veces como cambios hagan falta. 
        
        //si hiciesemos un solo bucle nos ordenaria de dos a dos los numeros, no toda la lista globalmente
        
        
        for (j=0 ; j<tam - 1; j++){ //Mientras recorremos la lista cambiamos la posicion de los numeros si el siguiente es menor al anterior.
            
     //Es necesario que sea tamaño-1 porque no hay elemento siguiente al ultimo elemento.
            
            if (lista[j] > lista[j+1]){ //si el anterior es  mayor al siguiente
                    prov = lista[j];  // Creamos una lista auxiliar para guardar el orden en el que venía la lista original y la usamos para ir cambiando el valor anterior
                    //por el siguiente si el anterior es mayor al siguiente. Es el único metodo para permutar el orden de dos elementos de un vector entre sí.
                    lista[j] = lista[j+1];              
                    lista[j+1] = prov;
            }
        }
    }
}