/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 4 de octubre de 2024, 16:22
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
/*
 * 
 */
int main(int argc, char** argv) {
    
    float suma=0.0;
    int i,n;
    n=100;
        for(i=0;i<=n;i++){
            suma=suma+(1.0/pow(2,i));
    }
    printf("%f",suma);
    
    
}



