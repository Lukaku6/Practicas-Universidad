#include <stdlib.h>
#include <stdio.h>
#include <errno.h> //para perror
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <string.h>
#include <inttypes.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h> // para toupper()


//La conversión a mayúsculas
void ConversionMayusculas(char cadena[])
{
    int i = 0;
    while (cadena[i] != '\0')
    {
        cadena[i] = toupper(cadena[i]); // Convierte cada carácter a mayúsculas
        i++;
    }
}



/*
    el cliente lee una línea del archivo de entrada y se la envía al servidor
    el servidor se la devuelve al cliente pasada a mayúsculas
    el cliente la escribe en el archivo de salida
    de vuelta al paso a, hasta que se termine el archivo.
*/


int main(int argc, char const *argv[])
{
    //Para el puerto
    if (argc != 2)
    {
        printf("Indique un puerto de escucha como argumento");
        exit(EXIT_FAILURE);
    }



int socketEscucha; //guardará lo que devuelva el bind del socket de escucha
int socketDatos; //lo que devuelve accept(), representa la conexión concreta con un cliente.



// El socket de conexión es el de cliente


    uint16_t puerto = (uint16_t)atoi(argv[1]);

    uint16_t puertoRed = htons(puerto); //a orden red


    struct sockaddr_in direccionDatos;
    struct sockaddr_in direccionEscucha;   


    socklen_t tamaño = sizeof(struct sockaddr_in);//Tamaño de la estructura que se pasa a accept() para que rellene direcDatos.
    char mensajeRecibido[1000];

    
    
        //Crea el socket que escucha
        socketEscucha = socket(AF_INET, SOCK_STREAM, 0);//Crea un socket IPv4 (AF_INET) tipo STREAM (TCP). >0 si todo ok
        if (socketEscucha < 0)
        {
            perror("Error creando el servidor");// Si falla, imprime el error del sistema y sale.
            exit(EXIT_FAILURE);
        }
    
        direccionEscucha.sin_family = AF_INET;                // IPv4
        direccionEscucha.sin_addr.s_addr = htonl(INADDR_ANY); // htonl porque es para una  IP , no para puerto, 32 bits en vez de 16
        direccionEscucha.sin_port = puertoRed;                // El número de puerto  //sin_port = puertoRed---- Asigna el puerto en orden de red.

    
        //Ligar el socket al puerto que se escribe como argumento
        if (bind(socketEscucha, (struct sockaddr *)&direccionEscucha, sizeof(struct sockaddr_in)) < 0)// Asocia el socket con la dirección/puerto. Si falla, se sale.

        {
            perror("Error asignando direccion ");
            exit(EXIT_FAILURE);
        }

        //Poner en escucha el servidor, el 5 es el número máximo de escuchas
        if (listen(socketEscucha, 5) < 0)
        {
            perror("Error al intentar poner en escucha el servidor");
            exit(EXIT_FAILURE);
        }
    
        printf("Servidor escuchando por el puerto %d\n", puerto);

    //Variables para guardar el número de bytes devueltos por recv() y send().
    int valordelMensajeRecibido;
    int valordelMensajeEnviado;  


        //Tener el cliente esperando
        //Aceptar clientes secuencialmente q es el bucle principal.


        while (1)
        {
            //Aceptar la conexión  ya que bloquea hasta que un cliente se conecta. Devuelve sockDatos y rellena direcDatos con la IP/puerto del cliente.
            socketDatos = accept(socketEscucha, (struct sockaddr *)&direccionDatos, &tamaño);
    
            if (socketDatos < 0)
            {
                perror("No se pudo aceptar la conexion"); // Si falla, imprime el error del sistema y sale.
                exit(EXIT_FAILURE);
            }
    
            //Convertir a formato text
            char ipdelCliente[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &(direccionDatos.sin_addr), ipdelCliente, INET_ADDRSTRLEN);
            printf("La dirección IP de la conexión entrante es: %s:%d\n", ipdelCliente, ntohs(direccionDatos.sin_port));
            printf("Recibiendo archivo y convirtiendo los datos\n");
    
            
            //Mientras se reciben líneas en el archivo, convertir a mayúsculas y enviar de vuelta
            while ((valordelMensajeRecibido = recv(socketDatos, mensajeRecibido, sizeof(mensajeRecibido) + 1, 0)) > 0)
            {

//recv() lee bytes de la conexión TCP y los guarda en mensajeRecibido. Devuelve el número de bytes leídos (>0), 0 si el cliente cerró la conexión, o -1 si hay error.


                ConversionMayusculas(mensajeRecibido);
                valordelMensajeEnviado = send(socketDatos, mensajeRecibido, valordelMensajeRecibido, 0);

                if (valordelMensajeEnviado < 0)
                {
                    perror("Error al enviar el mensaje");
                    exit(EXIT_FAILURE);
                }
            }

            if (valordelMensajeRecibido < 0)
            {
                perror("Error al recibir el mensaje");
                exit(EXIT_FAILURE);
            }

            close(socketDatos);
    
            printf("Datos enviados\n");

            printf("Esperando nueva conexión. Escuchando por el puerto %d\n",puerto); 
        
        }
        close(socketEscucha);
        return 0;
    }
    
    