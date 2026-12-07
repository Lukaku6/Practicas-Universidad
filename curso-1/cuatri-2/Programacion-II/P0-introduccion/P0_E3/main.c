/*
 * PROGRAMA PARA CALCULAR LA RAÍZ CUADRADA Y EL MÁXIMO COMÚN DIVISOR DE DOS NÚMEROS ENTEROS
 * PEDIDOS AL USUARIO/A POR TECLADO.
 *
 * OBJETIVO: DEPURAR USANDO LAS HERRAMIENTAS DE VS CODE. 
 * EL PROGRAMA TIENE COMO MÍNIMO SEIS ERRORES. DOCUMENTAR LAS CORRECCIONES 
 * INTRODUCIDAS, PONIENDO UN COMENTARIO CON LA SENTENCIA INCORRECTA AL
 * LADO DE LA SENTENCIA CORREGIDA
 * 
 * PRUEBAS: USAR LOS SIGUIENTES CASOS PASANDOLOS TANTO COMO ARGUMENTOS COMO DEJANDO QUE EL PROGRAMA PIDA LOS VALORES
 * 10 2 (sqrt=3.162278, gcd=2)
 * 2 10 (sqrt=1.414214, gcd=2)
 * 49 7 (sqrt=7., gcd=7)
 * -5 1 (sqrt no existe por ser negativo, gcd=1)
 * -5 -3 (sqrt no existe por ser negativo, gcd=1)
 * 3 0  (sqrt=1.732051, gcd=3)
 * 0 10 (sqrt=0.000977, gcd=10) // La raíz cuadrada de 0 es 0, pero el método de Newton es un método estimado. Podéis comprobarlo jugando con el parámetro margen
 * 0 0 (sqrt=0.000977, gcd=0)
 */

/* a) Corregir los errores comentando la línea incorrecta y poniendo la incorrecta a continuación

 * b) Fija un breakpoint e inicia la ejecución en modo depuración ¿Qué sucede al ejecutar paso a paso
 *    (botón “Step into” [F11]) la sentencia donde se invoca la función sqrt()?
 * 
 *    RESPUESTA: Al presionar Step into tras llegar a la linea donde se invoca la funcion de cálculo de la raiz cuadrada, el vscode se redirecciona al archivo 
 *    sqrt.c, donde se nos muestra paso a paso el cálculo de la raiz, llevando a cabo las iteraciones necesarias. En la parte izquierda de la pantalla dejamos
 *    de ver los valores de las variables de main.c para ver las de sqrt.c.
 * 
 * c) Al llegar a la función sqrt(), utiliza el botón “STEP OVER” [F10]  en  lugar  del  botón  “Step into” [F11]
 *   ¿Qué  diferencias observas frente a la ejecución del apartado b?
 * 
 *   RESPUESTA: A diferencia del Step Into, con el Step Over el vscode no se redirecciona al programa sqrt.c, sino que ejecuta la funcion sin que podamos ver la
 *   ejecucion paso a paso, por lo que en la parte izquierda de la pantalla vemos directamente el valor de la variable s.
 * 
 * d) Repite la ejecución en modo depuración visualizando todas las variables. 
 *    Indica qué sucede con la ventana de variables cuando el flujo del programa continúa DENTRO de la función
 *    Justifica la información que aparece en la solapa "Call Stack"
 * 
 *    RESPUESTA: Al hacer step into y llegar a la linea de codigo que hace una llamada a una funcion, la pestaña de variables abre un apartado de variables
 *    locales, por lo que se empiezan a mostrar las variables de la funcion de la raiz cuadrada, obviando temporalmente (durante la ejecucion de la funcion psqrt)
 *    las variables del main.c. En cuanto al apartado de Call Stack, se especifica que se esta empleando memoria de pila por la llamada de la funcion psqrt,
 *    especificándose también el archivo en el que se encuentra dicha funcion. En el apartado de Call Stack se permite clickar en las dos funciones que se
 *    estan ejecutando, es decir main y psqrt y por tanto, podemos ver el valor de las variables locales de cada una de las funciones según en cual clickemos
 * 
 * */

#include <stdio.h>
#include <stdlib.h>
#include "operaciones.h"

int main(int argc, char** argv) {


    int a, b;
    double s;
    int g; //float g
    
    if (argc <3){ //if (argc == 0){
        printf("Introduce dos números enteros: ");
        scanf("%d %d",&a, &b); //scanf("%f%d", a, &b);
    } else {
        a = atoi(argv[1]); //a = argv[0];
        b = atoi(argv[2]); //b = argv[1];
    }
    
    if (a >= 0){ //if (a > 0){ 
        s = psqrt(a); //s = sqrt(a)
        printf("Raíz cuadrada(%d) = %f\n", a, s);
    }else{
        printf("Error raíz: el parámetro (%d) no es un entero positivo\n", a);
    }
        
    g = gcd(a, b);
    printf("Máximo común divisor(%d,%d)= %d\n",a,b,g); //printf("Máximo común divisor(%f,%d) = %f\n", a, b, g); 
    
    return (EXIT_SUCCESS);
}
