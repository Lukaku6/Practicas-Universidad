#include <stdio.h>      
#include <stdlib.h>     
#include <string.h>     
#include <unistd.h>     
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <arpa/inet.h>  
#include <ctype.h>

#define BUFFER_SIZE 1024

// Función para convertir nombre de archivo a mayúsculas
void convertir_nombre_archivo_mayusculas(const char *archivo_entrada, char *archivo_salida) {
    strcpy(archivo_salida, archivo_entrada);
    for (int i = 0; archivo_salida[i]; i++) {
        archivo_salida[i] = toupper(archivo_salida[i]);
    }
}

int main(int argc, char *argv[]) {
    // Declaración de variables para el cliente UDP
    int sockfd;
    struct sockaddr_in direccion_local, direccion_servidor;
    socklen_t tamano_direccion;
    char buffer[BUFFER_SIZE];
    char linea[BUFFER_SIZE];
    ssize_t bytes_enviados, bytes_recibidos;
    FILE *archivo_entrada, *archivo_salida;
    char nombre_archivo_salida[256];
    
    // Verificar que se proporcionaron todos los argumentos requeridos
    if (argc != 5) {
        printf("Uso: %s <archivo_entrada> <puerto_propio> <IP_servidor> <puerto_servidor>\n", argv[0]);
        printf("Ejemplo: %s texto.txt 8081 127.0.0.1 8080\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    // Extraer argumentos de línea de comandos
    char *nombre_archivo_entrada = argv[1];
    int puerto_propio = atoi(argv[2]);
    char *ip_servidor = argv[3];
    int puerto_servidor = atoi(argv[4]);
    

    // Abrir archivo de entrada
    archivo_entrada = fopen(nombre_archivo_entrada, "r");
    if (archivo_entrada == NULL) {
        perror("Error al abrir el archivo de entrada");
        exit(EXIT_FAILURE);
    }
    
    // Crear nombre del archivo de salida (mismo nombre pero en mayúsculas)
    convertir_nombre_archivo_mayusculas(nombre_archivo_entrada, nombre_archivo_salida);
    
    // Abrir archivo de salida
    archivo_salida = fopen(nombre_archivo_salida, "w");
    if (archivo_salida == NULL) {
        perror("Error al crear el archivo de salida");
        fclose(archivo_entrada);
        exit(EXIT_FAILURE);
    }
    
    // Crear socket UDP para comunicación
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Error al crear el socket");
        fclose(archivo_entrada);
        fclose(archivo_salida);
        exit(EXIT_FAILURE);
    }
    
    // Configurar dirección local (puerto desde el cual enviar)
    direccion_local.sin_family = AF_INET;
    direccion_local.sin_addr.s_addr = htonl(INADDR_ANY);
    direccion_local.sin_port = htons(puerto_propio);
    
    // Asignar dirección local al socket (binding)
    if (bind(sockfd, (struct sockaddr *)&direccion_local, sizeof(direccion_local)) < 0) {
        perror("Error en bind (puede ignorarse si el puerto ya está en uso)");
        // No salimos porque el bind no es estrictamente necesario para clientes UDP
    }
    
    // Configurar dirección del servidor
    direccion_servidor.sin_family = AF_INET;
    direccion_servidor.sin_port = htons(puerto_servidor);
    
    // Convertir IP de formato texto a formato binario
    if (inet_pton(AF_INET, ip_servidor, &direccion_servidor.sin_addr) <= 0) {
        perror("Error al convertir la IP del servidor");
        close(sockfd);
        fclose(archivo_entrada);
        fclose(archivo_salida);
        exit(EXIT_FAILURE);
    }
    
    printf("=== CLIENTE UDP CONVERSOR A MAYÚSCULAS ===\n");
    printf("Archivo de entrada: %s\n", nombre_archivo_entrada);
    printf("Archivo de salida: %s\n", nombre_archivo_salida);
    printf("Servidor: %s:%d\n", ip_servidor, puerto_servidor);
    printf("Puerto local: %d\n\n", puerto_propio);
    
    printf("Procesando archivo línea por línea...\n");
    
    int numero_linea = 1;
    
    // Leer y procesar el archivo línea por línea
    while (fgets(linea, sizeof(linea), archivo_entrada) != NULL) {
        // Eliminar el salto de línea final si existe
        size_t longitud = strlen(linea);
        if (longitud > 0 && linea[longitud - 1] == '\n') {
            linea[longitud - 1] = '\0';
            longitud--;
        }
        

        
        // Enviar línea al servidor
        bytes_enviados = sendto(sockfd, linea, longitud, 0,
                               (struct sockaddr *)&direccion_servidor, sizeof(direccion_servidor));
        
        if (bytes_enviados < 0) {
            perror("Error al enviar línea al servidor");
            continue;
        }
        
        // Recibir respuesta del servidor
        tamano_direccion = sizeof(direccion_servidor);
        bytes_recibidos = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0,
                                  (struct sockaddr *)&direccion_servidor, &tamano_direccion);
        
        if (bytes_recibidos < 0) {
            perror("Error al recibir respuesta del servidor");
            continue;
        }
        
        // Añadir terminador nulo a la respuesta
        buffer[bytes_recibidos] = '\0';
        
        
        // Escribir línea convertida al archivo de salida
        fprintf(archivo_salida, "%s\n", buffer);        
        numero_linea++;
        // Pausar un poco antes de enviar la siguiente línea
        sleep(1); // Pausa de 1 segundo

    }
    
    
    printf("\nProcesamiento completado.\n");
    printf("Líneas procesadas: %d\n", numero_linea - 1);
    printf("Archivo de salida creado: %s\n", nombre_archivo_salida);
    
    // Limpieza y cierre de recursos
    fclose(archivo_entrada);
    fclose(archivo_salida);
    close(sockfd);
    
    return 0;
}

//el bind no es estrictamete necesario para clientes UDP ya que el sistema operativo puede asignar automáticamente un puerto disponible

//sendto siemore requiere ip y puerto destino

//el bind requiere el puerto propio pero es optativo ps el sistema operativo, sino, asigna uno aleatorio

//recvfrom guarda el mensaje, la direccion de la que le ha llegado el mensaje y el puerto de origen.
//es como que copia la estructura sockaddr_in del emisor en la estructura direccion_remota del receptor