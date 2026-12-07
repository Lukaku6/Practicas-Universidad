#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/time.h>

// Manejador común de señales
void manejador(int sig) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    printf("[%.6f] Proceso %d recibió ", tv.tv_sec + tv.tv_usec / 1e6, getpid());

    if (sig == SIGUSR1)
        printf("SIGUSR1\n");
    else if (sig == SIGUSR2)
        printf("SIGUSR2\n");
}

int main() {
    pid_t pid_hijo, pid_nieto, pid_abuelo;
    struct sigaction sa;
    sigset_t mask, pendientes;

    // Configurar manejador de señales SIGUSR1 y SIGUSR2
    sa.sa_handler = manejador;
    sa.sa_flags = SA_RESTART;      // para reiniciar llamadas interrumpidas
    sigemptyset(&sa.sa_mask);

    sigaction(SIGUSR1, &sa, NULL);
    sigaction(SIGUSR2, &sa, NULL);

    // Crear proceso hijo H1
    pid_hijo = fork();

    if (pid_hijo < 0) {
        perror("Error al crear hijo");
        exit(EXIT_FAILURE);
    }

    if (pid_hijo == 0) {
        // Código del hijo H1
        pid_abuelo = getppid();
        pid_nieto = fork();

        if (pid_nieto < 0) {
            perror("Error al crear nieto");
            exit(EXIT_FAILURE);
        }

        if (pid_nieto == 0) {
            // Código del nieto N1
            sleep(1); // Espera breve antes de enviar señal
            struct timeval tv;
            gettimeofday(&tv, NULL);
            printf("[%.6f] Nieto (%d) -> enviando SIGUSR2 al abuelo (%d)\n",
                   tv.tv_sec + tv.tv_usec / 1e6, getpid(), pid_abuelo);
            kill(pid_abuelo, SIGUSR2);
            sleep(5);
            printf("Nieto (%d) termina con código 20\n", getpid());
            exit(20);
        } else {
            // Código del hijo H1
            sleep(1); // asegurarse de que el padre bloquee antes de enviar
            pid_t padre = getppid();
            struct timeval tv;
            gettimeofday(&tv, NULL);
            printf("[%.6f] Hijo (%d) -> enviando SIGUSR1 al padre (%d)\n",
                   tv.tv_sec + tv.tv_usec / 1e6, getpid(), padre);
            kill(padre, SIGUSR1);

            int status_nieto;
            waitpid(pid_nieto, &status_nieto, 0);
            if (WIFEXITED(status_nieto))
                printf("Hijo (%d): nieto terminó con código %d\n", getpid(), WEXITSTATUS(status_nieto));
            printf("Hijo (%d) termina con código 10\n", getpid());
            exit(10);
        }
    } 
    else {
        // Código del padre P
        struct timeval tv;

        //  Bloquear SIGUSR1 antes de que el hijo la envíe

        sigemptyset(&mask);//Inicializa un conjunto de señales vacío
    
        sigaddset(&mask, SIGUSR1); //Añade SIGUSR1 al conjunto de señales. Este set de señales se comporta como una cola cuando lleganç
        //varias. La primera en entrar será la primera en salir cuando se desbloquee. Por ahora, la unica señal en el conjunto es SIGUSR1.

        sigprocmask(SIG_BLOCK, &mask, NULL);//Bloquea todas las señales incluidas en 'mask' (en este caso, solo SIGUSR1)


        gettimeofday(&tv, NULL);
        printf("[%.6f] Padre (%d): bloqueando SIGUSR1 y esperando 5s\n", //segundos y microsegundos que han pasado desde 1/1/1970.
               tv.tv_sec + tv.tv_usec / 1e6, getpid());

        sleep(5); // durante este tiempo sen enviaran las señales, la de SIGUSR1 quedará pendiente y la otra se procesará


        //dormimos el proceso padre durante un tiempo suficiente para que el nieto envíe la señal SIGUSR2 antes de que se despierte y 
        //desbloquear la señal SIGUSR1 después de despertarse



        //  Comprobar si SIGUSR1 está pendiente
        sigpending(&pendientes);

        if (sigismember(&pendientes, SIGUSR1))
            printf("Padre: SIGUSR1 está pendiente (bloqueada)\n");
            /*

            sigpending() devuelve el conjunto de señales que fueron recibidas pero no procesadas (porque estaban bloqueadas).
            Entonces, si SIGUSR1 está pendiente, lo imprime.
            
            */

        else
            printf("Padre: SIGUSR1 no está pendiente\n");

        // Desbloquear SIGUSR1 (se procesará ahora)
        gettimeofday(&tv, NULL);
        printf("[%.6f] Padre (%d): desbloqueando SIGUSR1\n",
               tv.tv_sec + tv.tv_usec / 1e6, getpid());
        sigprocmask(SIG_UNBLOCK, &mask, NULL);             //se desbloquea SIGUSR1 en esta precisa linea, por lo que ya se recibe la señal

        // Esperar a que termine el hijo
        int status_hijo;
        waitpid(pid_hijo, &status_hijo, 0);  //esto se ejecutaría independientemente de si se ha recibido la señal o no.
        if (WIFEXITED(status_hijo))
            printf("Padre: hijo terminó con código %d\n", WEXITSTATUS(status_hijo));

        printf("Padre (%d): fin del programa.\n", getpid());
    }

    return 0;
}

/*

Es importante seguir el flujo de sucesos de los procesos, hijo y nieto esperan un segundo para que el padre
tenga tiempo para bloquear SIGUSR1 antes de que se envíen las señales. 

padre espera 5 segundos para que los hijos envien las señales y terminen antes de que el padre desbloquee la señal.

El hijo, como ha esperado un segundo, envía SIGUSR1 al padre pero ya tenía bloqueada la señal.

El nieto, como ha esperado 1 segundo, envía SIGUSR2 al abuelo (padre del hijo), que no la tiene bloqueada, por lo que se procesa inmediatamente.

el padre ha esperado 5 segundos, durante los cuales el hijo y el nieto han enviado sus señales.

Nieto acaba, por lo que hijo acaba, por lo que padre, tras desbloquear la señal, acaba


*/



/*

Explicacion de las funciones y de los campos de los nuevos tipos de dato estan recogidos en un documento docs personal para acabar de entender el codigo.

*/