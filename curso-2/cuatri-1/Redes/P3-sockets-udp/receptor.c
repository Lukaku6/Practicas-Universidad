#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include <unistd.h>     
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <arpa/inet.h>  

#define BUFFER_SIZE 1024  // Tamaño máximo del buffer para recibir mensajes

int main(int argc, char *argv[]) {
    // Declaración de variables del socket y direcciones
    int sockfd;                         // Descriptor del socket UDP
    struct sockaddr_in direccion_local, direccion_remota;  // Estructuras para direcciones IPv4
    socklen_t tamano_direccion;         // Tamaño de la estructura de dirección
    char buffer[BUFFER_SIZE];           // Buffer para almacenar el mensaje recibido
    ssize_t bytes_recibidos;            // Número de bytes recibidos del mensaje
    
    // Verificar que se proporcionó el puerto como argumento
    if (argc != 2) {                    // argc debe ser 2: nombre_programa + puerto
        printf("Uso: %s <puerto>\n", argv[0]);  // Mostrar uso correcto
        exit(EXIT_FAILURE);             // Terminar con código de error
    }
    
    // Convertir el argumento de puerto de string a entero
    int puerto = atoi(argv[1]);         // Conversión simple string->int


    // Crear socket UDP
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);  // AF_INET=IPv4, SOCK_DGRAM=UDP, 0=protocolo por defecto
    if (sockfd < 0) {                   // Verificar si la creación fue exitosa
        perror("Error al crear el socket");  // perror muestra el error del sistema
        exit(EXIT_FAILURE);
    }
    
    // Configurar dirección local (donde escuchará el emisor)
    direccion_local.sin_family = AF_INET;                     // Familia de protocolo IPv4
    direccion_local.sin_addr.s_addr = htonl(INADDR_ANY);      // Escuchar en todas las interfaces (0.0.0.0)
    direccion_local.sin_port = htons(puerto);                 // Convertir puerto a orden de bytes de red
    
    // Asignar dirección al socket (binding)
    if (bind(sockfd, (struct sockaddr *)&direccion_local, sizeof(direccion_local)) < 0) {
        perror("Error en bind");        // bind asocia el socket con la dirección/puerto
        close(sockfd);                  // Cerrar socket antes de salir
        exit(EXIT_FAILURE);
    }

    //es obligatorio que el bind del receptor funcione, a diferencia del emisor, pq en el emisor, tenemos que especificar ip destino
    //y puerto destino, siempre.
    
    // Mostrar información de estado del servidor
    printf("Servidor UDP escuchando en el puerto %d...\n", puerto);
    printf("Esperando mensajes...\n\n");
    
    // Recibir mensaje del cliente
    tamano_direccion = sizeof(direccion_remota);  // Preparar tamaño para recvfrom
    bytes_recibidos = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0,(struct sockaddr *)&direccion_remota, &tamano_direccion); //-1 para dejar el espacio para el \0
    // recvfrom es BLOQUEANTE: espera hasta recibir un mensaje
    // Parámetros: socket, buffer, tamaño_max, flags, dirección_origen, tamaño_dirección

    //recvfrom guarda el mensaje, la direccion de la que le ha llegado el mensaje y el puerto de origen.
    //es como que copia la estructura sockaddr_in del emisor en la estructura direccion_remota del receptor
    
    if (bytes_recibidos < 0) {          // Verificar si hubo error en la recepción
        perror("Error al recibir datos");
        close(sockfd);                  // Limpiar recursos
        exit(EXIT_FAILURE);
    }
    
    // Añadir terminador nulo al mensaje recibido
    buffer[bytes_recibidos] = '\0';     // Convertir en string válido de C
    
    // Mostrar información del remitente y el mensaje
    char ip_remota[INET_ADDRSTRLEN];    // Buffer para almacenar IP en formato texto
    inet_ntop(AF_INET, &direccion_remota.sin_addr, ip_remota, sizeof(ip_remota));  // Convertir IP binaria a texto
    int puerto_remoto = ntohs(direccion_remota.sin_port);  // Convertir puerto de red a host
    
    // Mostrar toda la información recibida
    printf("Mensaje recibido desde %s:%d\n", ip_remota, puerto_remoto);  // IP y puerto del emisor
    printf("Mensaje: %s\n", buffer);                                     // Contenido del mensaje
    printf("Bytes recibidos: %zd\n", bytes_recibidos);                   // Tamaño del mensaje
    
    // Cerrar socket y terminar
    close(sockfd);                      // Liberar el descriptor de socket
    
    return 0;                           // Terminar exitosamente
}