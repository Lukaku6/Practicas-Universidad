/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 5 de octubre de 2024, 13:15
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int main(int argc, char** argv) {
double s=0;
    double s2=1;
    int n=0;
    while (n<100){
        s=s+s2;
        s2=s2*(1.0/2);
        n++;
    
    }
    printf("%f\n",s);
    return (EXIT_SUCCESS);
}

