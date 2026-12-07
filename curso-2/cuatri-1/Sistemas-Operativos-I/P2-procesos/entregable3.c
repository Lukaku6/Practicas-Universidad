#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <math.h>
#include <string.h>
#include <sys/time.h>

// Calcula la media de tan(sqrt(i)) para i en [inicio, fin)
double calcular_media(double inicio, double fin) {
    double suma = 0.0;
    for (int i = inicio; i < fin; i++) {
        suma += tan(sqrt((double)i));
    }
    return suma / (fin - inicio);
}

int main(int argc, char *argv[]) {
    // Comprobación de argumentos
    if (argc < 3) {
        printf("Uso: %s N P\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int N = atoi(argv[1]);      // Total de elementos
    int P = atoi(argv[2]);      // Número de procesos hijos para bloques
    pid_t padre = getpid();     // PID del proceso padre
    pid_t hijos[P + 2];         // Array para guardar los PID de los hijos
    int bloque = N / P;         // Tamaño de cada bloque
    int resto = N % P;          // Resto para el último bloque

    // Inicializa el archivo de resultados
    FILE *f = fopen("resultados.txt", "w");
    if (!f) {
        perror("Error al abrir archivo");
        exit(EXIT_FAILURE);
    }
    fprintf(f, "# Formato: TIPO INDICE MEDIA TIEMPO\n");
    fclose(f);

    // --- Crear los P hijos para los bloques ---
    for (int i = 0; i < P; i++) {
        if (getpid() == padre) {
            hijos[i] = fork();

            if (hijos[i] == 0) { // Código del hijo
                double inicio = i * bloque;
                double fin = inicio + bloque;
                if (i == P - 1) fin += resto; // El último hijo procesa el resto

                struct timeval start, end;
                gettimeofday(&start, NULL); // Marca de tiempo inicial
                double media = calcular_media(inicio, fin); // Calcula la media del bloque
                gettimeofday(&end, NULL);   // Marca de tiempo final
                double tiempo = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1e6;

                // Imprime y guarda el resultado del bloque
                printf("Hijo %d (PID %d): bloque [%.0f, %.0f), media = %.6f, tiempo = %.10f s\n",
                       i, getpid(), inicio, fin, media, tiempo);

                FILE *fw = fopen("resultados.txt", "a");
                fprintf(fw, "BLOQUE %d, PID %d, MEDIA %.8f, TIEMPO %.5f\n", i, getpid(), media, tiempo);
                fclose(fw);

                exit(EXIT_SUCCESS); // Termina el hijo
            }
        }
    }

    // --- Hijo P+2: cálculo completo directo ---
    if (getpid() == padre) {
        hijos[P + 1] = fork();

        if (hijos[P + 1] == 0) { // Código del hijo P+2
            struct timeval start, end;
            gettimeofday(&start, NULL); // Marca de tiempo inicial
            double media_total = calcular_media(0, N); // Calcula la media de todo el rango
            gettimeofday(&end, NULL);   // Marca de tiempo final
            double tiempo = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1e6;

            // Imprime y guarda el resultado global directo
            printf("Hijo P+2 (PID %d): cálculo completo [0, %d), media = %.6f, tiempo = %.10f s\n",
                   getpid(), N, media_total, tiempo);

            FILE *fw = fopen("resultados.txt", "a");
            fprintf(fw, "P2 - %.8f %.5f\n", media_total, tiempo);
            fclose(fw);

            exit(EXIT_SUCCESS); // Termina el hijo
        }
    }

    // Espera a que terminen los P hijos de bloques
    for (int i = 0; i < P; i++) {
        waitpid(hijos[i], NULL, 0);
    }

    // --- Hijo P+1: combina los resultados de los bloques ---
    if (getpid() == padre) {
        hijos[P] = fork();
        sleep(1); // Espera para asegurar que los resultados estén escritos

        if (hijos[P] == 0) { // Código del hijo P+1
            struct timeval start, end;
            gettimeofday(&start, NULL); // Marca de tiempo inicial

            FILE *fr = fopen("resultados.txt", "r");
            if (!fr) { perror("Error leyendo archivo"); exit(EXIT_FAILURE); }

            double suma = 0.0;
            int cuenta = 0;
            char tipo[20];
            char linea[256];

            // Lee cada línea y suma las medias de los bloques
            while (fgets(linea, sizeof(linea), fr)) {
                if (sscanf(linea, "%s", tipo) == 1 && strcmp(tipo, "BLOQUE") == 0) {
                    int idx, pid;
                    double media_local, tiempo_local;
                    if (sscanf(linea, "BLOQUE %d, PID %d, MEDIA %lf, TIEMPO %lf", &idx, &pid, &media_local, &tiempo_local) == 4) {
                        suma += media_local;
                        cuenta++;
                    }
                }
            }
            fclose(fr);

            // Calcula la media global combinada
            double media_global = (cuenta > 0) ? suma / cuenta : 0.0; 
            gettimeofday(&end, NULL); // Marca de tiempo final
            double tiempo = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1e6;

            // Imprime y guarda el resultado combinado
            printf("Hijo P+1 (PID %d): media combinada = %.10f, tiempo = %.10f s\n",
                   getpid(), media_global, tiempo);

            FILE *fw = fopen("resultados.txt", "a");
            fprintf(fw, "P1 - %.8f %.5f\n", media_global, tiempo);
            fclose(fw);

            exit(EXIT_SUCCESS); // Termina el hijo
        }
    }

    // Espera a los hijos P+1 y P+2
    for (int i = P; i < P + 2; i++) {
        waitpid(hijos[i], NULL, 0);
    }

    // --- Lectura final por el padre ---
    FILE *fres = fopen("resultados.txt", "r");
    if (!fres) {
        perror("Error abriendo archivo final");
        exit(EXIT_FAILURE);
    }

    double media_p1 = 0.0, media_p2 = 0.0;
    rewind(fres);  // Por si acaso

    char linea_final[256];
    // Busca las líneas de P1 y P2 para mostrar los resultados finales
    while (fgets(linea_final, sizeof(linea_final), fres)) {
        double media_val, tiempo_val;
        if (sscanf(linea_final, "P1 - %lf %lf", &media_val, &tiempo_val) == 2)
            media_p1 = media_val;
        else if (sscanf(linea_final, "P2 - %lf %lf", &media_val, &tiempo_val) == 2)
            media_p2 = media_val;
    }

    fclose(fres);

    // Imprime el resumen final
    printf("\n--- RESULTADOS FINALES ---\n");
    printf("Media combinada (P+1): %.8f\n", media_p1);
    printf("Media total directa (P+2): %.8f\n", media_p2);
    printf("Diferencia absoluta: %.10f\n", fabs(media_p1 - media_p2));
    printf("\nConsulta 'resultados.txt' para ver los detalles y tiempos de todos los hijos.\n");

    return 0;
}


// En el resultado se puede observar que el tiempo del hijo P+2 es mayor que el del P+1 cuando N es muy grande, ya que el P+2 calcula todo de nuevo,
// mientras que el P+1 solo combina resultados ya calculados.
// Para valores pequeños de N, el P+2 puede ser más rápido, ya que leer varias lineas y combinarlas puede llevar más tiempo que calcular para un N pequeño.
// A más N, más aumenta P+2 respecto a P+1, ya que el tiempo de lectura y combinación en P+1 es casi constante y el cálculo en P+2 crece con N.
// A más P, más aumenta P+1, ya que tiene que leer más líneas y hacer más sumas, mientras que P+2 no se ve afectado por P.

