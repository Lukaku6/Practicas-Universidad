/*
ENTREGABLE 2 - Problema de Basilea

Observaciones sobre hilos vs cores:
- Si H > número de cores: El sistema operativo hace time-slicing, repartiendo tiempo de CPU entre hilos
- Esto puede generar sobrecarga por cambio de contexto y reducir el rendimiento
- El mejor rendimiento generalmente se obtiene con H = número de cores físicos
- Con H excesivo, el tiempo de paralelización puede ser mayor que el secuencial
- Esto se debe a que el sistema gasta tiempo haciendo cambios de contexto.
*/

/*

APARTADO B 
lscpu
nproc

*/

//EJECUCIÓN: gcc -o 6 6.c -lpthread -lm, el -lpthread es para hilos y -lm para la librería matemática
//top o htop para ver uso de CPU y cores durante la ejecución

#include <stdio.h>       
#include <stdlib.h>      
#include <pthread.h>     
#include <math.h>        
#include <time.h>       
#include <sys/time.h>    // Para gettimeofday()

#define N 1000000000LL  
#define H 8             // Número de hilos 
#define M_PI 3.14159265358979323846 

// APARTADO e  Array global para almacenar sumas parciales de cada hilo
double sumas_parciales[H];  // Cada hilo guarda su resultado aquí

// Función que ejecuta cada hilo - versión CORREGIDA
void* Hilos(void* arg) {
    int id_hilo = *(int*)arg;  // Convertir argumento a ID del hilo
    long long iteraciones_por_hilo = N / H;
    long long sobrantes = N % H;
    
    // APARTADO c  Calcular rango de iteraciones para este hilo
    long long inicio, fin;
    
    if (id_hilo == 0) {
        // Primer hilo se lleva las iteraciones sobrantes
        inicio = 1;
        fin = iteraciones_por_hilo + sobrantes;
    } else {
        // Los demás hilos toman su bloque correspondiente
        inicio = id_hilo * iteraciones_por_hilo + sobrantes +1; //OJO, EL MAS 1 ES CLAVE PARA QUE HAGA TODAS LAS ITERACIONES.
        fin = (id_hilo + 1) * iteraciones_por_hilo + sobrantes;
    }
    
    double suma_local = 0.0;
    
    // Bucle que procesa desde inicio hasta fin-1 (igual que el código que funciona)
    for (long long n = inicio; n <= fin; n++) {
        // APARTADO (a): usar pow en doble precisión para calcular n²
        suma_local += 1.0 / pow(n, 2);  // Acumular en variable LOCAL del hilo
    }
    /*
     COMPROBACIÓN del número total de iteraciones:
     Para verificar que el reparto es correcto, se puede cambiar
     temporalmente esta línea por:
     suma_local += 1;
    
     Luego, al sumar todos los hilos, el resultado debe ser igual a N (= 1e9).
    */
     
    //Guardar resultado en array global
    sumas_parciales[id_hilo] = suma_local;
    
    pthread_exit(NULL);  // Terminar hilo correctamente
}

double calcusecuencial() {
    double total = 0.0;  // Variable para acumular suma total
    
    // Bucle secuencial de 1 a N
    for (long long n = 1; n < N; n++) {
        total += 1.0 / pow(n, 2);  // Mismo cálculo que en versión paralela
    }
    return total; 
}

int main() {
    pthread_t idHilos[H]; // Array para almacenar identificadores de hilos
    int ids_hilos[H];     // Array para IDs de hilos (como en el código que funciona)
    
    struct timeval start, end;  // Para medición precisa de tiempo
    double tiempo_paralelo, tiempo_secuencial;
    
    // APARTADO d  Crear hilos
    gettimeofday(&start, NULL);  // Iniciar medición tiempo paralelo
    
    for (int j = 0; j < H; j++) {
        ids_hilos[j] = j;  // Asignar ID a cada hilo
        pthread_create(&idHilos[j], NULL, Hilos, &ids_hilos[j]);
        
        //idHilos[j] es la variable donde se guarda el ID del hilo j
        // &ids_hilos[j] es la dirección de memoria del ID del hilo j
    }
    
    // Esperar a que todos los hilos terminen
    for (int j = 0; j < H; j++) {
        pthread_join(idHilos[j], NULL);
    }
    
    gettimeofday(&end, NULL);  // Finalizar medición tiempo paralelo
    tiempo_paralelo = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1e6;
    
    // APARTADO e  Sumar todas las contribuciones de los hilos
    double paralela_suma = 0.0;
    for (int j = 0; j < H; j++) {
        paralela_suma += sumas_parciales[j];  // Sumar todas las contribuciones
        // Cada sumas_parciales[j] contiene la suma parcial calculada por el hilo j
    }
    
    // APARTADO f  Calcular versión secuencial para comparación
    gettimeofday(&start, NULL);  // Iniciar medición tiempo secuencial
    double secuencial_sum = calcusecuencial();  // Calcular versión secuencial
    gettimeofday(&end, NULL);    // Finalizar medición tiempo secuencial
    tiempo_secuencial = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1e6;
    
    // Valor exacto para comparación - pi²/6
    double valor_exacto = (M_PI * M_PI) / 6.0;
    

    printf("Iteraciones: %lld, Hilos: %d\n\n", N, H);
    
    printf("APROXIMACIONES:\n");
    printf("Paralela:    %.15f\n", paralela_suma);
    printf("Secuencial:  %.15f\n", secuencial_sum);
    printf("Exacto:      %.15f\n\n", valor_exacto);
    
    printf("DIFERENCIAS:\n");
    printf("Paralela vs Secuencial:  %e\n", fabs(paralela_suma - secuencial_sum));
    //%e es para notación científica
    printf("Paralela vs Exacto:      %e\n", fabs(paralela_suma - valor_exacto));
    printf("Secuencial vs Exacto:    %e\n\n", fabs(secuencial_sum - valor_exacto));
    
    printf("TIEMPOS:\n");
    printf("Paralelo:   %.6f segundos\n", tiempo_paralelo);
    printf("Secuencial: %.6f segundos\n", tiempo_secuencial);
    
    double ahorro = tiempo_secuencial - tiempo_paralelo;
    if (ahorro > 0) {
        printf("Ahorro:     %.6f segundos (%.1f%% más rápido)\n", 
               ahorro, (ahorro / tiempo_secuencial) * 100);
    } else {
        printf("Overhead:   %.6f segundos (%.1f%% más lento)\n", 
               -ahorro, (-ahorro / tiempo_secuencial) * 100);
    }
    
    return 0;
}