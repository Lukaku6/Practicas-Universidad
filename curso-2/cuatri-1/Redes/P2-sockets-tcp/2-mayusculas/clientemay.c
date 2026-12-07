#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <string.h>
#include <inttypes.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h> 
#include <errno.h> //para perror


//funcion bastante basica para convertir una cadena en mayusculas con toupper a cada uno de los caracteres

void ConversionMayusculas(char cadena[])
{
    int i = 0;
    while (cadena[i] != '\0')
    {
        cadena[i] = toupper(cadena[i]); // Convierte cada carácter a mayúsculas
        i++;
    }
}




int main(int argc, char const *argv[])
{
    if (argc != 4)
    {
        printf("Introducir nombre del archivo,IP y puerto como argumentos en ese orden");
        exit(EXIT_FAILURE);
    }


    //Abrir el archivo de entrada en modo lectura porque no hay nada que vayamos a escribir en el minusculas

    FILE *archivoEntrada = fopen(argv[1], "r");
    if (archivoEntrada == 0)
    {
        printf("Error al abrir el archivo");
        exit(EXIT_FAILURE);
    }


 

    // Guardamos IP de argv a una variable
    char ip[INET_ADDRSTRLEN];
    strncpy(ip, argv[2], INET_ADDRSTRLEN);
    struct in_addr ipServidorBinario;
    inet_pton(AF_INET, ip, (void *)&ipServidorBinario.s_addr); //convierto la IP de string a formato numerico correcto




    int valorMensajeEnviado,valorMensajeRecibido;

    char mensajeRecibido[1000]; //el mensaje tiene que ser distinto de string linea pq linea le envia a server y mensaje recibido almacena
    //la string en mayusculas que le devuelve el server



    //Guardar el puerto de los argumentos
    uint16_t puertoHost = (uint16_t)atoi(argv[3]);
    uint16_t puertoRed = htons(puertoHost);

    

    struct sockaddr_in direccionServidor;


    // lleno struct
    direccionServidor.sin_family = AF_INET;                // IPv4
    direccionServidor.sin_addr.s_addr = ipServidorBinario.s_addr; // La dirección IPv4 que obtuvimos por terminal
    direccionServidor.sin_port = puertoRed;

    // Contador de bytes para comprobaciones y mensaje final

    int bytesEnviados = 0;
    int bytesRecibidos = 0;

    //Crear el socket de conexión
    int socketDatos;
    socketDatos = socket(AF_INET, SOCK_STREAM, 0);
    if (socketDatos < 0)
    {
        perror("No se pudo crear el socket");
        exit(EXIT_FAILURE);
    }

    
    if (connect(socketDatos, (struct sockaddr *)&direccionServidor, sizeof(struct sockaddr_in)) < 0)
    {
        perror("No se pudo asignar direccion ");
        exit(EXIT_FAILURE);
    }

    printf("Conexion completada:\n)");

//antes de crear el txt de mayusculas, necesito convertir su nombre

    char nombreArchivo[100];
    strcpy(nombreArchivo, argv[1]);
    ConversionMayusculas(nombreArchivo);

   // Buffer para almacenar cada línea del txt
   char linea[1000];

   FILE* archivoSalida = fopen(nombreArchivo,"w");
   if (!archivoSalida) {
    perror("Error al abrir archivo de salida");
    exit(EXIT_FAILURE);
}
//Preparado para escribir

   //Ir leyendo línea por línea, enviando línea por línea (\n le indica el salto de linea del txt) y enviandolo al server (encargado de convertirlo a mayusculas y devolverlo)
   while (fgets(linea, sizeof(linea), archivoEntrada)){
    char *lineaLeida = strtok(linea, "\n"); 

        valorMensajeEnviado = send(socketDatos, lineaLeida, strlen(lineaLeida) + 1, 0);
        if (valorMensajeEnviado < 0)
        {
            perror("Ocurrió un erro al enviar el mensaje:");
            exit(EXIT_FAILURE);
        }
        bytesEnviados += valorMensajeEnviado;//pq send devuelve el numero de bytes enviados

        valorMensajeRecibido = recv(socketDatos, mensajeRecibido, 1000, 0); //recibe el mensaje en mayusculas del server
        
        
        //Comprobar si se recibió el mensaje
        if (valorMensajeRecibido < 0)
        {
            perror("Error al recibir el mensaje:");
            exit(EXIT_FAILURE);
        }

        bytesRecibidos += valorMensajeRecibido;
        //Escribir línea a línea
        fprintf(archivoSalida,"%s\n",mensajeRecibido); //lo escribirmos en el txt de salida

        sleep(5);
    }

    close(socketDatos);
    
    //Cerramos archivos y resumimos la información de envío

    fclose(archivoEntrada);
    fclose(archivoSalida);
}


/*

el cliente tiene que leer la primera linea del .txt y mandarsela a server.
server tiene que recibirla, convertirla a mayuscula y devolversela al cliente.
El cliente almacena ese mensaje recibido en mayusculas y lo escribe en un nuevo txt.

Asi sucesivamente


*/