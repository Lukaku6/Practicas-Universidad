#include <stdlib.h>
#include <string.h>
#include <stdio.h>
typedef char TELEMENTO;

typedef struct {
 TELEMENTO *datos; /*caracteres de la contraseña*/
 unsigned short tam; /*tamaño de la clave*/
 unsigned short cifrado; /*numero para el cifrado*/
}STCLAVE; /*definición del tipo de datos estructura*/
typedef STCLAVE *clave; /*puntero a estructura*/


//definimos estructura para almacenar la clave, la longitud, el cifrado y un puntero que apunte a la struct




void crear(clave *c, unsigned short longitud, unsigned short cifrado){


    unsigned short i;
    *c = (clave) malloc(sizeof(STCLAVE));

    (*c)->datos = (TELEMENTO *) malloc(longitud*sizeof(TELEMENTO));

    (*c)->tam = longitud;
    (*c)->cifrado = cifrado;
    for (i=0; i<longitud; i++)
    *((*c)->datos + i) = 'a';
}

/*
La funcion crear reserva memoria del tamaño de la struct pq necesitamos para una clave almacenar todos los campos de la struct
en datos se reserva memoria segun la longitud que tenga la clave. Siempre hay que conocer cuanto va a ocupar antes de crearla
LA clave en crear inicialmente solo la llena de letras 'a' pero no le asigna letras pq hay una funcion para eso
primero creamos la clave del tamaño indicado. Con otra funcion ya sobreescribiremos el contenido que queremos

PREGUNTAR!!!!

c es un doble puntero pq...

haciendo (*c) desferenciamos para poder almacenar como si fuese puntero simple. Si es puntero simple sería como especificarle el valor



*/





void asignar(clave *c, unsigned short posicion, TELEMENTO valor){

    *((*c)->datos + posicion) = valor + posicion*(*c)->cifrado;
    }

/*
Como se incluye en un bucle for, la posicion va variando y por eso sobreescribimos en orden

Importante saber que se escribe ya codificada con el cifrado

PREGUNTAR!!!

notacion de pq está escrita así la linea


*/



void liberar(clave *c){
    free((*c)->datos); //primero libero dato a dato para no hacer fuga de memoria
    free((*c));  //libero la memoria de la propia struct (no los datos, sino el tamaño y el cifrado)
    *c=NULL;     //pongo el puntero a apuntar a Null
}

/*
Esto lo hacemos asi pq hacemos los mallocs al reves de como los hicimos en la funcion crear

PREGUNTA!!!

pq es necesario el *c apuntando a null y pq con el asterisco? pq es doble puntero?

*/

unsigned short longitud(clave c)
{
    return c->tam;
}

//no tiene mucha ciencia

TELEMENTO recuperar(clave c, unsigned short posicion){
    return *(c->datos+posicion)-posicion*c->cifrado;

}

//descifro unicamente el de la posicion indicada, importante pq cuando asignamos, tmb lo haciamos por indice de posición

void imprimir(clave c, int modo){

    switch(modo){
    case 1:
        for(int i=0; i<longitud(c); i++) { 
            printf("%c", recuperar(c, i));
        }
        break;
    case 2:
        for(int i=0; i<longitud(c); i++) {
            printf("*");
        }
        break;
    case 3:
        srand(60);
        for(int i=0; i<longitud(c); i++) {
            if (rand()%2==0){
                printf("%c", recuperar(c, i));
            } else {
                printf("*");
            }
        }
        break;
}

}
//3 modalidades de impresión

//lo más importante seria hacer la de recuperar en bucle para imprimir la clave completa

//tmb importante lo de srand pq genera un numero aleatorio, que si es par, recupera el caracter, si no, imprime asterisco

//tiene que coincidir la semilla de srand de imprimir con la de compruebaclave


int compruebaclave(clave c, int modoOperacion){

    char cadena[100];
    
    unsigned short i;

    switch(modoOperacion){

        
        case 1:
        
          
            printf("Introduce la clave: ");
            scanf("%s", cadena);
            for (i=0; i<longitud(c); i++){ 
                  if (longitud(c) != strlen(cadena)){
                printf("Contraseña incorrecta\n");
                return 0;
            }else{//comprobacion caracter a caracter
                if (recuperar(c, i) != cadena[i]){
                    printf("Contraseña incorrecta\n");
                    return 0;
                }else{
                        printf("Contraseña correcta\n");
                        return 1;
                    }
                }
            }

            break;

        case 2:
        int numerochar=0;
            int arr[longitud(c)];
            imprimir(c,3);
            printf("\n");
            printf("escriba únicamente los caracteres ocultos: \n");
            scanf("%s",cadena);
            srand(60);

            for(i=0;i<longitud(c);i++){
                if (rand() % 2==0){
                    arr[i]=0;
                }else{
                    arr[i]=1;
                    numerochar++;
                }
            }
            for(i=0;i<longitud(c);i++){
                if (arr[i]==1 && recuperar(c,i)!= cadena[i]){
                printf("Contraseña incorrecta");   
                return 0;
                }else if (numerochar!=strlen(cadena)){
                    printf("Clave incorrecta");
                    return 0;
                }else{
                    printf("Clave correcta");
                }
                
            


            break;

        }
            
    }
    return -1;
}

/*
comprobamos caracter a caracter si longitudes coinciden en modalidad 1

en modalidad 2,creo un array de la longitud de la clave, y pongo cero si el numero rand es par
los ceros corresponden con letras visibles 

Era importante que coincidiese srand y rellamar a la funcion srand para resetear la semilla
pq en la propia funcion de comprobar clave llama a imprimir

Es lógico que coincidan los asteriscos porque si no, no funcionarían las funciones


*/




clave cadena2clave(char *cad, unsigned short cifrado){
    clave c;
    int i=0;
    unsigned short longitud_cad = strlen(cad);
    crear(&c,longitud_cad,cifrado);
    for (i=0;i<longitud(c);i++){    
        asignar(&c, i, cad[i]);
    }
  
    return c;

    }

//es necesario recuperar la clave completaç

void getContraseña(clave c, char *contrasena){
    int i;
    for(i=0;i<longitud(c);i++){
        contrasena[i] = recuperar(c,i);
    }
    contrasena[i]='\0';
}

int recuperaCifrado(clave c){
    return c->cifrado;
}



/*

se entiende todo bastante bien

PREGUNTA!!!


*/