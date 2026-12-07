/*

Menú: 
--------------------------------------------------------------------------------------------------------------------------
opcion 1:  dar de alta a un usuario, lee: email, nombre, apellidos, edad y contraseña 

TODO LO LEE DE LA MISMA LINEA DESDE UN FICHERO O LO INTRODUCES PASO A PASO en el caso de que ./ejecutable no lleve nada despues

acepta solo a aquellos que son mayores de edad y cuyo email no está ya guardado(lista)

TAD clave solo se empleará para codificar la contraseña

--------------------------------------------------------------------------------------------------------------------------
opcion 2: dar de baja a un usuario, lee: su email -> si existe el email, lee contraseña

si la contraseña es correcta, da de baja y elimina todos los datos del usuario,si no, no da de baja
--------------------------------------------------------------------------------------------------------------------------
pequena funcionalidad***. Cerrar el programa no puede implicar que la Lista haya perdido todos sus datos. Por tanto, archivo .txt
guarda columnas de los usuarios de alta de la lista y elimina los que se den de baja, modificandose la lista y el .txt

El txt es distinto a cada cambio. Elimino el anterior cuando haya un cambio y escribo uno nuevo con el cambio hecho
impr
guarda por columnas: email, nombre, apellidos, edad y contraseña y esta última debe estar codificada (opcional)
--------------------------------------------------------------------------------------------------------------------------
opcion 3: solicitudes de entradas para un evento (cola)

Se solicita el email y la contraseña de cada usuario.
Si las credenciales son correctas, el usuario se añade a la cola.
El proceso finaliza cuando se introduce "0" en lugar de un email.
Un usuario puede aparecer varias veces en la cola (puede comprar múltiples entradas).

--------------------------------------------------------------------------------------------------------------------------
opcion 4:

Consulta de solicitudes en la cola:
Se muestra cuántos usuarios están actualmente en la cola virtual. numero

--------------------------------------------------------------------------------------------------------------------------
opcion 5:

Se solicita cuántas entradas se van a vender.
Se asignan las entradas en orden de llegada, eliminando a los usuarios de la cola conforme reciben su entrada.
Se pueden realizar varias rondas de venta.
--------------------------------------------------------------------------------------------------------------------------
opcion 6:

Se libera la memoria de las estructuras de datos.
Se guarda el listado de usuarios en un fichero antes de cerrar el programa


*/

#include <string.h>
#include<stdio.h>
#include <stdlib.h>
#include "cola-1.h"
#include "lista-1.h"
#include "clave.h"
#include <unistd.h>
#define MAX_TAM 150



void _strip_line (char *linea);           //esta es la función que aparece en el PDF para limpiar el fin de línea 



//Las de aquí abajo son las que he decidido crear por mi cuenta para no tener un main de 500 lineas

int emailEnUso(TLISTA l, char *mail); //funcion parecida a obtenerUsuarioDeEmail pero uno devuelve booleano y otro usuario

//verificamos que si el email está en uso, se pueda obtener usuario. esta funcion siempre antes de la otra

int emailValido (char *mail);

int comprobarContrasena(TIPOELEMENTOLISTA usuario, char *contrasena); ///////////////////////

void reescribirTXT(char *nombreFichero, TLISTA l);

TPOSICION buscarPosicionUsuario(TLISTA l, char *mail);

int anadirUsuario(TLISTA *lista);

TIPOELEMENTOLISTA obtenerUsuarioDeMail(TLISTA l, char* mail);

int numSolicitudesCola(TCOLA c);

void leerTXT(FILE *f, TLISTA *l); //////////////////////////////////////

void venderEntradas(TCOLA *c, int numEntradas);

void anadirSolicitudACola(TCOLA *c, char *mail); //mete a la cola

void recepcionSolicitudes(TCOLA *colaSolicitudes, TLISTA lista); //verifica si puede o no entrar a la cola

int darBajaUsuario(TLISTA *lista);

////////////////////////////////////////////////////////////////////

