/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 11 de octubre de 2024, 15:39
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * 
 */
int main(int argc, char** argv) { //tengo que definir bien el vector y la funcion len
    int nfilas1,ncols1,nfilas2,ncols2;
    int i,j,k; //dos variables por ser matrices en 2 dimensiones, la de filas y la de cols y una mas para el producto q requiere una más.
    char operacion;
    printf("Introduzca el número de filas de la primera matriz: \n");
    scanf("%d",&nfilas1);
    printf("Introduzca el número de columnas de la primera matriz \n");
    scanf("%d",&ncols1);
    printf("Introduzca el número de filas de la segunda matriz: \n");
    scanf("%d",&nfilas2);
    printf("Introduzca el número de columnas de la segunda matriz \n");
    scanf("%d",&ncols2);
   
    if (nfilas1>3 || ncols1 >3 || nfilas1 < 1 || ncols1 <1 || nfilas2>3 || ncols2 >3 || nfilas2 < 1 || ncols2 <1 ) {
        printf("El numero de filas o columnas introducido no es válido. \n");
    
    }
   else{
        printf("Introduzca + si quiere sumar las matrices y * si desea multiplicarlas:");
        scanf(" %c",&operacion);
        if (operacion != '+' && operacion != '*'){
            printf("Operacion no válida \n");
        }

        //introduzco los valores de cada uno de los elementos de ambas matrices tras haber comprobado que la dimension era válida.
        else{
            int a[nfilas1][ncols1];
            int b[nfilas2][ncols2];
            int c[nfilas1][ncols2];
            int s[nfilas1][ncols1]; //establezco la dimension de las matrices a y b. La de c no se como hacerlo bien.
            printf("Introduce los valores de la primera matriz: \n");
            for(i=1;i<=nfilas1;i++){
                for(j=1;j<=ncols1;j++){
                    printf(" A[%d][%d] = ",i,j);
                    scanf("%d",&a[i][j]);
                }
                


            }
            printf("Introduce los valores de la segunda matriz: \n");
            for(i=1;i<=nfilas2;i++){
                for(j=1;j<=ncols2;j++){
                    printf(" B[%d][%d] = ",i,j);
                    scanf("%d",&b[i][j]);
                }
                


            }
            //compruebo que las matrices sean operables en la multiplicacion.
            if (operacion == '*' && ncols1 != nfilas2){
                printf("Esta operacion no es posible porque la primera matriz no tiene el mismo numero de columnas que filas tiene la segunda matriz. \n"); 
            }
            //producto desarrollado aqui pq las matrices son validas
            else if (operacion == '*' && ncols1 == nfilas2){ 
                for (i = 1; i <= nfilas1; i++) { //selecciona fila de matriz 1
                    printf("\n");
                    for (j = 1; j <= ncols1; j++) {  // selecciona columna de matriz 2
                        c[i][j] = 0;
                        
                        for (k = 1; k <= nfilas2;k++) {  //itera cada elemento de la fila de M1 y cada elemento de la columna de M2. Es lo musmo poner nfilas2 q ncols1 pq valen lo mismo
                            c[i][j] += a[i][k] * b[k][j];  // el elemento 1 1 por ejemplo sera el i j porque con una sola vuelta del bucle anidado, i y j todavia valdrán 1. 
                           
                            //tan pronto itere los 3 elementos que hay en fila m1 y columna m2, estos se sumarán y quedaran almacenados en la correcta posición de C.
                    }
                    printf("%d", c[i][j]);    
                }
            }


            }
            //ojito con operador logico aqui porque tiene que expresarse bien detallada la intencion 
            else if (operacion == '+' && nfilas1!=nfilas2 || operacion != '+' && ncols1!=ncols2){

                printf("Esta operacion no es posible porque las matrices no tienen la misma dimension \n");
            }
            //suma desarrollada aqui pq las matrices son validas
            else if (operacion == '+' && nfilas1 == nfilas2 && ncols1 == ncols2){ //es asi pq tenemos que tener en cuenta que solo usamos i y j para ubicar el elemento tras cada iteracion 
                for (i = 1; i <= nfilas1; i++) {
                    printf("\n");
                    for (j = 1; j <= ncols1; j++) {
                        s[i][j] = a[i][j] + b[i][j];
                        printf ("%d ",s[i][j]);
            
                    }
                }
            }
        }
   }
        
    //me queda programar la suma de ambas matrices, el producto si es valido dentro del else
    return (EXIT_SUCCESS);
}

