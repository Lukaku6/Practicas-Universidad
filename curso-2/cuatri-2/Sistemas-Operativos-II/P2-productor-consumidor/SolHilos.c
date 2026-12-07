#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <semaphore.h>
#include <pthread.h>

#define N 10
#define iteraciones 80



//TMB hay que compilar con -pthread

//PRODUCTOR Y CONSUMIDOR EN MISMO PROGRAMA PORQUE LOS HILOS COMPARTEN ESPACIO DE MEMORIA. ESO TMB NOS PERMITE SUPRIMIR EL MAPA DE MEMORIA COMPARTIDO

FILE *f;

// El buffer ya no necesita mmap, es una variable global compartida por los threads
struct buffer {
    char pila[N];
    int tope;
};

struct buffer b;

// Los semaforos tampoco necesitan sem_open, se inicializan con sem_init
sem_t mutex;
sem_t vacias;
sem_t llenas;

// Contadores del productor
int counterA_prod, counterE_prod, counterI_prod, counterO_prod, counterU_prod;

// Contadores del consumidor
int counterA_cons, counterE_cons, counterI_cons, counterO_cons, counterU_cons;


char produce_item() {
    char c = fgetc(f);
    if (c == EOF) return 0;

    switch(c) {
        case 'a': case 'A': counterA_prod++; break;
        case 'e': case 'E': counterE_prod++; break;
        case 'i': case 'I': counterI_prod++; break;
        case 'o': case 'O': counterO_prod++; break;
        case 'u': case 'U': counterU_prod++; break;
    }
    printf("Productor ha producido: %c\n", c);
    return c;
}

void insert_item(char c) {

    //accedo con . porque es una variable global, no un puntero a memoria compartida. Esto es posible pq los threads comparten espacio de memoria

    //esto antes no era posible pq para trabajar con el mapa de memoria proyectado, solo se accede a el mediante punteros

    b.pila[b.tope+1] = c;
    printf("Productor ha insertado: %c\n", c);
}

char remove_item() {
    char c = b.pila[b.tope];
    b.pila[b.tope] = '-';
    printf("Consumidor ha consumido: %c\n", c);
    return c;
}

void consume_item(char c) {
    switch(c) {
        case 'a': case 'A': counterA_cons++; break;
        case 'e': case 'E': counterE_cons++; break;
        case 'i': case 'I': counterI_cons++; break;
        case 'o': case 'O': counterO_cons++; break;
        case 'u': case 'U': counterU_cons++; break;
    }
    printf("Consumidor ha procesado: %c\n", c);
}


// Funcion del thread productor
void *productor(void *arg) {
    for (int i = 0; i < iteraciones; i++) {

        if (i > 30 && i < 60) sleep(2);  // productor lento
        if (i > 60) sleep(rand() % 4);   // aleatorio

        char item = produce_item();
        if (item == 0) break;  

        sem_wait(&vacias);
        sem_wait(&mutex);

        // Región crítica
        insert_item(item);
        b.tope++;

        sem_post(&mutex);
        sem_post(&llenas);
    }

    printf("Cantidad de vocales A: %d\n", counterA_prod);
    printf("Cantidad de vocales E: %d\n", counterE_prod);    
    printf("Cantidad de vocales I: %d\n", counterI_prod);
    printf("Cantidad de vocales O: %d\n", counterO_prod);
    printf("Cantidad de vocales U: %d\n", counterU_prod);

    return NULL;
}

// Funcion del thread consumidor
void *consumidor(void *arg) {
    for (int i = 0; i < iteraciones; i++) {

        if (i < 30) sleep(2);           // consumidor lento
        if (i > 60) sleep(rand() % 4);  // aleatorio

        sem_wait(&llenas);
        sem_wait(&mutex);

        // Región crítica
        char item = remove_item();
        b.tope--;

        sem_post(&mutex);
        sem_post(&vacias);

        consume_item(item);
    }

    printf("Cantidad de vocales A: %d\n", counterA_cons);
    printf("Cantidad de vocales E: %d\n", counterE_cons);    
    printf("Cantidad de vocales I: %d\n", counterI_cons);
    printf("Cantidad de vocales O: %d\n", counterO_cons);
    printf("Cantidad de vocales U: %d\n", counterU_cons);


    return NULL;
}


int main() {
    srand(time(NULL));

    f = fopen("letra.txt", "r");
    if (f == NULL) {
        perror("Error abriendo fichero");
        exit(EXIT_FAILURE);
    }

    b.tope = -1;

    // sem_init en lugar de sem_open porque los threads comparten memoria
    // el segundo argumento 0 indica que el semaforo es compartido entre threads, no procesos
    sem_init(&mutex,  0, 1);  // 1 = región crítica libre
    sem_init(&vacias, 0, N);  // N = todas las posiciones vacías
    sem_init(&llenas, 0, 0);  // 0 = ninguna posición llena

    pthread_t hilo_productor, hilo_consumidor;

    pthread_create(&hilo_productor,  NULL, productor,  NULL);
    pthread_create(&hilo_consumidor, NULL, consumidor, NULL);

    // Esperamos a que ambos threads terminen antes de continuar
    pthread_join(hilo_productor,  NULL);
    pthread_join(hilo_consumidor, NULL);

    // sem_destroy en lugar de sem_close/sem_unlink
    sem_destroy(&mutex);
    sem_destroy(&vacias);
    sem_destroy(&llenas);

    fclose(f);
    return 0;
}