int main(int argc, char *argv[]){
    // Verificamos que se han pasado los argumentos correctos
    if (argc != 3){
        printf("Cantidad de argumentos no valida\n");
        printf("Ejemplo de uso: ./ejecutable -f FicheroUsuarios.txt\n");
        return -1;
    }


    int opt;
    char *nombreFichero;

//Leemos el nombre del fichero que queremos crear, que solo se lo podemos pasar desde terminal

    while ((opt = getopt(argc, argv, "f:")) != -1){ //obligatorio uso getopt 
        switch (opt){
            case 'f':
                nombreFichero = optarg; // he incluido la librería, ns pq marca error que en el compilador no sale
                break;
            default:
                printf("Opcion no valida");
                printf("\n");
                return -1;
        }
    }

//abro el archivo para que lea lo que haya dentro y la vuelva a cerrar

//en la primera ejecucion es obvio que estará vacía.

    FILE *ficheroUsuarios;
    ficheroUsuarios = fopen(nombreFichero, "rw");
    if (ficheroUsuarios == NULL){
        printf("Error al abrir el fichero de usuarios\n");
        return -1;
    }


    TLISTA lista = NULL;
    crearLista(&lista);
    leerTXT(ficheroUsuarios, &lista);
    fclose(ficheroUsuarios);


    int opcion;
    int bandera = 0; //nos guiará a la hora de conocer si se han hecho cambios en la lista de usuarios, para actualizar TXT
    TCOLA colaSolicitudes = NULL;
    int numEntradas;
    do{
        printf("=========================== MENU ===========================");
        printf("\n");
        printf("1. Dar de alta a un nuevo usuario ");
        printf("\n");
        printf("2. Eliminar un usuario ");
        printf("\n");
        printf("3. Iniciar recepción de solicitudes para evento ");
        printf("\n");
        printf("4. Ver numero de solicitudes en cola para evento ");
        printf("\n");
        printf("5. Vender entradas para evento ");
        printf("\n");
        printf("6. Salir ");
        printf("\n");
        printf("Opcion: ");
        scanf("%d", &opcion);
        switch (opcion){
            case 1:
                if (anadirUsuario(&lista)){ // 1 = añadido un usuario
                    printf("Usuario anadido\n");
                    bandera = 1;
                }
                break;
            case 2:
                if (darBajaUsuario(&lista)){
                    printf("Usuario eliminado\n");
                    bandera = 1;
                }
                break;
            case 3:
                if (colaSolicitudes == NULL){
                    crearCola(&colaSolicitudes);
                }
                recepcionSolicitudes(&colaSolicitudes, lista);
                break;
            case 4:
                printf("Numero de solicitudes para el evento: %d\n", numSolicitudesCola(colaSolicitudes));
                break;
            case 5:
                printf("Introduce el numero de entradas a vender: ");
                scanf("%d", &numEntradas);
                venderEntradas(&colaSolicitudes, numEntradas);
                break;
            case 6:
                printf("Saliendo del programa\n");
                break;
            default:
                printf("Opcion no valida\n");
                break;
        }


    }while (opcion != 6);

//lo ponemos fuera del bucle porque solo queremos modificar el TXT una vez, cuando se hayan hecho ya todos los cambios en el programa


    if (bandera){ //habrá que modificar el fichero solo si bandera está a 1.
        reescribirTXT(nombreFichero, lista);
    }

//si la lista no está vacía, libero la clave caracter a caracter antes de destruir la lista elemento a elemento

    if (lista != NULL){
        TPOSICION p = primeroLista(lista);
        TIPOELEMENTOLISTA e;
        while (p != finLista(lista)){
            recuperarElementoLista(lista, p, &e);
            liberar(&e.clave);
            p = siguienteLista(lista, p);
        }


        destruirLista(&lista); //destruyo finalmente la lista cuando elemento a elemento ya está vacía
    }

//destruyo la cola si no está vacía. No voy elemento a elemento porque en el propio cola-1.c lo hace elemento a elemento
    if (colaSolicitudes != NULL){
        destruirCola(&colaSolicitudes);
    }


    return 0;
}


