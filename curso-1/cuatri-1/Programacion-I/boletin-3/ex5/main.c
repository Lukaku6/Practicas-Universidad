
/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 8 de noviembre de 2024, 17:56
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int max(int vector[],int tam){
    int maxi,i;
    maxi=vector[0];
    for(i=0;i<tam;i++){
        if (vector[i]>maxi){
            maxi=vector[i];
        }
     
    }
return maxi;
}

int min(int vector[],int tam){
    int mini,i;
    mini=vector[0];
    for(i=0;i<tam;i++){
        if (vector[i]< mini){
            mini=vector[i];
        }
    }
return mini;
}

float media(int vector[],int tam){
    int i;
    int suma;
    suma=0;
    for(i=0;i<tam;i++){
        suma+=vector[i];
    }
    
return (float)suma/(float)tam;
}

int main(int argc, char** argv) {
    FILE *fp1, *fp2;
    int num = 0;
    int i;
    int vector[15];
    int tam =0;
    
    // Abrimos el archivo de entrada en modo lectura
    fp1 = fopen("datos.txt", "r");
    if (fp1 == NULL) {
        printf("No se pudo abrir el archivo de entrada.\n");
        return 1;
    }

    // Leemos los enteros del archivo de entrada y los guardamos en esa posicion del vector asumiendo que el vector tiene 15 huecos pero solo tiene que llenar con valores hasta que se acaben de leer los del documento de entrada.
    while (fscanf(fp1,"%d",&vector[tam])==1){
       tam++; //leemos cada uno de los elementos del archivo ahora que ya sabemos que tamaño necesitamos para almacenarlo en un vector
       
    }
    if (tam==0){
        printf(" O arquivo está vacío");
    
    }
    // Cerramos el archivo de entrada
    fclose(fp1);
    
    int calculo_maximo = max(vector,tam);
    int calculo_minimo = min(vector,tam);
    float calculo_media = media(vector,tam);
    // Abrimos el archivo de salida en modo escritura
     fp2= fopen("datos_saida.txt", "w");
    if (fp2 == NULL) {
        printf("No se pudo abrir el archivo de salida.\n");
        return 1;
    }
    fprintf(fp2,"O máximo é: %d \n",calculo_maximo);
    fprintf(fp2,"O minimo é: %d \n",calculo_minimo);
    fprintf(fp2,"A media é: %f \n",calculo_media);
    
    fclose(fp2);

    printf("Los números se han leído y escrito correctamente.\n");

    return (EXIT_SUCCESS);
}