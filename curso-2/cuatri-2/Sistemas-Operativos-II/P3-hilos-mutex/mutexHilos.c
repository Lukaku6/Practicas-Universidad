#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define N 10
#define iteraciones 80

FILE *f;

// Buffer FIFO (cola circular)
struct buffer {
    int cola[N];
    int inicio;
    int fin;
    int contador;
};

struct buffer b;

// Mutex y variables de condición
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condc = PTHREAD_COND_INITIALIZER; // consumidor espera
pthread_cond_t condp = PTHREAD_COND_INITIALIZER; // productor espera

int suma_productor = 0;
int suma_consumidor = 0;


// Produce un entero del fichero
int produce_item() {
    int c;
    if (fscanf(f, "%d", &c) != 1)
        return -1;
    suma_productor += c;
    return c;
}


// Inserta en FIFO
void insert_item(int c) {
    b.cola[b.fin] = c;
    printf("Productor ha insertado: %d\n", c);
    b.fin = (b.fin + 1) % N;
}


// Extrae de FIFO
int remove_item() {
    int c = b.cola[b.inicio];
    b.cola[b.inicio] = 0;
    printf("Consumidor ha consumido: %d\n", c);
    b.inicio = (b.inicio + 1) % N;
    return c;
}


// Consume sumando
void consume_item(int c) {
    suma_consumidor += c;
    printf("Consumidor ha procesado: %d\n", c);
}


// ---------------- PRODUCTOR ----------------
void *productor(void *arg) {

    for (int i = 0; i < iteraciones; i++) {

        int item = produce_item();
        if (item == -1) break;

        // sleeps fuera de región crítica
        if (i > 30 && i < 60) sleep(2);
        if (i > 60) sleep(rand() % 4);

        pthread_mutex_lock(&mutex);

        // Esperar si buffer lleno
        while (b.contador == N) {
            pthread_cond_wait(&condp, &mutex);
        }

        insert_item(item);
        sleep(1); // aumentar región crítica
        b.contador++;

        pthread_cond_signal(&condc); // avisar al consumidor
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}


// ---------------- CONSUMIDOR ----------------
void *consumidor(void *arg) {

    for (int i = 0; i < iteraciones; i++) {

        // sleeps fuera de región crítica
        if (i < 30) sleep(3);
        if (i > 60) sleep(rand() % 4);

        pthread_mutex_lock(&mutex);

        // Esperar si buffer vacío
        while (b.contador == 0) {
            pthread_cond_wait(&condc, &mutex);
        }

        int item = remove_item();
        sleep(1); // aumentar región crítica
        b.contador--;

        pthread_cond_signal(&condp); // avisar al productor
        pthread_mutex_unlock(&mutex);

        consume_item(item);
    }

    return NULL;
}


// ---------------- MAIN ----------------
int main() {

    srand(time(NULL));

    f = fopen("numeros.txt", "r");
    if (f == NULL) {
        perror("Error abriendo fichero");
        exit(EXIT_FAILURE);
    }

    b.inicio = 0;
    b.fin = 0;
    b.contador = 0;

    for (int i = 0; i < N; i++)
        b.cola[i] = 0;

    pthread_t hilo_productor, hilo_consumidor;

    pthread_create(&hilo_productor, NULL, productor, NULL);
    pthread_create(&hilo_consumidor, NULL, consumidor, NULL);

    pthread_join(hilo_productor, NULL);
    pthread_join(hilo_consumidor, NULL);

    fclose(f);

    printf("\nSuma productor: %d\n", suma_productor);
    printf("Suma consumidor: %d\n", suma_consumidor);

    return 0;
}

//pthread_cond_signal se encarga de despertar a un hilo q este esperando la condicion

//pthread_cond_wait se encarga de bloquear el hilo hasta que se cumpla la condicion.

//entre ellos funcionan de la siguiente forma, cuando el productor inserta un item, llama a pthread_cond_signal para avisar al consumidor que hay un item disponible. 
//Si el consumidor esta esperando en pthread_cond_wait, se despertara y podra consumir el item.

//Si no esta esperando. el consumidor seguira su ejecucion normal, y cuando llegue a pthread_cond_wait, se bloqueara hasta que el productor inserte un nuevo item y 
//llame a pthread_cond_signal. 