/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 4 de octubre de 2024, 15:47
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
/*
 * 
 */
int main(int argc, char** argv) {
    int x;
    double y;
    printf("Introduce un número enteiro para resolver a función a cachos.Lembra que deben ser entre -1 e 4:");
    scanf("%d",&x);
    if (x<-1 || x>4){
        printf("Valor non válido");
    }else if (x>=-1 && x<1){
            x=pow(x,2);
            printf("O resultado é: %d",x);
    }else if (x >= 1 && x < 2){
            x=(2*x)-1;
            printf("O resultado é: %d",x);
    }else{
            y = (double)x;
            y =(-2*(pow((y-2.5),2.0))+3.5);
            printf("O resultado é: %f",y);
       
}
}