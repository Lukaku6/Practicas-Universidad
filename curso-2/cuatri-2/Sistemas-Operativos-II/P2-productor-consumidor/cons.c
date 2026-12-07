#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/mman.h>
#include <fcntl.h> // esta libreria es necesaria para usar O_CREAT
#include <time.h> // esta libreria es necesaria para usar time()


#define N 10 //Tamaño de la pila, que implementaremos como array

struct buffer {
    char pila[N]; //Pila que contiene los elementos
    int tope; //Indice del tope actual de la pila
};

int control = 0;

int counterA, counterE, counterI, counterO, counterU; //Contadores para cada vocal


void manejador(int señal) {

    if(señal==SIGINT) control = 1;  

}


char remove_item(struct buffer *b){

    char c = b->pila[b->tope];

    b->pila[b->tope]='-';

    printf("Consumidor ha consumido: %c\n", c);

    return c;
}


/*

Inicio (vacío, tope=-1):
pila = [ , , , , , , , , , ]

Tras insertar 3 elementos (tope=2):
pila = ['a', 'b', 'c', , , , , , , ]

Tras remove_item() x3 (tope=-1):
pila = ['-', '-', '-', , , , , , , ]


*/




void consume_item(char c){

    switch(c) {
        case 'a':
        case 'A':
            counterA++;
            break;
        case 'e':
        case 'E':
            counterE++;
            break;
        case 'i':
        case 'I':
            counterI++;
            break;
        case 'o':
        case 'O':
            counterO++;
            break;
        case 'u':
        case 'U':
            counterU++;
            break;
    }

    printf("Consumidor ha procesado: %c\n", c);

}

int main(int argc, char *argv[])
{


    signal(SIGINT, manejador);

    int fd = open("./FileCompartido", O_CREAT | O_RDWR, 0666);
    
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


    while (control==0) {

        while (buffer->tope < 0 && control==0);
        

        if(buffer->tope>=0){
            
            char item = remove_item(buffer);

            sleep(0.1);

            buffer->tope--;

            consume_item(item);

        }
        



    }



    /*
    
    asegurarse de que el consumidor se lanza después del productor, porque si no el archivo compartido no existe todavía.
    
    
    */

    printf("Cantidad de vocales A: %d\n", counterA);
    printf("Cantidad de vocales E: %d\n", counterE);    
    printf("Cantidad de vocales I: %d\n", counterI);
    printf("Cantidad de vocales O: %d\n", counterO);
    printf("Cantidad de vocales U: %d\n", counterU);


    close(fd);
    munmap(buffer, sizeof(struct buffer));



}