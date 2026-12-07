/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 22 de noviembre de 2024, 15:39
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int main(int argc, char** argv) {
    int a =1;
    float b = 1.0;
    char c = 'd';
    int *d;
    d = &a;
    float *e;
    e = &b;
    char *f;
    f = &c;
    
    printf("%p \n %p \n %p \n",a,b,c); //imprimimos direcciones de memoria de cada una de esas variables EZ
    printf("-----------------------\n");
    printf("%d\n %f\n %c\n",a,b,c); //imprimimos los propios valores de las variables
    printf("-----------------------\n");
    printf("%p \n %p \n %p \n",a+1,b+1,c+1); //imprimimos las posiciones de memoria resultantes de sumar 1 a la posicion de memoria original
    printf("-----------------------\n");
    printf("%p \n %p \n %p \n",d,e,f);
    printf("-----------------------\n");
    printf("%p \n %p \n %p \n",d+1,e+1,f+1);
    printf("-----------------------\n");
    printf("%p \n %p \n %p \n",&a,&b,&c);
    printf("-----------------------\n");
    printf("%p \n %p \n %p \n",&d,&e,&f);
    printf("-----------------------\n");
    e=&a;
    d=&b;
    printf("%p \n %p \n",e,d);
    printf("%f \n %d \n",e,d);
    
    //Aclaración: printf intenta imprimir estos valores enteros o flotantes como si fueran direcciones de memoria
    //por eso luego probamos con &a,&b,&c
    
    
    /*  Lo que se imprime y mis comentarios a mayores:
0x1 malinterpretación de 1 como hexadecimal
 0x3ff0000000000000 malinterpretacion del float 1.0 como hexadecimal
 0x64 malinterpretacion de la 'd' como hexadecimal
----------------------- %p sin posicion de memoria
1
 1.000000
 d
-----------------------
0x2 malinterpretación de 2 como hexadecimal
 0x4000000000000000 malinterpretacion del float 2.0 como hexadecimal
 0x65 malinterpretacion de la 'e' como hexadecimal
-----------------------%p sin posicion de memoria y con +1
0x7ffffcc3c 
 0x7ffffcc38 
 0x7ffffcc37 
-----------------------%p usado correctamente con punteros
0x7ffffcc40   (avanza las posiciones de memoria correspondientes a un entero, 4 bytes, por eso va de 3c a 40)
 0x7ffffcc3c   (avanza las posiciones de memoria correspondientes a un flotante,4 bytes, por eso pasa de 38 a 3c)
 0x7ffffcc38    (avanza las posiciones de memoria correspondientes a un char, es decir, 1 byte)
-----------------------%p usado correctamente con punteros y con +1
0x7ffffcc3c 
 0x7ffffcc38 
 0x7ffffcc37 
-----------------------%p usado con posiciones de memoria y sin punteros correctamente
0x7ffffcc28 
 0x7ffffcc20 
 0x7ffffcc18 
-----------------------  %p usando las posiciones de memoria de los propios punteros en vez de a donde apuntan.
0x7ffffcc3c 
0x7ffffcc38
     
     
     
     */
//si imprimimos un puntero de tipo entero y le asignamos la posicion de memoria de un float, imprime la misma posicion de memoria que cuando usamos el puntero entero
//si imprimimos un puntero de tipo float y le asignamos la posicion de memoria de un entero, imprime la misma posicion de memoria que cuando usamos el puntero float
   // Según yo no deberfian cambiar pq aunque los tipos no sean compatibles, las posiciones a las que apuntan se conservan
    
    //En cambio, los valores de punteros float con valores int y punteros int con valores float si que varían. Los float a int indefinido y los int a float 0.0000
    
//no es posible conocer el tipo de dato de la variable a través de la direccion de memoria devuelta por %p. Sumandole uno solo podemos descartar los que no sean por el nº bytes 
    return (EXIT_SUCCESS);
}