void leerTXT(FILE *f, TLISTA *l){
    
//fscanf es inutil aqui porque los apellidos pueden ser separados por un espacio, y eso complica leer bien las líneas


    // Orden
    // email,apellidos,nombre,edad,clave_cifrada,num_cifrado

     
    TIPOELEMENTOLISTA e;
    char linea[4*MAX_TAM];
    int num_cifrado;
    char clave_cifrada[MAX_TAM];
    while (fgets(linea, MAX_TAM, f) != NULL){ // Leer el fichero con fgets linea a linea
        _strip_line(linea);                                 //quitarle el fin de linea guardado en "linea" con _strip_line
        char *token = strtok(linea, ","); //strtok lee cada elemento separado con "," como delimitador. Aqui busca desde el principio de la linea
        strncpy(e.email, token, MAX_TAM); 
        token = strtok(NULL, ",");
        strncpy(e.apellidos, token, MAX_TAM);
        token = strtok(NULL, ",");
        strncpy(e.nombre, token, MAX_TAM);
        token = strtok(NULL, ",");
        e.edad = atoi(token);
        token = strtok(NULL, ",");
        strncpy(clave_cifrada, token, MAX_TAM);
        token = strtok(NULL, ",");
        num_cifrado = atoi(token);
        e.clave = cadena2clave(clave_cifrada, num_cifrado);

    ///////////////////////////////////////////////////////////////////////////////////////////////////
        // Se podrian evitar los strncpy() igualando el token a la variable directamente pero asi
        // comprobamos que no se pase de espacio, aunque no seria necesario porque se asume que el 
        // archivo es correcto. De todas formas, asi tenemos una medida de seguridad adicional


        insertarElementoLista(l, finLista(*l), e); //inserto en el final de la lista el e que acabo de leer con todos sus correspondientes campos
    }


}


int anadirUsuario(TLISTA *lista){


    TIPOELEMENTOLISTA nuevoUsuario;

//añadiremos un usuario solo si el mail no esta repetido y edad > 18. Una vez comprobado, rellenaremos resto campos
    printf("Introduce el email: ");
    scanf("%s", nuevoUsuario.email);
    if (emailEnUso(*lista, nuevoUsuario.email)){
        printf("El email ya esta en uso\n");
        return 0;
    }
    if (emailValido(nuevoUsuario.email)==0){
        printf("El formato del email es inválido. Vuelva al menu para dar de alta a un usuario con un email válido\n");
        return 0;
    }

    printf("Introduce el nombre: ");
    scanf("%s", nuevoUsuario.nombre);
    getchar(); // Limpiar buffer


    printf("Introduce los apellidos separados por espacios: ");
    scanf("%[^\n]", nuevoUsuario.apellidos);


    printf("Introduce la edad: ");
    scanf("%d", &nuevoUsuario.edad);
    if (nuevoUsuario.edad < 18){
        printf("El usuario debe ser mayor de edad\n");
        return 0;
    }


    char contrasena[MAX_TAM];
    printf("Introduce la contrasena: ");
    getchar(); // Limpiar buffer
    scanf("%[^\n]", contrasena);


    int num_cifrado;
    printf("Introduce el numero de cifrado: ");
    scanf("%d", &num_cifrado);


    nuevoUsuario.clave = cadena2clave(contrasena, num_cifrado); //funcion clave.c aplicando el numero de cifrado. Si quiero guardar sin cifrar, cero.


    insertarElementoLista(lista, finLista(*lista), nuevoUsuario); //guardo el nuevo elemento con clave cifrada pero en verdad no debería.
    return 1;
}




