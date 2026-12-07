#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <time.h>
#include <time.h>
#include <semaphore.h>  // añadida para semaforos

#define N 10

#define iteraciones 80




struct buffer {
    char pila[N];
    int tope;
};



int control = 0;
int counterA, counterE, counterI, counterO, counterU;



char remove_item(struct buffer *b){
    char c = b->pila[b->tope];
    b->pila[b->tope]='-';
    printf("Consumidor ha consumido: %c\n", c);
    return c;
}

void consume_item(char c){
    switch(c) {
        case 'a': case 'A': counterA++; break;
        case 'e': case 'E': counterE++; break;
        case 'i': case 'I': counterI++; break;
        case 'o': case 'O': counterO++; break;
        case 'u': case 'U': counterU++; break;
    }
    printf("Consumidor ha procesado: %c\n", c);
}

int main(int argc, char *argv[])
{

    srand(time(NULL)); 

    int fd = open("./FileCompartido", O_RDWR, 0666); // sin O_CREAT, el productor ya lo crea
    if (fd == -1) {
        perror("Error al abrir archivo de memoria compartida");
        exit(EXIT_FAILURE);
    }

    struct buffer *buffer = mmap(NULL, sizeof(struct buffer), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (buffer == MAP_FAILED) {
        perror("Error en mmap");
        close(fd);
        exit(EXIT_FAILURE);
    }

    // Abrimos los semaforos (el productor ya los creó, aquí solo los abrimos). Aparece en el propio enunciado de la practica
    sem_t *mutex = sem_open("MUTEX", 0);
    sem_t *vacias = sem_open("VACIAS", 0);
    sem_t *llenas = sem_open("LLENAS", 0);

    if (mutex==SEM_FAILED || vacias==SEM_FAILED || llenas==SEM_FAILED) {
        perror("Error abriendo semaforos");
        munmap(buffer, sizeof(struct buffer));
        close(fd);
        exit(EXIT_FAILURE);
    }

    for(int i=0; i< iteraciones ; i++) {



        if (i<30) sleep(0.5); 
        
        if (i>60){
            sleep(rand()%4);
        }

        // Si no hay posiciones llenas, espera (sustituye al while de espera activa)
        sem_wait(llenas);
        

        // Si la región crítica está ocupada, espera
        sem_wait(mutex);

        // Inicio región crítica
        char item = remove_item(buffer);
        buffer->tope--;
        // Fin región crítica

        sem_post(mutex);  // liberamos la región crítica
        sem_post(vacias); // avisamos al productor de que hay una posición libre

        consume_item(item);

    }

    /*
    
    void consumer(void)
{
    int item;

    while (TRUE) {
        down(&full);
        down(&mutex);
        item = remove_item();
        up(&mutex);
        up(&empty);
        consume_item(item);
    }
}
    
    */

    printf("Cantidad de vocales A: %d\n", counterA);
    printf("Cantidad de vocales E: %d\n", counterE);    
    printf("Cantidad de vocales I: %d\n", counterI);
    printf("Cantidad de vocales O: %d\n", counterO);
    printf("Cantidad de vocales U: %d\n", counterU);

    // Cerramos semaforos (el productor se encarga de desvincularlos)
    sem_close(mutex);
    sem_close(vacias);
    sem_close(llenas);

    munmap(buffer, sizeof(struct buffer));
    close(fd);
    return 0;
}