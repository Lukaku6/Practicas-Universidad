/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 25 de octubre de 2024, 16:57
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */

int bis(int año){
    int x; 
    if (año%4==0 && año%100!=0 || año%400==0){
         x=1;

    }else{
         x=0;

     }
    return x;
    }

int main(int argc, char** argv) {

    int dia;
    int mes;
    int año;
    int i;
    int ordinal;

    ordinal = 0;
    printf("Escribe un dia ");
    scanf("%d",&dia);
    printf("Escribe un mes ");
    scanf("%d",&mes);
    printf("Escribe un año ");
    scanf("%d",&año);
    int meses []= {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (dia < 1 || dia > 31 || mes < 1 || mes >12){
        printf("Alguno de los valores introducidos no son validos.");
    }
    else if (dia > meses[mes]){
            printf("El dia que has indicado no existe en ese mes");
    }else{
        int bisiesto = bis(año);
        meses[2]+= bisiesto;
        for(i=1;i < mes;i++){
            ordinal += meses[i];
                           
            }
            ordinal=ordinal+dia;
        } printf("El ordinal es : %d",ordinal);
    return (EXIT_SUCCESS);
}
    


