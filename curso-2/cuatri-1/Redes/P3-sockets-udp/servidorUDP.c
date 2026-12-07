#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include <unistd.h>     
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <arpa/inet.h>  
#include <ctype.h>

#define BUFFER_SIZE 1024

// Función para convertir string a mayúsculas
void convertir_a_mayusculas(char *cadena) {
    for (int i = 0; cadena[i]; i++) {
        cadena[i] = toupper(cadena[i]);
    }
}

int main(int argc, char *argv[]) {
    // Declaración de variables del socket y direcciones
    int sockfd;
    struct sockaddr_in direccion_local, direccion_cliente;
    socklen_t tamano_direccion;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_recibidos, bytes_enviados;
    
    // Verificar que se proporcionó el puerto como argumento
    if (argc != 2) {
        printf("Uso: %s <puerto>\n", argv[0]);
        printf("Ejemplo: %s 8080\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    // Convertir el argumento de puerto de string a entero
    int puerto = atoi(argv[1]);
    
    // Crear socket UDP
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Error al crear el socket");
        exit(EXIT_FAILURE);
    }
    
    // Configurar dirección local (donde escuchará el servidor)
    direccion_local.sin_family = AF_INET;
    direccion_local.sin_addr.s_addr = htonl(INADDR_ANY);
    direccion_local.sin_port = htons(puerto);
    
    // Asignar dirección al socket (binding)
    if (bind(sockfd, (struct sockaddr *)&direccion_local, sizeof(direccion_local)) < 0) {
        perror("Error en bind");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    printf("Servidor UDP de mayúsculas escuchando en el puerto %d...\n", puerto);
    printf("Esperando conexiones de clientes...\n\n");
    
    // Bucle infinito para atender múltiples clientes
    while (1) {
        // Recibir mensaje del cliente
        tamano_direccion = sizeof(direccion_cliente);
        bytes_recibidos = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0,
                                  (struct sockaddr *)&direccion_cliente, &tamano_direccion);
        
        if (bytes_recibidos < 0) {
            perror("Error al recibir datos");
            continue; // Continúa esperando más mensajes
        }
        
        // Añadir terminador nulo al mensaje recibido
        buffer[bytes_recibidos] = '\0';
        
        // Obtener información del cliente
        char ip_cliente[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &direccion_cliente.sin_addr, ip_cliente, sizeof(ip_cliente));
        int puerto_cliente = ntohs(direccion_cliente.sin_port);
        
        printf("Mensaje recibido de %s:%d: %s\n", ip_cliente, puerto_cliente, buffer);

        // Convertir el mensaje a mayúsculas
        convertir_a_mayusculas(buffer);
        
        // Enviar respuesta al cliente
        bytes_enviados = sendto(sockfd, buffer, strlen(buffer), 0,
                               (struct sockaddr *)&direccion_cliente, tamano_direccion);
        
        if (bytes_enviados < 0) {
            perror("Error al enviar respuesta");
        } else {
            printf("Atendiendo cliente %s:%d - Respuesta enviada\n", ip_cliente, puerto_cliente);
        }
    }
    
    // Cerrar socket (nunca se alcanza en este servidor infinito)
    close(sockfd);
    return 0;
}

//servidor equivale a receptor y emisor a cliente en UDP.