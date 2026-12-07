#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

int main() {
    
    struct timeval inicio, fin;
    gettimeofday(&inicio, NULL);

    FILE *f = fopen("4.txt", "w");
    if (!f) {
        perror("No se pudo abrir el archivo");
        return 1;
    }

    const int ITERACIONES = 100000000; 
    unsigned long long count = 0;

   

    for (int i = 0; i < ITERACIONES; i++) {
        fprintf(f, "%d\n", i); // escritura
        count++;
    }

    
    fclose(f);

    gettimeofday(&fin, NULL);
    long segundos=fin.tv_sec - inicio.tv_sec;
    long microsegundos=fin.tv_usec - inicio.tv_usec; 

    if (microsegundos<0) {
        microsegundos+=1000000;
        segundos--;
    }
    double tiempo = segundos+microsegundos/1000000.0;
    printf("Tiempo total: %.2f segundos\n", tiempo);
    printf("Operaciones por segundo: %.2f\n", count / tiempo);

    return 0;
}
