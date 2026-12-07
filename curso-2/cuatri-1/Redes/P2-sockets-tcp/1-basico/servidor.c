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


    if(argc != 2){
        printf("Indique un puerto\n");
        exit(EXIT_FAILURE);
    }


//inicializo variables de sockets que me van a hacer falta y de la struct
    
    int socketServidor;
    int socketConexion;
    struct sockaddr_in direccionServidor;

//obtengo los datos de la terminal. En este caso solo el puerto en el formato red.

    uint16_t puertoHost=atoi(argv[1]);      
    uint16_t puertoRed=htons(puertoHost);

    socklen_t sizeServidor;
    char mensaje[1000]="Prueba de server\n";
    char mensaje2[1000] = "Segunda prueba\n";
    int ValorSend=0;



    //creo socket servidor
    socketServidor=socket(AF_INET, SOCK_STREAM, 0); //ipv4 y TCP
    if ( socketServidor < 0){
        perror ( "No se pudo crear el socket " ) ;
        exit ( EXIT_FAILURE ) ;
    }

    //socket tiene IP, puerto y protocolo,por lo que, ahora vamos a asignar direccion IP y puerto al socket

    //para hacerlo es necesario antes rellenar la estructura sockaddr_in

    direccionServidor.sin_family = AF_INET;                // IPv4
    direccionServidor.sin_addr.s_addr = htonl(INADDR_ANY); // La dirección IPv4 entra cualquiera
    direccionServidor.sin_port = puertoRed;                // El número de puerto



/*

    bind establece que el socket servidor creado use la IP y puerto de la struct direccionServidor, 
    (que realmente no contienen nada pq acepta ipv4 cualquiera y el puerto que le pasamos por argumento)

*/
    if (bind(socketServidor, (struct sockaddr *)&direccionServidor, sizeof(struct sockaddr_in)) < 0)
    {
        perror("No se pudo asignar direccion ");
        exit(EXIT_FAILURE);
    }

    //ponemos el socket en modo escucha 

    if (listen(socketServidor, 1) < 0) {
        perror("Error en escucha");
        exit(EXIT_FAILURE);
    }


/*

Bucle para atender a multiples clientes, pero de forma secuencial, no concurrente

*/
    while (1)
    {
        struct sockaddr_in direccionCliente;
        socklen_t sizeCliente = sizeof(direccionCliente);
    
        socketConexion = accept(socketServidor, (struct sockaddr *)&direccionCliente, &sizeCliente);
        if (socketConexion < 0)
        {
            perror("No se pudo aceptar la conexion");
            exit(EXIT_FAILURE);
        }
    
        ValorSend = send(socketConexion, mensaje, strlen(mensaje), 0); //envia el mensaje por el socketCOnexion que es el que tiene la IP y puerto del cliente que estan almacenadas en la struc direccionCliente y cuyos datos se rellenaron gracias al accept
        printf("Se enviaron %d bytes\n", ValorSend);
        send(socketConexion, mensaje2, strlen(mensaje), 0);
    
        char ipCliente[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(direccionCliente.sin_addr), ipCliente, INET_ADDRSTRLEN);
    
        printf("Conexion correcta con el cliente de IP %s y puerto %d\n",
               ipCliente,
               ntohs(direccionCliente.sin_port));
    
        close(socketConexion);
    }
    
    close(socketServidor);
    return 0;    
}

//el clientes tiene que saber el puerto al que se dirije sin importar su propio puerto y el servidor tiene que saber el puerto en el que escucha sin importar el puerto del cliente