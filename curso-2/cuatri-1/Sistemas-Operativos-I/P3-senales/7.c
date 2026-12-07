#include <stdio.h>      
#include <stdlib.h>     
#include <unistd.h>     
#include <signal.h>     
#include <wait.h>       
#include <math.h>       

//tenemos que definirlas como variables globales para que los manejadores de señales puedan acceder a ellas.

float resultado = 0;
unsigned int n = 0;

// Manejador de la señal SIGALRM 
// Esta función se ejecuta automáticamente cada vez que llega la señal SIGALRM,
// que ocurre cuando pasa el tiempo que hemos indicado con alarm(segundos).
static void alarmar(int sinal)
{
    // Calcula y muestra la raíz cuadrada de n usando pow(n, 0.5)
    printf("Resultado actual: %f (%u^½)\n", resultado, n);
    // Reprogramar la alarma dentro de un segundo para que vuelva a sonar, y no sea sobrescribido
    alarm(1);
}

// Manejador de la señal SIGUSR1
// Esta función se ejecuta cuando el proceso recibe la señal SIGUSR1.
// Su único propósito es mostrar un mensaje y terminar el programa limpiamente.
static void terminar(int sinal)
{
    printf("\nSeñal SIGUSR1 recibida. Terminando el programa...\n");
    exit(EXIT_SUCCESS); // Sale del programa de forma controlada
}

int main()
{
    
    if (signal(SIGALRM, alarmar) == SIG_ERR) 
    {
        printf("Error ao poñer a alarma\n");
        return EXIT_FAILURE;
    }

   
    if (signal(SIGUSR1, terminar) == SIG_ERR)
    {
        perror("Error al capturar SIGUSR1");
        return EXIT_FAILURE;
    }

    alarm(1);   // programa una señal SIGALRM dentro de 1 segundo

    // Bucle infinito
    // Este bucle nunca termina por sí solo.
    // Cada iteración programa una alarma para dentro de 1 segundo
    // y luego duerme durante 1 segundo.
    // Al pasar ese segundo, el sistema envía SIGALRM, se ejecuta alarmar(),
    // se imprime el valor, se incrementa n, y el ciclo continúa.
    for(;;)
    {
        // Calcular continuamente el resultado
        resultado = pow(n, 0.5);
        n++;
    }

    // (En la práctica nunca se llega aquí, porque el programa solo
    // termina al recibir SIGUSR1)
    return EXIT_FAILURE;
}