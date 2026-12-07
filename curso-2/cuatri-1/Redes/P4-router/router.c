#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <resolv.h>
#include <stdint.h>

typedef struct {
    struct in_addr direccionRed;
    int longitudPrefijo;
    int nInterfaz;
} EntradaTabla;




// Para compilar: gcc router.c -o router -lresolv (-Wall optativo)
// Ejemplo de ejecución: ./router tabla.txt 194.64.23.7


int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("El programa debe recibir exactamente dos argumentos!\n");
        printf("Ejemplo: ./router tabla.txt 194.64.23.7\n");
        return 1;
    }

    char *nombreArchivo = argv[1];

    struct in_addr ipDestino;

    if (inet_pton(AF_INET, argv[2], &ipDestino) != 1) {
        fprintf(stderr, "Dirección IP %s no válida.\n", argv[2]);
        return 1;
    }

    FILE *archivoEntrada = fopen(nombreArchivo, "r");
    if (!archivoEntrada) {
        perror("Error al abrir el archivo");
        return 1;
    }

    char linea[1000];
    char ipArchivo[INET_ADDRSTRLEN];


    //hasta ahora tengo la IP destino que se recibe de linea de comandos y el espacio reservado para guardar la ip del archivo
    EntradaTabla dato;
    EntradaTabla mejorRuta = { .longitudPrefijo = -1 };
    EntradaTabla ultimaRuta = { .longitudPrefijo = -1 };   // Inicializar correctamente

    while (fgets(linea, sizeof(linea), archivoEntrada)) {

        if (sscanf(linea, "%15[^/]/%d,%d", ipArchivo, &dato.longitudPrefijo, &dato.nInterfaz) < 3) { //iparchivo no lleva & pq es array de caracteres 
            fprintf(stderr, "Formato incorrecto: %s", linea);
            continue;
        }

        dato.direccionRed.s_addr = 0;
        int sufijo_real = inet_net_pton(AF_INET, ipArchivo, &dato.direccionRed, sizeof(dato.direccionRed)); //guardo en struc el binario de la cadena que lei en el archivo como ipArchivo
        
        //le paso la cadena de caracteres guardada en el array ipArchivo y la convierto a binario guardandola en dato.direccionRed.s_addr
        
        if (sufijo_real < 0) {
            fprintf(stderr, "Error en la dirección: %s\n", ipArchivo);
            continue;
        }

        // Calcular máscara corregida
        uint32_t mascara;
        if (dato.longitudPrefijo == 0) {
            mascara = 0;
        } else {
            mascara = htonl(0xFFFFFFFFU << (32 - dato.longitudPrefijo));
            
            //todo unos. Posteriomente hago que tenga tantos ceros como bits de host hay en la ip (en los Less significant Bits)
            //<< (32 - n) desplaza (32-n) ceros desde la derecha
            //Resultado: n unos + (32-n) ceros = máscara de prefijo /n
            
        }

        // Guardar última ruta leída (será la por defecto si longitudPrefijo == 0)
        if (dato.longitudPrefijo == 0) {
            ultimaRuta = dato;             //igualo structs para que ultimaRuta tenga los mismos valores que dato
        }

        // Comprobar coincidencia de prefijo
        if ((ipDestino.s_addr & mascara) == (dato.direccionRed.s_addr & mascara)) { 

            //si el AND de la pasada por linea de comandos y la mascara es igual al AND de la ip leida del archivo y la mascara, hemos encontrado ruta


            if (dato.longitudPrefijo > mejorRuta.longitudPrefijo) {

                //en caso de mas de una ruta, elegir la de mayor longitud de prefijo

                mejorRuta = dato;
            }
        }
    }

    fclose(archivoEntrada);

    // Si no se encontró ninguna coincidencia → usar la ruta por defecto
    if (mejorRuta.longitudPrefijo < 0) {
        if (ultimaRuta.longitudPrefijo >= 0) {
            mejorRuta = ultimaRuta;
            printf("No hay coincidencia. Se usa ruta por defecto.\n");
        } else {
            printf("No se encontró ninguna ruta válida.\n");
            return 1;
        }
    }

    // Mostrar la ruta elegida
    char bufferIP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &mejorRuta.direccionRed, bufferIP, sizeof(bufferIP));

    printf("Ruta seleccionada:\n");
    printf("  IP red = %s\n", bufferIP);
    printf("  Prefijo = %d\n", mejorRuta.longitudPrefijo);
    printf("  Interfaz = %d\n", mejorRuta.nInterfaz);

    return 0;
}


/*

Resumen:

Recibo direccion destino

la convierto a binario

compruebo linea por linea si la IP destino coincide con las redes de las entradas de la tabla
    (para ello, requiero convertir las IPs de la tabla a binario tambien)


si coincide, compruebo si la longitud de prefijo es mayor que la mejor encontrada hasta el momento

siempre almaceno la ultima ruta leida, que sera la ruta por defecto (longitud prefijo 0)

El hecho de que asocie la mejor con la ultima leida en caso de que no haya coincidencia, es pq solo imprimo la mejor siempre,
y en ese caso, como no hubo coincidencia, la mejor sera la ultima leida (ruta por defecto) (la unica valida)

*/