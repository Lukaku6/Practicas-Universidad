#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <time.h>
#include <semaphore.h>  // añadida para semaforos

#define N 10

#define iteraciones 80

FILE *f;

//lo que hace que esto funcione es que la modificacion de los semaforos no tienen carrera crítica pq son operaciones atomicas

//HAY QUE COMPILAR CON LA OPCION pthread

struct buffer {
    char pila[N];
    int tope;
};

int control = 0;
int counterA, counterE, counterI, counterO, counterU;



char produce_item() {
    char c;
    c = fgetc(f);

    if (c == EOF) {
        control = 1;
        return 0;
    }

    switch(c) {
        case 'a': case 'A': counterA++; break;
        case 'e': case 'E': counterE++; break;
        case 'i': case 'I': counterI++; break;
        case 'o': case 'O': counterO++; break;
        case 'u': case 'U': counterU++; break;
    }

    printf("Productor ha producido: %c\n", c);
    return c;
}

void insert_item(struct buffer *b, char c){
    b->pila[b->tope+1] = c;
    printf("Productor ha insertado: %c\n", c);
}

int main(int argc, char *argv[])
{

    // Limpiamos semaforos previos por si quedaron vinculados
    sem_unlink("VACIAS");
    sem_unlink("LLENAS");
    sem_unlink("MUTEX");

    f = fopen("letra.txt","r");
    if (f == NULL) {
        perror("Error abriendo fichero");
        exit(EXIT_FAILURE);
    }

    int fd = open("./FileCompartido", O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        perror("Error al abrir archivo de memoria compartida");
        exit(EXIT_FAILURE);
    }

    if (ftruncate(fd, sizeof(struct buffer)) == -1) {
        perror("Error al ajustar tamaño de memoria compartida");
        close(fd);
        exit(EXIT_FAILURE);
    }

    struct buffer *buffer = mmap(NULL, sizeof(struct buffer), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (buffer == MAP_FAILED) {
        perror("Error en mmap");
        close(fd);
        exit(EXIT_FAILURE);
    }

    buffer->tope = -1;

    // Creamos los semaforos igual que en el codigo 2
    sem_t *mutex = sem_open("MUTEX", O_CREAT, 0666, 1);  // 1 = region critica libre
    sem_t *vacias = sem_open("VACIAS", O_CREAT, 0666, N); // N = todas las posiciones vacías
    sem_t *llenas = sem_open("LLENAS", O_CREAT, 0666, 0); // 0 = ninguna posición llena

/*
Esto esta basado en el contenido de la diapa del tanenmbaum, que poden:

typedef int semaphore;
semaphore mutex = 1;
semaphore empty = N;
semaphore full = 0;



*/


    if (mutex==SEM_FAILED || vacias==SEM_FAILED || llenas==SEM_FAILED) {
        perror("Error creando semaforos");
        munmap(buffer, sizeof(struct buffer));
        close(fd);
        exit(EXIT_FAILURE);
    }

    for(int i=0; i< iteraciones ; i++) {
        

        if (i>30 && i < 60) sleep(0.7); 


        if (i>60){
            sleep(rand()%4);
        }


        char item = produce_item();

        // Si no hay posiciones vacías, espera (sustituye a la espera activa), sino ocupa una posicion de ese semaforo.
        sem_wait(vacias);

        // Si la región crítica está ocupada, espera, sino entra y la ocupa
        sem_wait(mutex);

        // Inicio región crítica
        insert_item(buffer, item);
        buffer->tope++;
        // Fin región crítica

        sem_post(mutex);  // liberamos la región crítica
        sem_post(llenas); // avisamos al consumidor de que hay un elemento nuevo
    } 

    /*
    Esta estructura de solucion de carrera critica basada en el pseudocodigo del tanenbaum:

    void producer(void)
{
    int item;

    while (TRUE) {
        item = produce_item();
        down(&empty);
        down(&mutex);
        insert_item(item);
        up(&mutex);
        up(&full);
    }
}
    
    */


    /*

    Sem_wait seria lo equivalente al down del pseudocódigo del tanembaum, mientras que sem_post seria el Up 

    sem_open y sem_close se encargan de abrir y cerrar el semaforo, mientras que sem_unlink se encarga de desvincularlo, 

    es decir, eliminarlo del sistema para que no quede un semaforo residual si el programa se cierra de forma inesperada.


    */




    printf("Cantidad de vocales A: %d\n", counterA);
    printf("Cantidad de vocales E: %d\n", counterE);    
    printf("Cantidad de vocales I: %d\n", counterI);
    printf("Cantidad de vocales O: %d\n", counterO);
    printf("Cantidad de vocales U: %d\n", counterU);



    
    // Cerramos y desvinculamos semaforos
    sem_close(mutex);
    sem_close(vacias);
    sem_close(llenas);
    sem_unlink("VACIAS");
    sem_unlink("LLENAS");
    sem_unlink("MUTEX");

    munmap(buffer, sizeof(struct buffer));
    fclose(f);
    close(fd);
    return 0;
}


