#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h> 
#include <sys/stat.h>
#include <mqueue.h>
#include <time.h>

#define MAX_BUFFER 5 /* tamaño del buffer */

#define iteraciones 80


//Para compilar debes usar la librería -lrt 


/* cola de entrada de mensajes para el consumidor (items llenos) */
mqd_t almacen1;
/* cola de entrada de mensajes para el productor (tokens vacios) */
mqd_t almacen2;

// Tarea principal del productor
void productor(const char* nombre_fichero, int max_time) {
    FILE *f = fopen(nombre_fichero, "r");
    if (f == NULL) {
        perror("Error al abrir el fichero de lectura");
        exit(EXIT_FAILURE);
    }

    char c; // Usamos int para capturar correctamente EOF
    char token_vacio;

    // Inicializamos la semilla para los números aleatorios
    srand(time(NULL) ^ getpid()); //lo que hace esto es mezclar el tiempo actual con el ID del proceso para obtener una semilla única

    for (int i = 0; i < iteraciones; i++) {

        c = fgetc(f);

        // Espera aleatoria entre 0 y max_time microsegundos
        int tiempo_espera = rand() % (max_time + 1);
        usleep(tiempo_espera);

        // 1. Recibir token vacío (espera si el buffer está lleno)
        if (mq_receive(almacen2, &token_vacio, sizeof(char), NULL) == -1) {
            perror("Error mq_receive (productor)");
            break;
        }

        // 2. Enviar el ítem producido al consumidor
        if (mq_send(almacen1, &c, sizeof(char), 0) == -1) {
            perror("Error mq_send (productor)");
            break;
        }
        
        printf("[Productor] Producido y enviado: %c\n", c);
    }

    // Al terminar de leer el archivo, enviamos una marca de fin ('\0')
    c = '\0';
    mq_receive(almacen2, &token_vacio, sizeof(char), NULL); // Esperar hueco
    mq_send(almacen1, &c, sizeof(char), 0);      // Enviar fin

    printf("[Productor] Archivo completado. Marca de fin enviada.\n");
    fclose(f);
}

int main(int argc, char *argv[]) {
    // Comprobación de los argumentos de línea de comandos
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <fichero_entrada> <T_microsegundos>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct mq_attr attr; /* Atributos de la cola */
    attr.mq_maxmsg = MAX_BUFFER;
    attr.mq_msgsize = sizeof(char);
    attr.mq_flags = 0;
    attr.mq_curmsgs = 0;

    /* Borrado de los buffers de entrada por si existían de una ejecución previa */
    mq_unlink("/ALMACEN1");
    mq_unlink("/ALMACEN2");

    /* Apertura de los buffers */
    // almacen1: Productor ESCRIBE (O_WRONLY) los caracteres
    almacen1 = mq_open("/ALMACEN1", O_CREAT | O_WRONLY, 0777, &attr);
    // almacen2: Productor LEE (O_RDONLY) los tokens de huecos vacíos
    almacen2 = mq_open("/ALMACEN2", O_CREAT | O_RDONLY, 0777, &attr);
    
    if ((almacen1 == (mqd_t)-1) || (almacen2 == (mqd_t)-1)) {
        perror("mq_open");
        exit(EXIT_FAILURE);
    }

    // Convertir el segundo argumento (tiempo T) a entero
    int T = atoi(argv[2]);

    // Ejecutar lógica del productor
    productor(argv[1], T);

    /* Cierre de descriptores */
    mq_close(almacen1);
    mq_close(almacen2);

    exit(EXIT_SUCCESS);
}


/*


Explicacion:

El productor y el consumidor se comunican a traves de unas colas, almacen1 y almacen2.

Cada una de ellas tiene 5 huecos, pero el buffer se considera q solo tiene 5 huecos pq es el productor el unico q escribe en almacen1 

y es el consumidor el unico q escribe en almacen2, pero, el productor no podra escribir en almacen1 si el consumidor no ha escrirot ningun token vacio en almacen2.

cola con un inicio y final dinamico para que entre los dos, siempre haya en total 5 huecos ocupados

almacen2: [E][E][E][E][E]
almacen1: []


Tras una produccion:

almacen2: [E][E][E][E]
almacen1: [A]


Si llegamos al caso en el que 
almacen2: []
almacen1: [A][B][C][D][E]

El kernel bloqueara al productor hasta que el consumidor consuma un item y envie un token vacio al almacen2.

Tan pronto haya

almacen2: [E]
almacen1: [A][B][C][D]

el productor se despertará y producirá el siguiente item

Por eso hacemos el receive antes que el send. Si el receive, como la cola esta vacia, no devuelve nada, ya duerme automaticamente al proceso productor

Kernel no sabe realmente qn es el productor. Solo bloquea el propio proceso que ha leido una cola vacia. (eso, en este.c solo puede ser el productor pq es el unico q lee de una cola)

Como rige con la misma política en el consumidor, el programa funciona.

Si proceso intenta leer cola y es vacia, bloqueo. Asi de simple. El kernel no necesita saber q rol hace cada proceso o q cola ha leido vacia.

Con esa politica universal del programa, conseguimos q funcione

*/