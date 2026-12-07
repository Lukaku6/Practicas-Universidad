#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <inttypes.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h> 
#include <sys/types.h>

int main(int argc, char const *argv[]){

    if (argc != 3){
        printf("Introducir IP y puerto como argumentos\n");
        exit(EXIT_FAILURE);
    }


//instrucciones de diapositivas:

    int socketCliente; //creo la variable que va a contener el socket de cliente

    struct sockaddr_in direccionServidor;  //esta struct posteriormente va a ser rellenada con la IP y el puerto del servidor al que me quiero conectar

    char mensaje[1000];

//convierto el puerto a entero y luego a formato red porque viene en formato host maybe

    uint16_t puertoHost=atoi(argv[2]);      
    uint16_t puertoRed=htons(puertoHost);

   

//creo socket cliente

    socketCliente=socket(AF_INET, SOCK_STREAM, 0); //creo un socket de tipo ipv4 y de tipo TCP
    if ( socketCliente < 0){
        perror ( "No se pudo crear el socket " ) ;
        exit ( EXIT_FAILURE ) ;
    }


//relleno la estructura sockaddr_in con la IP y el puerto del servidor al que me quiero conectar

    direccionServidor.sin_family = AF_INET;                // IPv4
    direccionServidor.sin_port = puertoRed; 



    // Verifico que la conversión de IP fue exitosa
    if (inet_pton(AF_INET, argv[1], &direccionServidor.sin_addr) <= 0){ //no rellene antes la estuctura completa pq me hacia falta guardar la IPv4 en formato binario.
        perror("Dirección IP inválida o no soportada");
        exit(EXIT_FAILURE);
    }


    //solicitar conexion al servidor. en el socket cliente se le asigna el puerto e IP (ambos almacenados en struct DireccionServidor)


    if (connect(socketCliente, (struct sockaddr *)&direccionServidor, sizeof(struct sockaddr_in)) < 0)
    {
        perror("No se pudo conectar al servidor");
        exit(EXIT_FAILURE);
    }

   // Bucle para recibir datos
   ssize_t n; //entero que va a contener el numero de bytes recibidos
   size_t tamano_mensaje = 5;
   printf("Recibiendo datos\n");


   /*
   recv almacena en mensaje todo lo que entre por socketCliente, hasta un maximo de tamano_mensaje bytes  

   el bucle sobreescribe cada vez con lo que recibe, lo que tengo que preguntar es pq el recv es capaz de recibir todos los send y el mensaje completo sin que se
   pierda info por desconexion entre cliente y servidor (como pasaba cuando habia sleep en el 1.c)
   
   */

   while ((n = recv(socketCliente, mensaje, tamano_mensaje, 0)) > 0) {
       // Añadimos \0  para manejarlo como cadena
       mensaje[n] = '\0';
       printf("Mensaje recibido: %s\n Número de bytes: %zd\n", mensaje, n);
   }

   

   // Comprobamos si hubo un error en la recepción
   if (n < 0) {
       perror("Error al recibir el mensaje");
   }
    close(socketCliente);
    return 0;    
}
