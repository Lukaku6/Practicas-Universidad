/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 4 de octubre de 2024, 16:59
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int main(int argc, char** argv) {
    char palabra[25];
    int k = 0, i = 0, a = 0, e = 0, o = 0, u = 0;
    char letra;
    printf("Escriba una palabra y contará cuantas vocales de cada tipo hay:");
    scanf("%s",&palabra);
    while (palabra[k]!='\0'){
        letra=palabra[k];
        // la variable letra que antes ya definimos como char mantiene su propiedad de char al definirla como palabra[k]
        //palabra[k] es un char que solo se puede comparar con \0 cuandole ponemos comillas individuales porque si ponemos comillas dobles convierte a \0 en string.
        //lo mismo pasa con las letras de abajo. Tenemos que poner comilla individual porque definimos letra como caracter, por lo que los casos tienen que leer caracteres.
        switch (letra){
        
            case 'a': case 'A': a++; break;
            case 'e': case 'E': e++; break;
            case 'i': case 'I': i++; break;
            case 'o': case 'O': o++; break;
            case 'u': case 'U': u++; break;
            default:break; }
        k=k+1;
    }
    printf("Esta es la cantidad de vocales de cada tipo:\n");
    printf("A o a: %d\n",a);
    printf("E o e: %d\n",e);
    printf("I o i: %d\n",i);
    printf("O o o: %d\n",o);
    printf("U o u: %d\n",u);
    return (EXIT_SUCCESS);
}

