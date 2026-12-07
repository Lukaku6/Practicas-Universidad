#include <stdio.h>
#include <math.h>
#include <time.h>
#include <sys/time.h>

int main() {
    struct timeval inicio, fin;
    
    double x = 1.0001;
    unsigned long long count = 0;
    int i = 0;
    gettimeofday(&inicio, NULL);
    while (i<1000000000) {
        // operaciones que "quemen" CPU
        x = x + 0.000001;
        x = sqrt(x);

        count++;
        i++;
    }
    gettimeofday(&fin, NULL);
    long segundos=fin.tv_sec - inicio.tv_sec;
    long microsegundos=fin.tv_usec - inicio.tv_usec; 

    if (microsegundos<0) {
        microsegundos+=1000000;
        segundos--;
    }
    double tiempo = segundos+microsegundos/1000000.0;
    printf("Tiempo total: %.2f segundos\n", tiempo);


    return 0;
}
 //para compilar y obtener el ensamblador, hay que usar el -S dps de gcc nombre.c

 //\n para vaciar buffer y hacer el flush