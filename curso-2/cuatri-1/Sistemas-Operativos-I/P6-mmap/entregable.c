#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <ctype.h>
#include <stdlib.h>
#include <sys/wait.h>

// Manejador que solo sirve para que salgan del pause tanto padre como hijo
void manejador(int senal) {
    (void)senal; //para evitar warning de variable no usada
}

// Calcula la longitud de la proyección de salida y el buffer
// Considera que cada dígito N se convierte en N asteriscos
int LongitudSalida(char *mapaEntrada, int longitudEntrada) {
    int longitudSalida = 0;
    
    for (int i = 0; i < longitudEntrada; i++) {
        if (mapaEntrada[i] >= '0' && mapaEntrada[i] <= '9') {
            // Si es un número, se aumenta la longitud según el valor del dígito
            int digito = mapaEntrada[i] - '0';
            longitudSalida += digito;
        } else {
            // Cualquier otro carácter ocupa 1 posición
            longitudSalida++;
        }
    }
    
    return longitudSalida;
}

// Función del PADRE: procesa mayúsculas y deja HUECOS VACÍOS para los números
void ConvertirMayus(char *mapaEntrada, char *buffer, int longitudEntrada, int hijo) {
    int j = 0;
    int mitad = longitudEntrada / 2;

    // procesar primera mitad
    for (int i = 0; i < mitad; i++) {
        if (islower(mapaEntrada[i])) {
            buffer[j++] = toupper(mapaEntrada[i]);
        } else if (isdigit(mapaEntrada[i])) {
            j += mapaEntrada[i] - '0';   // dejar huecos para el hijo
        } else {
            buffer[j++] = mapaEntrada[i];
        }
    }

    // Avisar al hijo de que ya puede hacer su parte 1
    kill(hijo, SIGUSR1);

    // Esperar a que el hijo termine su primera mitad
    pause();

    // procesar segunda mitad

    for (int i = mitad; i < longitudEntrada; i++) {
        if (islower(mapaEntrada[i])) {
            buffer[j++] = toupper(mapaEntrada[i]);
        } else if (isdigit(mapaEntrada[i])) {
            j += mapaEntrada[i] - '0';
        } else {
            buffer[j++] = mapaEntrada[i];
        }
    }

    // Avisar al hijo de que puede hacer su segunda mitad
    kill(hijo, SIGUSR1);
}


// Función del HIJO: procesa los números del archivo original y escribe asteriscos directamente
void Num2Asterisco(char *mapaEntrada, char *buffer, int inicio, int fin) {
    int j = 0;
    
    // Calcular el índice inicial en el buffer
    for (int i = 0; i < inicio; i++) {
        if (isdigit(mapaEntrada[i])) {
            j += mapaEntrada[i] - '0';
        } else {
            j++;
        }
    }
    
    // Procesar desde inicio hasta fin
    for (int i = inicio; i < fin; i++) {
        if (isdigit(mapaEntrada[i])) {
            int digito = mapaEntrada[i] - '0';
            // Escribir asteriscos directamente
            for (int k = 0; k < digito; k++) {
                buffer[j++] = '*';
            }
        } else {
            // Saltar caracteres no numéricos (ya procesados por el padre)
            j++;
        }
    }
}

// Cuenta el número total de asteriscos en el buffer
int contarAsteriscos(char *buffer, int longitud) {
    int contador = 0;
    for (int i = 0; i < longitud; i++) {
        if (buffer[i] == '*') {
            contador++;
        }
    }
    return contador;
}



/*
Esquema orden 

mapear entrada

calcular tamaño salida

crear buffer temporal de ese tamaño

llenar buffer-> esto requiere padre e hijo con señales. 2 mitades, padre letras e hijo numeros

ftruncate archivo salida

mmap archivo salida

memcpy del buffer al archivo salida

*/