void recepcionSolicitudes(TCOLA *colaSolicitudes, TLISTA lista){
    char email[MAX_TAM];
    char contrasena[MAX_TAM];
    TIPOELEMENTOLISTA usuario;

//no paramos de introducir usuarios en cola hasta que introduzcamos cero

    while (1){
        printf("Introduce el email del usuario que quiere comprar una entrada o 0 para volver al menú: ");
        scanf("%s", email);
        getchar(); //Limpia lo que queda en el buffer
        if (strcmp(email, "0") == 0){
            printf("Volviendo al menu principal\n");
            break;
        }


        
        if (!emailEnUso(lista, email)){
            printf("El usuario con email %s no existe\n", email);
        }
        else{
            printf("Introduce la contrasena del usuario con email %s: ", email);
            scanf("%[^\n]", contrasena);

//al usar antes emailEnUso, la verificacion de que no exista el email en obtenerUsuarioDeEmail para poner caracter de fin de caracter nunca va a pasar

            usuario = obtenerUsuarioDeMail(lista, email);
            if (!comprobarContrasena(usuario, contrasena)){
                printf("La contrasena no es correcta\n");
            }
            else{
                anadirSolicitudACola(colaSolicitudes, email);                
                printf("Solicitud de entradas recibida\n");
            }
        }
    }
}


void _strip_line (char *linea){
    linea [strcspn(linea, "\r\n")] = 0; //borramos caracter de fin de cadena tal cual viene en el PDF
}


int emailEnUso(TLISTA l, char *mail){
    TPOSICION p = primeroLista(l);
    TIPOELEMENTOLISTA e;
    int tamMaxEmail = strlen(mail); 

//yendo email por email,primero comparo longitudes. Si son iguales las longitudes, strncmp compara si son iguales el mandado a la funcion.1 si coincide, cero si no coincide
//si no coincide, salta al siguiente de la lista de mails, tanto si es longitud distinta como si son cadenas distintas de misma longitud

    while (p != finLista(l)){
        recuperarElementoLista(l, p, &e);
        if (tamMaxEmail != strlen(e.email)){
            p = siguienteLista(l, p);  //las longitudes tienen que ser igual para compararlas con strncmp
        }else if(strncmp(e.email, mail, tamMaxEmail) == 0){
            return 1;
        }else{
            p = siguienteLista(l, p);
        }
            
    }
    return 0;
}


TIPOELEMENTOLISTA obtenerUsuarioDeMail(TLISTA l, char* mail){//para obtener el struct del usuario especificado por la función
    TPOSICION p = primeroLista(l);
    TIPOELEMENTOLISTA e;
    while (p != finLista(l)){
        recuperarElementoLista(l, p, &e);
        if (strncmp(e.email, mail, 100) == 0){
            return e;
        }
        p = siguienteLista(l, p);
    }
    printf("Error, no se pudo obtener el usuario con el mail indicado\n");

//la funcion debe devolver un elemento de la lista. Si ninguno coincide con mail dado, le devuelvo un usuario vacío con mail con caracter fin de cadena

    TIPOELEMENTOLISTA usuarioVacio;
    usuarioVacio.email[0] = '\0';
    return usuarioVacio;
}

int darBajaUsuario(TLISTA *lista){



    char mail[MAX_TAM];
    printf("Introduce el mail del usuario a eliminar: ");
    scanf("%s", mail);
    getchar(); // Limpiar buffer


    if (!emailEnUso(*lista, mail)){
        printf("El mail no esta en uso\n");
        return 0;
    }
    TIPOELEMENTOLISTA usuario = obtenerUsuarioDeMail(*lista, mail);
    if (!compruebaclave(usuario.clave, 1)){
        printf("La contrasena no es correcta\n");
        return 0;
    }


    recuperarElementoLista(*lista, buscarPosicionUsuario(*lista, mail), &usuario);  //importante pq buscarPosicionusuario devuelve la posicion en la que lo ha encontrado si lo ha encontrado
    liberar(&usuario.clave); //libera la clave de ese usuario por un lado y lo suprimo de la lista por otro.

    //la funcion liberar es la del clave.c


    suprimirElementoLista(lista, buscarPosicionUsuario(*lista, mail));
    return 1;
}




TPOSICION buscarPosicionUsuario(TLISTA l, char *mail){

//tras haberme asegurado que el email existe, solo quiero saber la posición en la que está

    TPOSICION p = primeroLista(l);
    TIPOELEMENTOLISTA e;
    while (p != finLista(l)){
        recuperarElementoLista(l, p, &e);
        if (strncmp(e.email, mail, MAX_TAM) == 0){
            return p;
        }
        p = siguienteLista(l, p);
    }
    return NULL;
}


