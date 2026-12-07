/*
Apartado a):

&a[0] = 0x7fffffffdb90
&a[1] = 0x7fffffffdb94
&a[2] = 0x7fffffffdb98
&a[3] = 0x7fffffffdb9c

Apartado b): Por lo que se puede observar, los elementos del array tiene posiciones de memoria consecutivas y ordenadas, y como es lógico, 
cada elemento difiere del siguiente en 4 bytes, ya que hemos definido el array como un array de enteros, y cada entero tiene asociado 4 bytes de memoria.

*/

#include <stdio.h>
#include <stdlib.h>
#include "operaciones.h" 
int main(int argc, char *argv[]) {
    int a[4];  
    int i,c=0;
    double s;
    if (argc <5 ){
        for(i=0;i<4;i++){
            printf("Introduce los números del arreglo: ");
            scanf("%d", &a[i]); }
        
    } else {
        for(i=0;i<4;i++){
            a[i]=atoi(argv[i+1]);
        
    }
        
    }
    for(i=0;i<4;i++){
        if(a[i]>=0){
            s = psqrt(a[i]);
            printf("Raíz cuadrada(%d) = %f\n", a[i], s);
        }else{
            printf("Error raíz: el parámetro (%d) no es un entero positivo\n", c);
    }

}
return (EXIT_SUCCESS);
}