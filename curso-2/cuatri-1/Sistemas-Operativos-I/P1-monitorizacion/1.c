#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

int main() {
    const size_t TAM = 1000000000; 
    size_t total = 0;
    int iter = 0;

    while (1) {
        char *p = malloc(TAM);
        if (!p) {
            printf("Memoria agotada\n");
            break;
        }

        // Medimos tiempo antes de escribir
        struct timeval start, end;
        gettimeofday(&start, NULL);

        // Usamos la memoria escribiendo en ella
        memset(p, 0, TAM); // escritura de TAM bytes

        // Medimos tiempo después de escribir
        gettimeofday(&end, NULL);

        long seconds  = end.tv_sec  - start.tv_sec;
        long useconds = end.tv_usec - start.tv_usec;
        double elapsed = seconds + useconds / 1000000.0;

        // Calcular escrituras por segundo
        double writes_per_sec = TAM / elapsed;

        total += TAM;
        iter++;

        printf("Iteración %d: reservado %.2f MB en total\n", iter, total / (1024.0 * 1024.0));
        printf("   Tiempo escritura: %.6f s\n", elapsed);
        printf("   Escrituras en el bloque: %zu bytes\n", TAM);
        printf("   Escrituras por segundo: %.2f bytes/s (≈ %.2f MB/s)\n\n",
               writes_per_sec, writes_per_sec / (1024.0 * 1024.0));

        // Dormimos 1s para observar el crecimiento en el monitor del sistema
        sleep(1);
    }

    return 0;
}
