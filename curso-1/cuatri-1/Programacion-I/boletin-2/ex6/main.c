/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 4 de octubre de 2024, 17:11
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
/*
 * 
 */
int main(int argc, char** argv) {
        float precision,rad,seno,termo,signo;
        int n;
        printf("Escribe o ángulo en radians sobre o que quere facer o seno: ");
        scanf("%f",&rad);
        printf("Escribe un número que indique a precisión do cálculo. Debe ser un numero maior a cero e menor a 1:  ");
        scanf("%f",&precision);
        seno=0.0;
        termo = rad;
        n = 1;
        if (precision <= 0.0 || precision > 1.0){

            printf("Valor de precisión incorrecto");
        }
        else{
            while(fabs(termo)>= precision){ //primero queremos establecer que el seno sea 0. A partir de la expresion eficiente del termo, conseguiremos el seno,
                //ya que a medida que itere, el termo irá cambiando. Esto solo seguirá mientras se cumpla la condicion del while.
                seno = seno + termo;
                n=n+2;
                termo = -1.0*rad*rad/(n*(n-1))* termo; //lo que falla es el *termo ya que termo no puede representar el termo anterior como dice el boletin porque no divide entre nada.
            }
            printf("O valor aproximado do seno pedido é: %f ",seno);
        }

    
    return (EXIT_SUCCESS);
}
