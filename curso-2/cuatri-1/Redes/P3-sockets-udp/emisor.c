#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include <unistd.h>     
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <arpa/inet.h>  

#define BUFFER_SIZE 1024 


int main(int argc, char *argv[]) {
    // Declaración de variables para el cliente UDP
    int sockfd;                         // Descriptor del socket UDP para envío
    struct sockaddr_in direccion_local, direccion_remota;  // Estructuras para direcciones IPv4 local y destino
    ssize_t bytes_enviados;             // Número de bytes enviados efectivamente
    
    // Verificar que se proporcionaron todos los argumentos requeridos
    if (argc != 4) {                    // argc debe ser 4: programa + puerto_propio + IP_destino + puerto_destino
        printf( "Uso: %s <puerto_propio> <IP_destino> <puerto_destino>\n", argv[0]);
        printf( "Ejemplo: %s 8081 192.168.1.100 8080\n", argv[0]);  // Ejemplo práctico de uso
        exit(EXIT_FAILURE);             // Terminar con código de error si faltan argumentos
    }
    
    // Extraer y convertir los argumentos de línea de comandos
    int puerto_propio = atoi(argv[1]);  // Puerto local desde el cual enviar (opcional pero recomendado)
    char *ip_destino = argv[2];         // Dirección IP del servidor destino como string
    int puerto_destino = atoi(argv[3]); // Puerto del servidor destino
    

    
    // Crear socket UDP para comunicación
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);  // AF_INET=IPv4, SOCK_DGRAM=UDP, 0=protocolo por defecto
    if (sockfd < 0) {                          // Verificar si la creación del socket fue exitosa
        perror("Error al crear el socket");    // perror muestra el error específico del sistema
        exit(EXIT_FAILURE);
    }
    
    // Configurar dirección local (puerto desde el cual enviar)
    direccion_local.sin_family = AF_INET;                     // Especificar familia de protocolo IPv4
    direccion_local.sin_addr.s_addr = htonl(INADDR_ANY);      // Usar cualquier interfaz local disponible
    direccion_local.sin_port = htons(puerto_propio);          // Convertir puerto local a orden de bytes de red
    
    // Asignar dirección local al socket (binding opcional para clientes)
    if (bind(sockfd, (struct sockaddr *)&direccion_local, sizeof(direccion_local)) < 0) {
        perror("Error en bind (puede ignorarse si el puerto ya está en uso)");
        // NOTA: No salimos aquí porque el bind no es estrictamente necesario para enviar mensajes UDP
        // El sistema operativo puede asignar automáticamente un puerto disponible
    }
    
    // Configurar dirección remota (servidor destino)
    direccion_remota.sin_family = AF_INET;                    // Familia de protocolo IPv4
    direccion_remota.sin_port = htons(puerto_destino);        // Puerto destino en orden de bytes de red
    
    // Convertir IP de formato texto a formato binario
    if (inet_pton(AF_INET, ip_destino, &direccion_remota.sin_addr) <= 0) {
        perror("Error al convertir la IP destino");  // inet_pton convierte "192.168.1.1" a formato binario
        close(sockfd);                               // Limpiar recursos antes de salir
        exit(EXIT_FAILURE);
    }
    char mensaje_enviar[] = "Hola, este es un mensaje UDP desde el emisor."; // Mensaje a enviar
    // Preparar el mensaje a enviar
    char *mensaje = mensaje_enviar;                        // Apuntar al mensaje 
    size_t longitud_mensaje = strlen(mensaje);      // Calcular longitud del mensaje en bytes
    
    // Mostrar información sobre el envío que se realizará
    printf("Enviando mensaje a %s:%d\n", ip_destino, puerto_destino);  // Mostrar destino
    printf("Mensaje: %s\n", mensaje);                                   // Mostrar contenido
    printf("Longitud del mensaje: %zu bytes\n", longitud_mensaje);      // Mostrar tamaño
    
    // Enviar mensaje al servidor destino
    bytes_enviados = sendto(sockfd, mensaje, longitud_mensaje, 0,       // Envío del mensaje UDP
                           (struct sockaddr *)&direccion_remota, sizeof(direccion_remota));
    // sendto es NO BLOQUEANTE: envía inmediatamente sin esperar confirmación
    // Parámetros: socket, datos, tamaño, flags, dirección_destino, tamaño_dirección
    // Verificar si el envío fue exitoso
    if (bytes_enviados < 0) {           // sendto retorna -1 en caso de error
        perror("Error al enviar datos");
        close(sockfd);                  // Limpiar recursos
        exit(EXIT_FAILURE);
    }
    
    // Confirmar envío exitoso
    printf("Bytes enviados exitosamente: %zd\n", bytes_enviados);  // Mostrar cantidad de bytes enviados
    
    // Limpieza y cierre
    close(sockfd);                      // Cerrar y liberar el socket
    
    return 0;                           // Terminar exitosamente
}

//udp requiere ip destino si o si, lo unico que lo diferencia con TCP es que es sin handshake, no hay conexion establecida, se envia 
//el datagrama sin consultar al receptor. Por eso se dice que la fiabilidad es menor
