#include<stdio.h>
#include <stdlib.h>
#include "clave.h"
#include <string.h>
int main(int argc, char** argv) {
    
    unsigned short length = argc - 2;                                    
    unsigned short bandera = 0;
    unsigned short cifrado = 0;

    clave clave1;
    unsigned short posicion;
    TELEMENTO valor;
    char opcion;
    int i=0;
    if (argc > 2) {
            length = argc - 2;
            cifrado = strtoul(argv[argc - 1], NULL, 10);
            crear(&clave1,length,cifrado);                //con ampersand clave le paso la direccion de memoria de clave
            for(i=0;i<length;i++){
                asignar(&clave1, i, argv[i+1][0]);
            }
            bandera=1;
        }



    do{
        printf("\n--------------------\n");
        printf("\na) Crea clave");
        printf("\nb) Liberar clave");
        printf("\nc) Longitud de la clave");
        printf("\nd) Imprimir clave");
        printf("\ne) Crear clave a partir de cadena de texto");
        printf("\nf) Comprobar contraseña");
        printf("\ng) Recuperar caracter");
        printf("\ns) Salir");
        printf("\n--------------------\n");
        printf("\nOpcion: ");
        scanf(" %c",&opcion);
        switch(opcion){
            case 'a':
            if (bandera==0){ //solo será necesario usar esto cuando introduzcamos por consola los elementos necesarios (si liberamos, podemos volver a crear con los elementos de terminal, si no, ignorar) 
                printf("Dime la longitud de la clave:\n");
                scanf("%hu",&length);
                printf("Dime el cifrado de la clave: \n");
                scanf("%hu",&cifrado);
                crear(&clave1,length,cifrado); //hasta aqui la genero solo con letras 'a', para luego llenarla con la función asignar. &clave1 pq clave1 es

                //puntero a estructura, por lo que con ampersant, guardo en la estructura lo que deseol, pq ampersant añade puntero y la funcion exige un dobrle puntero.
                
                for (posicion = 0; posicion < length; posicion++) {

                printf("Ingrese el caracter %hu: ", posicion + 1);
                scanf(" %c", &valor);
                asignar(&clave1, posicion, valor);

                    
                }        
        }else{
            printf("Ya hay una clave creada");
        }
                bandera =1;       //bandera=1 para cuando hay variable creada
                break;

            case 'b':
            if (bandera==1){
                liberar(&clave1);
                bandera=0;
                printf("Memoria liberada correctamente");

            }else{
                printf("No ha sido posible liberar memoria porque no hay una clave creada todavía");
            }
                break;

            case 'c':

            if (bandera==1){
                printf("%d",longitud(clave1));
            }else{
                printf("No es posible conocer la longitud porque no hay una clave creada todavía");

            }

                break;

            case 'd':
            if (bandera==1){
                printf("La clave puede ser impresa mostrando todos los caracteres (1), ocultando todos los caracteres (2), o ocultando algunos caracteres (3)");
                printf("Selecciona como quieres imprimir la clave: ");
                int oculto;
                scanf(" %d",&oculto);
                if (oculto < 1 || oculto > 3){
                    printf("Opcion seleccionada incorrecta");
                }else 
                    imprimir(clave1,oculto);
                
            }else{
                printf("No se puede imprimir la clave porque no hay clave creada todavía");
            }
            
                break;

            case 'e':
                char buff[100];
                int cifrado1;
                if(bandera==1){
                    printf("Ya hay una clave creada, libera la anterior antes de crear una nueva");

                }else{
                    printf("Introduzca la cadena:");
                    scanf("%s",buff);
                    printf("Introduzca el cifrado:");
                    scanf("%d",&cifrado1);
                    clave1 = cadena2clave(buff,cifrado1); 
                    bandera=1;
                }

                break;

            case 'f':
            if(bandera==0){
                printf("No puede comprobarse la clave porque no hay ninguna creada todavía");
            }else{
                printf("La contraseña puede comprobarse completa (1) o por partes (2) ");
                int comprobacion;
                scanf("%d",&comprobacion);
                if (comprobacion < 1 || comprobacion > 2){
                    printf("Opcion seleccionada incorrecta");

                }else{
                    compruebaclave(clave1,comprobacion);
                    
            }
            
            }

             break;   
            case 'g':
                if(bandera==1){
                    printf("Escriba la posicion del caracter que quiere recuperar: ");
                    scanf("%hd", &posicion);
                    if(posicion<1 || posicion > longitud(clave1)){
                        printf("Posición no válida");

                    }else{
                    printf("%c",recuperar(clave1,posicion-1));
                    }

                }else{
                    printf("No es posible recuperar ningún caracter de la clave porque no hay una clave creada todavía");
                }

                break;
            case 's':
                if(bandera==1){
                    liberar(&clave1);
                    printf("Salimos del programa\n");
                }else{
                printf("Salimos del programa\n");
                }
                break;
            default:
                printf("Opcion incorrecta\n");
        }
    }while (opcion!='s');
    return (EXIT_SUCCESS);
}


//hay poco que comentar en el main,la variable bandera nos indica cuando la clave está creada o no
//lo unico que hacemos es llamar a las funciones para que hagan lo que queremos
//creamos submenús dentro de algunos apartados porque son funciones con múltiples funcionalidades

//la entrada de datos por terminal no filtra que no se introduzca cifrado, pero no lo hago pq es un palo terrible
//la entrada de datos por terminal se da con >2 porque si no solo tendriamos nombre del ejecutable y un caracter
//necesitamos al menos 3 para incluir el cifrado


//PREGUNTAR LINEA 116 asignar clave

/*

EN LA TABLET SE RECOGE LA LOGICA DEL USO DE AMPERSANT; NADA O ASTERISCO;

*/