#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/mman.h>
#include <fcntl.h> // esta libreria es necesaria para usar O_CREAT
#include <time.h> // esta libreria es necesaria para usar time()


#define N 10 //Tamaño de la pila, que implementaremos como array

FILE *f;

struct buffer {
    char pila[N]; //Pila que contiene los elementos
    int tope; //Indice del tope actual de la pila
};


int control = 0;

int counterA, counterE, counterI, counterO, counterU; //Contadores para cada vocal

void manejador(int sig) {
    if(sig==SIGINT) control = 1; 
}


char produce_item() {
    char c;
    c = fgetc(f);

    if (c == EOF) {
        control = 1;   // terminamos
        return 0;
    }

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

    printf("Productor ha producido: %c\n", c);
    return c;
}


void insert_item(struct buffer *b,char c){

    b->pila[b->tope+1] = c;

    printf("Productor ha insertado: %c\n", c);

    //no ponemos el b->tope++ pq la gracia del ejercicio es generar carreras críticas y al separar tanto el tope++ de insert_item, aumentamos las probabilidades de CC
}




//Es mas facil usar una estructura  que crear dos variables por separado a la hora de mapearlo a memoria compartida pq accedemos a ambos datos con un solo puntero

//si lo hiciesemos con dos variables por separado, tendriamos que mapear cada una a memoria compartida y luego acceder a ellas con dos punteros diferentes

int main(int argc, char *argv[])
{

    signal(SIGINT, manejador);// Asignamos el manejador de la señal SIGINT 
    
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

    // Ajustamos el tamaño del archivo de memoria compartida
    if (ftruncate(fd, sizeof(struct buffer)) == -1) {
        perror("Error al ajustar tamaño de memoria compartida");
        close(fd);
        exit(EXIT_FAILURE);
    }

    //el truncate almacena en fd un bloque de memoria del tamaño especificado, que en este caso es el tamaño de la estructura buffer. Esto es necesario para que el mmap pueda mapear correctamente la memoria compartida y acceder a ella como si fuera una estructura buffer.

    // Mapeamos la memoria compartida en el espacio del proceso
    struct buffer *buffer = mmap(NULL, sizeof(struct buffer), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (buffer == MAP_FAILED) {
        perror("Error en mmap");
        close(fd);
        exit(EXIT_FAILURE);
    }


    buffer->tope = -1;


    while (control==0){
        
        char item = produce_item();

        while(buffer->tope >= N - 1 && control==0); //es N-1 porque estamos usando un array y el N-1 es el indice del ultimo elemento.

        //usamos espera activa en sustitucion al sleep()
        
        
        if(buffer->tope <N-1){

            insert_item(buffer, item);

            sleep(1); //ampliamos el tiempo de la region critica


            // CARRERA CRÍTICA: si el consumidor actúa aquí, lee un item con tope desactualizado


            buffer->tope++;
        }

    
    } 


    printf("Cantidad de vocales A: %d\n", counterA);
    printf("Cantidad de vocales E: %d\n", counterE);    
    printf("Cantidad de vocales I: %d\n", counterI);
    printf("Cantidad de vocales O: %d\n", counterO);
    printf("Cantidad de vocales U: %d\n", counterU);

    munmap(buffer, sizeof(struct buffer));
    fclose(f);
    close(fd);
    return 0;

}




/*

Al tener separado la insercion del nuevo dato del incremento del tope, la carrera critica sucede cuando el productor inserta un item nuevo, pero el CPU cambia de proceso
y por tanto, el consumidor consume no el tope de la pila, sino el tope anterior. 

Eso provoca que, si el produtor recupera CPU e inserta un nuevo elemento,  actualice el tope donde estaba el guion antes, provocando que el consumidor consuma el guión de nuevo.




*/