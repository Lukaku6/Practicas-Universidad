#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>
#include <math.h>
#include <sched.h>

#define NUM_HILOS 8           // número total de hilos
#define ITERACIONES 100000000 // nº de puntos a generar por hilo 10 elevado a 8
#define YIELD_CADA 10   // cada cuántas iteraciones llama a sched_yield

// Estructura con datos del resultado de cada hilo
typedef struct {
    int id;
    int tipo;                // 0 = competitivo, 1 = generoso
    double pi_aprox;
    double tiempo;
} ResultadoHilo;

// Función para obtener el tiempo actual en segundos
double tiempo_actual() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1e6;
}

// Función que ejecutará cada hilo
void *calcular_pi(void *arg) {
    ResultadoHilo *res = (ResultadoHilo *)arg;
    unsigned int seed = res->id * 1024; // semilla diferente por hilo para generar numeros diferentes
    long dentro = 0;
    double inicio = tiempo_actual(); //iniciamos a cronometrar aqui para cada llamada de la funcion.

    for (long i = 0; i < ITERACIONES; i++) {

        double x = rand_r(&seed) / (double)RAND_MAX;//Al dividir por RAND_MAX, normalizamos para obtener valores entre 0.0 y 1.0
        //ya que la funcion rand_r devuelve un numero entre 0 y RAND_MAX

        double y = rand_r(&seed) / (double)RAND_MAX;

        if (x * x + y * y <= 1.0) //verifico si cayó dentro, es decir, si cumplio la condicion matematica del circulo
            dentro++;

        // Los hilos generosos ceden CPU cada cierto número de iteraciones
        //si son de tipo generoso(impar) y hemos llegado a una iteracion multiplo de YIELD_CADA, cedemos la CPU con llamada a sched_yield
        if (res->tipo == 1 && i % YIELD_CADA == 0)
            sched_yield();
    }

    double fin = tiempo_actual(); //finalizamos el cronometro aqui para cada llamada de la funcion. y guardamos el tiempo en la struct.
    res->tiempo = fin - inicio; //como segundos desde 1/1/1970 restados, da los segundos que pasaron entre inicio y fin
    res->pi_aprox = 4.0 * dentro / ITERACIONES;//ademas del tiempo, guardamos la aproximacion obtenida de pi en la struct

    pthread_exit(NULL);
}

int main() {

    printf("%d",getpid());//para que espere 15 segundos antes de empezar a ejecutar, asi me da tiempo a lanzar el monitor de recursos y ver la CPU

    sleep(6);

    pthread_t hilos[NUM_HILOS]; //array de identificadores de hilos

    ResultadoHilo resultados[NUM_HILOS]; //de cada hilo guardo su resultado en esta struct pq necesito almacenar muchos datos diversos

//evidentemente, como necesito varios hilos, necesito un array de structs, pq necesito una struct por cada hilo.

    printf("\n Iniciando cálculo de pi con %d hilos, siendo pares competitivos e impares generosos.\n", NUM_HILOS);

    // Crear los hilos
    for (int i = 0; i < NUM_HILOS; i++) {
        resultados[i].id = i;
        resultados[i].tipo = (i % 2 == 1); // impares = generosos
        pthread_create(&hilos[i], NULL, calcular_pi, &resultados[i]); //4º argumento me permite que la funcion del hilo reciba datos de indice y forma de actuar
    }

    // Esperar a que todos terminen
    for (int i = 0; i < NUM_HILOS; i++) { //sabemos que bloqueamos todos pq en este caso queremos que el main espere a que todos terminen para luego mostrar resultados
        pthread_join(hilos[i], NULL);
    }

    // Ordenar resultados por tiempo bubble sort. Seria mas eficiente el bubble sort con while pero funciona igual
    for (int i = 0; i < NUM_HILOS - 1; i++) {
        for (int j = i + 1; j < NUM_HILOS; j++) {
            if (resultados[i].tiempo > resultados[j].tiempo) {
                ResultadoHilo temp = resultados[i];
                resultados[i] = resultados[j];
                resultados[j] = temp;
            }
        }
    }

    // Mostrar resultados ordenados
    printf("\n Resultados ordenados por tiempo de ejecución:\n");

    printf("| Hilo | Tipo         | Tiempo (s) | pi aproximado |\n");
    for (int i = 0; i < NUM_HILOS; i++) {
        printf("| %4d | %-12s | %10.3f | %.8f |\n", //alinearlo con campos se hace con los numeros
               resultados[i].id,
               resultados[i].tipo ? "Generoso" : "Competitivo",
               resultados[i].tiempo,
               resultados[i].pi_aprox);
    }

    return 0;
}


//cuanto más bajo sea el valor de YIELD_CADA, más generoso será el hilo, ya que cederá la CPU con más frecuencia, cada menos iteraciones

//eso tiene un impacto mmuy importante en el tiempo, como se puede ver posteriormente en los resultados obtenidos.

