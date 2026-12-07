/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 25 de octubre de 2024, 15:48
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
float mcd(int num1, int num2){
    int dividendo;
    int divisor;
    int resto;
    if (num1 > num2){
        dividendo=num1;
        divisor=num2;
        resto=dividendo%divisor;
        while ((resto)!= 0){
            resto=dividendo%divisor;
            dividendo=divisor;
            divisor=resto;
    }
    }else if (num2>num1){
        dividendo=num2;
        divisor=num1;
        while ((resto)!= 0){
            resto=dividendo%divisor;
            dividendo=divisor;
            divisor=resto;

        }
    }
    else if (num1==0 || num2 == 0){
        printf("Ninguno de los valores deben ser nulos");
    }else{
      printf("En este caso, ambos numeros introducidos son iguales, el maximo comun divisor de ambos es %d",num1); 
    }
    
    return divisor;
}


float v_medio(int num1, int num2)
{
 float media;

 media = (num1 + num2) / 2.0;
 return(media);
}
void main()
{
    
    int a,b,i,dividendo,divisor,resto,resultado2;
    float resultado;
    printf("Dame dous valores enteiros: \n");
    scanf("%d %d",&a,&b);
    resultado = v_medio(a, b);
    printf("Valor medio=%f \n",resultado);
    resultado2 = mcd(a, b);
    printf("Máximo común divisor=%d \n",resultado2);
    
    
    return (EXIT_SUCCESS);
}

