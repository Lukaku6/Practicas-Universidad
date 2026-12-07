/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 4 de octubre de 2024, 16:52
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int main(int argc, char** argv) {
    int m,i;
    double p,s=0;
    i=100;
    for (p=1;m<=i;m++){
        s=s+p;
        p=p*(1.0/2);
    }
    printf("%f",s);
    return (EXIT_SUCCESS);
}

