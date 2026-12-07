#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define N 10
#define iteraciones 80

// TMB hay que compilar con -pthread

FILE *f;

// El buffer ahora es FIFO (cola circular)
struct buffer {
    int cola[N];
    int inicio;
    int fin;
    int contador;
};

int suma_productor = 0;
int suma_consumidor = 0;

struct buffer b;


// Lee un entero del fichero
int produce_item() {
    int c;

    if (fscanf(f, "%d", &c) != 1)
        return -1; // fin de fichero

    suma_productor += c; // suma del productor
    return c;
}


// Inserta en FIFO
void insert_item(int c) {

    b.cola[b.fin] = c;
    printf("Productor ha insertado: %d\n", c);
    b.contador++;

    b.fin = (b.fin + 1) % N;
    
}


// Saca de FIFO
int remove_item() {

    int c = b.cola[b.inicio];
    b.cola[b.inicio] = 0;

    b.contador--;

    printf("Consumidor ha consumido: %d\n", c);

    b.inicio = (b.inicio + 1) % N;
    

    return c;
}


// Consume sumando
void consume_item(int c) {
    suma_consumidor += c;
    printf("Consumidor ha procesado: %d\n", c);
}


// Funcion del thread productor
void *productor(void *arg) {

    for (int i = 0; i < iteraciones; i++) {

        int item = produce_item();
        if (item == -1) break;

        // espera activa
        while (b.contador == N);

        
        //region critica
        insert_item(item);
        sleep(0.2); //aumentamos region critica
        b.fin++;
        
    }

    return NULL;
}


// Funcion del thread consumidor
void *consumidor(void *arg) {

    for (int i = 0; i < iteraciones; i++) {

        // espera activa 
        while (b.contador == 0);

        int item = remove_item();

        sleep(0.5);  //aumentamos region critica
        b.inicio++;
        consume_item(item);

    }

    return NULL;
}


int main() {

    srand(time(NULL));

    f = fopen("numeros.txt", "r");
    if (f == NULL) {
        perror("Error abriendo fichero");
        exit(EXIT_FAILURE);
    }

    // Inicialización buffer
    b.inicio = 0;
    b.fin = 0;
    b.contador = 0;

    for (int i = 0; i < N; i++)
        b.cola[i] = 0;

    pthread_t hilo_productor, hilo_consumidor;

    pthread_create(&hilo_productor, NULL, productor, NULL);
    sleep(1);
    pthread_create(&hilo_consumidor, NULL, consumidor, NULL);

    pthread_join(hilo_productor, NULL);
    pthread_join(hilo_consumidor, NULL);

    fclose(f);

    printf("\nSuma productor: %d\n", suma_productor);
    printf("Suma consumidor: %d\n", suma_consumidor);

    return 0;
}