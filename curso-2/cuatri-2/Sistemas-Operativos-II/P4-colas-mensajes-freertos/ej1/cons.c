#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h> 
#include <sys/stat.h>
#include <mqueue.h>
#include <time.h>

#define MAX_BUFFER 5 /* tamaño del buffer */

/* cola de entrada de mensajes para el consumidor (items llenos) */
mqd_t almacen1;
/* cola de entrada de mensajes para el productor (tokens vacios) */
mqd_t almacen2;

// Tarea principal del consumidor
void consumidor(const char* nombre_fichero, int max_time) {
    FILE *f = fopen(nombre_fichero, "w");
    if (f == NULL) {
        perror("Error al abrir el fichero de escritura");
        exit(EXIT_FAILURE);
    }
    
    char token_vacio = 'E'; // Representa un hueco Empty
    char char_recibido;

    // Inicializamos la semilla
    srand(time(NULL) ^ getpid());

    // FASE DE INICIALIZACIÓN (Tanenbaum): 
    // El consumidor envía N mensajes vacíos al productor para decirle que hay 5 huecos
    for (int i = 0; i < MAX_BUFFER; i++) {
        if (mq_send(almacen2, &token_vacio, sizeof(char), 0) == -1) {
            perror("Error inicializando tokens vacíos");
            exit(EXIT_FAILURE);
        }
    }

    while (1) {
        // 1. Recibir ítem (carácter) del productor
        if (mq_receive(almacen1, &char_recibido, sizeof(char), NULL) == -1) {
            perror("Error mq_receive (consumidor)");
            break;
        }

        // Comprobar si es la marca de fin de archivo
        if (char_recibido == '\0') {
            printf("[Consumidor] Marca de fin detectada. Terminando...\n");
            break;
        }

        // 2. Enviar token vacío de vuelta al productor (liberamos un hueco en el buffer)
        if (mq_send(almacen2, &token_vacio, sizeof(char), 0) == -1) {
            perror("Error mq_send token (consumidor)");
            break;
        }

        // Espera aleatoria entre 0 y max_time microsegundos antes de consumir/guardar
        int tiempo_espera = rand() % (max_time + 1);
        usleep(tiempo_espera);

        // "Consumir" el ítem: guardarlo en el fichero
        fputc(char_recibido, f);
        fflush(f); // Forzamos escritura en disco
        printf("[Consumidor] Procesado y guardado: %c\n", char_recibido);
    }

    fclose(f);
}

int main(int argc, char *argv[]) {
    // Comprobación de los argumentos
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <fichero_salida> <T_microsegundos>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct mq_attr attr;
    attr.mq_maxmsg = MAX_BUFFER;
    attr.mq_msgsize = sizeof(char);
    attr.mq_flags = 0;
    attr.mq_curmsgs = 0;

    /* Apertura de los buffers */
    // almacen1: Consumidor LEE (O_RDONLY) los caracteres que llegan
    almacen1 = mq_open("/ALMACEN1", O_CREAT | O_RDONLY, 0777, &attr);
    // almacen2: Consumidor ESCRIBE (O_WRONLY) los tokens de huecos vacíos
    almacen2 = mq_open("/ALMACEN2", O_CREAT | O_WRONLY, 0777, &attr);
    
    if ((almacen1 == (mqd_t)-1) || (almacen2 == (mqd_t)-1)) {
        perror("mq_open en consumidor");
        exit(EXIT_FAILURE);
    }

    int T = atoi(argv[2]);

    // Ejecutar lógica del consumidor
    consumidor(argv[1], T);

    /* Cierre de descriptores */
    mq_close(almacen1);
    mq_close(almacen2);

    exit(EXIT_SUCCESS);
}


/*




*/