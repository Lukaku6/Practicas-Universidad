#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Variable global
int global = 10;

void main(int argc, char *argv[])
{
    printf("Hola Mundo (pid:%d)\n", (int) getpid());
    printf("Mi id de usuario es %d\n",getuid());
    printf("El id de mi padre es %d\n",getppid());
    printf("Mi id de grupo es %d\n",getgid());
    printf("Mi id de usuario efectivo es %d\n",geteuid());

    char *path = getenv("PATH");
   if (path != NULL) {
       printf("El valor de la variable de entorno PATH es:\n%s\n", path);
   } else {
       printf("La variable de entorno PATH no está definida.\n");
   }

    // Variables locales
    int local = 20;
    
    // Variable dinámica
    int *dinamica = malloc(sizeof(int));
    *dinamica = 30;

    printf("\n ANTES DEL FORK \n\n");
    printf("Variable global: Valor: %d, Dirección: %p\n", global, &global);
    printf("Variable local: Valor: %d, Dirección: %p\n", local, &local);
    printf("Variable dinámica: Valor: %d, Dirección: %p\n", *dinamica, dinamica);

    printf("\n Abro archivo txt \n\n");
    
    // ABRIR ARCHIVO ANTES DEL FORK
    FILE *archivo = fopen("1.txt", "r");
    if (archivo == NULL) {
        fprintf(stderr, "Error: No se pudo abrir el archivo 1.txt\n");
        exit(1);
    }
    printf("Archivo abierto correctamente.");

    int hijo1 = fork();
    if (hijo1 < 0) {
        fprintf(stderr, "Error en el fork\n");
        fclose(archivo); // Cerrar archivo antes de salir
        exit(1);
    } else {
        int x;

        printf("pelea de scanf\n");
        scanf("%d", &x);

        printf("\n DESPUÉS DEL FORK (pid:%d) \n\n", (int) getpid());
        sleep(1);
        
        if (hijo1 == 0) {
            // Proceso HIJO
            printf("Hola, soy el hijo (pid:%d) \n", (int) getpid());
            printf("Variable global: Valor: %d, Dirección: %p\n", global, &global);
            printf("Variable local: Valor: %d, Dirección: %p\n", local, &local);
            printf("Variable dinámica: Valor: %d, Dirección: %p\n", *dinamica, dinamica);
            
            // LEER PRIMERA LÍNEA DEL ARCHIVO EN EL HIJO
            printf("\n--- HIJO leyendo archivo ---\n");
            char linea[256];
            if (fgets(linea, sizeof(linea), archivo) != NULL) {
                printf("Hijo - Primera línea del archivo: %s", linea);
            } else {
                printf("Hijo - Error leyendo el archivo\n");
            }
            
            // Modificar variables en el hijo
            global = 100;
            local = 200;
            *dinamica = 400;
            
            printf("DESPUÉS de modificar en el hijo:\n\n");
            printf("Variable global: Valor: %d, Dirección: %p\n", global, &global);
            printf("Variable local: Valor: %d, Dirección: %p\n", local, &local);
            printf("Variable dinámica: Valor: %d, Dirección: %p\n\n", *dinamica, dinamica);

            printf("valor escaneado hijo: %d\n\n", x);
            
            // CERRAR ARCHIVO EN EL HIJO
            fclose(archivo);
            printf("Hijo - Archivo cerrado\n");
            
        } else {
            // Proceso PADRE
            printf("Hola, soy el padre de %d (pid:%d) \n", hijo1, (int) getpid());
            printf("Variable global: Valor: %d, Dirección: %p\n", global, &global);
            printf("Variable local: Valor: %d, Dirección: %p\n", local, &local);
            printf("Variable dinámica: Valor: %d, Dirección: %p\n", *dinamica, dinamica);
            
            // El padre también puede leer el archivo si quiere
            // Pero para este ejemplo, solo el hijo lo lee
            
            // Esperar un poco para que el hijo modifique sus variables primero
            sleep(2);
            
            printf("Variable global: Valor: %d, Dirección: %p\n", global, &global);
            printf("Variable local: Valor: %d, Dirección: %p\n", local, &local);
            printf("Variable dinámica: Valor: %d, Dirección: %p\n", *dinamica, dinamica);
            
            // Modificar en el padre también
            global = 500;
            local = 600;
            *dinamica = 800;
            
            printf("DESPUÉS de modificar en el padre:\n\n");
            printf("Variable global: Valor: %d, Dirección: %p\n", global, &global);
            printf("Variable local: Valor: %d, Dirección: %p\n", local, &local);
            printf("Variable dinámica: Valor: %d, Dirección: %p\n\n", *dinamica, dinamica);

            printf("valor escaneado padre: %d\n\n", x);
            
            // CERRAR ARCHIVO EN EL PADRE
            fclose(archivo);
            printf("Padre - Archivo cerrado\n");
        }
    }
    
    // Liberar memoria (cada proceso tiene su propia copia del puntero)
    free(dinamica);
}

/*conclusiones:

2.) como podemos observar en las impresiones, las posiciones de memoria de las variables del padre y del hijo son las mismas pq
esas variables se esncuentran en memoria virtual pero son realmente variables "fisicamente" distintas, y eso se verifica 
en el momento en el que modificamos las variables en el padre y en el hijo, ya que los cambios que se hacen en uno no afectan al otro.
Los sleep son clave para mantener un orden en las impresiones y que se pueda observar claramente lo que sucede.

3.) Aqui se observa que ambos procesos se pelean por ser los primeros en ejecutar el scanf, y el que gana es el que logra escanear 
primero. Si el padre gana, el hijo queda esperando a que el padre termine de escanear para luego escanear el suyo, y viceversa. Podemos 
verificar quien gano si introducimos valores distintos (p.e 1 y 2) y vemos cual imprime el padre y cual el hijo, pq sabremos cual de 
los dos leyó primero. Podeos condicionar quien lee primero con sleep, pero en principio, si no lo hacemos, pelean y es aleatorio quien
gana.

4.) Se puede comprobar en la linea  69 que podemos leer del archivo abierto previamente sin hacer un fopen especifico para el hijo
    ya que el hijo hereda los descriptores de archivo del padre, y por tanto, ambos tienne acceso al mismo archivo abierto.





*/