int main(int argc, char **argv) {

    int descriptorEntrada, descriptorSalida;
    struct stat statsEntrada;
    int longitudEntrada, longitudSalida, longitudFinal;
    char *mapaEntrada, *buffer, *mapaSalida;
    pid_t hijo;

    //abro archivos

    if (argc != 3) {
        fprintf(stderr, "Uso: %s <archivo_entrada> <archivo_salida>\n", argv[0]);
        return 1;
    }
    if (strcmp(argv[1], argv[2]) == 0) {
        fprintf(stderr, "Error: archivos iguales\n");
        return 1;
    }

//descriptores de archivo

    descriptorEntrada = open(argv[1], O_RDONLY);
    if (descriptorEntrada < 0) { perror("entrada"); return 1; }



    ////Abrimos para lectura y escritura, permitiendo truncar y crear si no existe
    descriptorSalida = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (descriptorSalida < 0) { perror("salida"); close(descriptorEntrada); return 1; }

    

    if (fstat(descriptorEntrada, &statsEntrada) < 0) {
        perror("fstat");
        return 1;
    }

    longitudEntrada = statsEntrada.st_size;

    //Creo mapa de entrada

    mapaEntrada = mmap(NULL, longitudEntrada, PROT_READ, MAP_SHARED, descriptorEntrada, 0);
    if (mapaEntrada == MAP_FAILED) {
        perror("mmap entrada");
        return 1;
    }

 

    longitudSalida = LongitudSalida(mapaEntrada, longitudEntrada);

    // reservar 50 bytes para la línea de conteo (aunque luego ajustaremos porque serán menos)
    longitudFinal = longitudSalida + 50;



    buffer = mmap(NULL, longitudFinal, PROT_READ | PROT_WRITE,
                  MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    if (buffer == MAP_FAILED) {
        perror("mmap buffer");
        return 1;
    }

    memset(buffer, 0, longitudFinal);


    int mitadEntrada = longitudEntrada / 2;

    hijo = fork();

    if (hijo == 0) {
        
        //PARTE DEL HIJO

        signal(SIGUSR1, manejador);
        kill(getppid(), SIGUSR2);

        pause();  // hasta que el padre termina la primera mitad
        Num2Asterisco(mapaEntrada, buffer, 0, mitadEntrada);

        kill(getppid(), SIGUSR2);

        pause();  //hasta que el padre termina la segunda mitad
        Num2Asterisco(mapaEntrada, buffer, mitadEntrada, longitudEntrada);

        exit(0);

    } else {
        //PARTE DEL PADRE

        signal(SIGUSR2, manejador);

        pause(); //Esperamos a que el hijo configure su manejador

        ConvertirMayus(mapaEntrada, buffer, longitudEntrada, hijo);
        
        wait(NULL);
        

/*

Establecemos que el hijo trabaje cuando el padre mande SIGUSR1

Establecemos que el padre trabaje cuando el hijo mande SIGUSR2

El padre se duerme hasta que no reciba SIGUSR2 del hijo

Pero el hijo manda el SIGUSR2 tan pronto se configura su manejador

El padre, una vez recibe el SIGUSR2, procesa su mitad.

Luego manda SIGUSR1 al hijo para que procese su mitad

el hijo procesa su mitad y manda SIGUSR2 al padre

El padre procesa su segunda mitad y manda SIGUSR1 al hijo

El hijo procesa su segunda mitad y termina

*/


        int totalAsteriscos = contarAsteriscos(buffer, longitudSalida);

        char linea[50];
        int lenLinea = snprintf(linea, 50, "\nTotal asteriscos: %d", totalAsteriscos);

        //usamos snprintf porque devuelve el numero de bytes que va a ocupar la línea, sabiendo que lo hemos limitado a un maximo de 50.

        //esto nos sirve para saber cuanto va a acabar ocupando el archivo de salida

        memcpy(buffer + longitudSalida, linea, lenLinea);

        //destino, orgine y numero de bytes.

        //esto quiere decir que empieza a copiar lo que hay almacenado en la variable linea, que ocupa lo que hay en lenLinea.

        //y lo escribiremos al final de lo que ya esta escrito en el buffer. REcordemos que dejamos 50 bytes extra en el buffer para escribir esta línea.

        longitudFinal = longitudSalida + lenLinea;

//preparamos el tamaño del archivo de salida, que realmente no seran 50, sino lenLinea.

        if (ftruncate(descriptorSalida, longitudFinal) < 0) {
            perror("truncate salida");
        }

        //Finalmente mapeamos el archivo de salida

        mapaSalida = mmap(NULL, longitudFinal, PROT_WRITE, MAP_SHARED, descriptorSalida, 0);
        if (mapaSalida == MAP_FAILED) {
            perror("mmap salida");
            return 1;
        }

        //copiamos el buffer al mapa de salida

        memcpy(mapaSalida, buffer, longitudFinal);

        printf("Total asteriscos: %d\n", totalAsteriscos);
    }

    //liberamos

    munmap(mapaEntrada, longitudEntrada);
    munmap(buffer, longitudFinal);
    munmap(mapaSalida, longitudFinal);
    close(descriptorEntrada);
    close(descriptorSalida);

    return 0;
}