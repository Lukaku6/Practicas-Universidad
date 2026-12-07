#include <stdio.h>     
#include <stdlib.h>    
#include <unistd.h>    
#include <sys/wait.h>  




int main(void) {
   pid_t pid1, pid2; // Variables para almacenar los PID de los hijos
   int status;       // Variable para el estado de salida de los hijos
  
   // Crear el primer hijo
   pid1 = fork();
   if (pid1 < 0) {
       // Si fork falla, mostrar error y salir
       perror("fork");
       exit(EXIT_FAILURE);
   }
   if (pid1 == 0) {
       // Código que ejecuta el primer hijo obteniendo su pid y el pid de su padre
       printf("Hijo1: PID=%d, PPID=%d -> voy a salir en 1s (exit 42)\n", getpid(), getppid());
       sleep(1); // Espera 1 segundo
       exit(25); // Termina con código de salida 25
   }


   // Crear el segundo hijo cuando el primero ya murió.
   pid2 = fork();
   if (pid2 < 0) {
       // Si fork falla, mostrar error y salir
       perror("fork");
       exit(EXIT_FAILURE);
   }
   if (pid2 == 0) {
       // Código que ejecuta el segundo hijo
       printf("Hijo2: PID=%d, PPID=%d -> voy a dormir 20s (seré huérfano cuando el padre salga)\n", getpid(), getppid());
       sleep(20); // Duerme 20 segundos
       // Despues de los 20 segundos, ejecuta el comando ls en la terminal, si no lo hace se printea el error
       execlp("ls", "ls", "-l", (char *)NULL);
       printf("ERROR: execlp() falló. Este mensaje solo aparece si hubo error.\n");
       perror("execlp");
       exit(EXIT_FAILURE);
   }


   // Código que ejecuta el proceso padre
   printf("Padre: PID=%d -> creado h1=%d y h2=%d. Esperaré 5s antes de hacer wait()\n", getpid(), pid1, pid2);
   sleep(5); // El padre espera 5 segundos antes de esperar a los hijos


  


   //El padre espera a que termine uno de sus hijos
   //El status contiene información sobre cómo terminó el hijo, si fue de manera intencionada o de manera abrupta
   //si fue normal, el código de salida del hijo se puede obtener con WEXITSTATUS(status), y este será el número que
   //acompaña a exit() en el hijo
   pid_t w = wait(&status);
   if (w == -1) {
       //Si wait falla, mostrar error
       perror("wait");
   } else {
       //Si el hijo terminó normalmente
       //WIFEXITED(status) comprueba si el hijo terminó normalmente, el int code pasa a valer lo que devolvió el hijo en exit()
       if (WIFEXITED(status)) {
           int code = WEXITSTATUS(status); // Obtener el código de salida del hijo
           printf("Padre: wait() devolvió PID=%d. Código de salida del hijo: %d\n", w, code);
       } else {
           //El hijo no terminó normalmente
           printf("Padre: wait() devolvió PID=%d. El hijo no terminó normalmente.\n", w);
       }
   }
   sleep(5); //Espera 5 segundos para observar el estado del primer hijo


   //El padre informa que va a terminar
   printf("Padre: saliendo ahora. El otro hijo (si sigue vivo) quedará huérfano.\n");
   exit(0); //El padre termina
}

/*

Explicando en rasgos generales el comportamiento del programa:

Se crean 2 hijos a partir del padre, pero el primero debe morir antes de la creacion del segundo
El primero realiza su trabajo y queda zombie (eso se verifica al hacer el ps -Alf), hasta que lo recoge el padre.

El segundo hijo ejecuta UNICAMENTE su codigo debido al if (pid2 == 0), durmiendo 20 segundos.

El wait del padre bloquea al padre hasta que uno de sus hijos muere, en este caso el primero, del que con wexitstatus
podemos conocer con que estatus terminó este hijo. Posteriormente, ejecuta exit(0) del final del padre mata el proceso 
padre haciendo que el segundo hijo quede huerfano mientras esperaba

El segundo,al acabar esa espera de 20 segundos y de hacer el ls, por el exit de su padre (que sucedio antes), hace que
se quede huerfano acaba muriendo al ejecutar su correspondiente exit.


(hay una explicacion un poco mejor y mas detallada en el DOCS compartido con Marcos, pero esto es solo un comentario)

lo que sucede con el proceso zombie cuando su padre acaba la ejecución sin
ejecutar el wait (en caso de suprimirlo) es que, cuando el padre termina, el hijo se sale de la tabla de procesos

*/