void venderEntradas(TCOLA *c, int numEntradas){
    int numEntradasOriginal = numEntradas;
    if (numEntradas <= 0){
        printf("El numero de entradas a vender debe ser mayor que 0\n");
        return;
    }


    if (c == NULL || esColaVacia(*c)){
        printf("La cola esta vacia, no se vendieron entradas\n");
        return;
    }


    while (numEntradas > 0 && !esColaVacia(*c)){
        suprimirElementoCola(c);
        numEntradas -= 1;
    }


    if (numEntradas > 0){
        printf("No se ha hecho sold out, se vendieron %d entradas\n", numEntradasOriginal - numEntradas);
    }
    else{
        printf("Se vendieron todas las entradas solicitadas\n");
    }
}



void anadirSolicitudACola(TCOLA *c, char *mail){

//meto a la cola el email de quien ha hecho la solicitud

    TIPOELEMENTOCOLA e;
    strncpy(e.email, mail, TAM_MAX);
    anadirElementoCola(c, e);
}

int emailValido(char *mail) {  //@ obligatorio, 3 char antes, 5 dps
    if (strchr(mail, '@') == NULL) {
        return 0;
    }

    char *token;
    char CopiaMail[MAX_TAM];
    strncpy(CopiaMail, mail, MAX_TAM);  
    CopiaMail[MAX_TAM - 1] = '\0';  // Asegurar terminación nula
    
    token = strtok(CopiaMail, "@");

    if (token == NULL || strlen(token) < 3) {
        return 0;  
    }

    token = strtok(NULL, "@");
    if (token == NULL || strlen(token) < 5) {
        return 0;  
    }

    return 1; 
}




int numSolicitudesCola(TCOLA c){ 
    int numSolicitudes = 0;
    TCOLA colaAux = NULL;
    crearCola(&colaAux);
    TIPOELEMENTOCOLA e;

//meto toda la cola en una cola auxiliar para conocer el nº elementos de la cola pero luego vuelvo a guardarlo en la cola original, pq libero la original en el programa
//por tanto, la auxiliar la libero ahora

    while (!esColaVacia(c)){
        consultarPrimerElementoCola(c, &e);
        numSolicitudes += 1;
        anadirElementoCola(&colaAux, e);
        suprimirElementoCola(&c);
    }


    while (!esColaVacia(colaAux)){
        consultarPrimerElementoCola(colaAux, &e);
        anadirElementoCola(&c, e);
        suprimirElementoCola(&colaAux);
    }
    destruirCola(&colaAux);
    return numSolicitudes;
}

/////////////////////////////////////////////////////////////////SI esta mal el txt, al leer se jode
void reescribirTXT(char *nombreFichero, TLISTA l){ 


    FILE* fichero = fopen(nombreFichero, "w");
    if (fichero == NULL){
        printf("Error al abrir el fichero de usuarios\n");
        return;
    }


    TPOSICION p = primeroLista(l);
    TIPOELEMENTOLISTA e;
    char claveCifrada[MAX_TAM];
    while (p != finLista(l)){
        recuperarElementoLista(l, p, &e);
        getContraseña(e.clave,claveCifrada);
        fprintf(fichero, "%s,%s,%s,%d,%s,%d\n", e.email, e.apellidos, e.nombre, e.edad, claveCifrada, recuperaCifrado(e.clave));
        p = siguienteLista(l, p);
    }


    fclose(fichero);
}

/////////////////////////////////////////////////////////////////////////////
int comprobarContrasena(TIPOELEMENTOLISTA usuario, char *contrasena){ 

    char claveUsuario[MAX_TAM];
    getContraseña(usuario.clave, claveUsuario);    
    if (strcmp(contrasena, claveUsuario) != 0){
        return 0;
    }
    return 1;
}



//revisar funcion de imprimir lista e imprimir cola


//revisar si se almacena en el TXT con clave cifrada o claveNormal

