#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "lista.h"
#include "juegodetronos.h"
#include "abb.h"
#define MAX 50




//funcion privada para imprimir todo lo que incluye el campo de un personaje

void _imprimirCampo(char *titulo, TLISTA lista, char *mensajeVacio) {
    TPOSICION p;
    TIPOELEMENTOLISTA elem;

    printf("    %s: ", titulo);
    if (esListaVacia(lista)) {
        printf("%s", mensajeVacio);
    } else {
        p = primeroLista(lista);
        while (p != finLista(lista)) {
            recuperarElementoLista(lista, p, &elem);
            printf("%s ", elem.name);
            p = siguienteLista(lista, p);
        }
    }
    printf("\n");
}

//funcion privada para imprimir todos los datos de un personaje

void _imprimirPersonaje(TIPOELEMENTOABB e) {
    printf("Nombre: %s\n", e.name);
    printf("    Tipo de personaje: %s\n", e.character_type);
    printf("    Casa: %s\n", e.house);
    printf("    Real (0 -> NO || 1 -> SI): %d\n", e.real);

    _imprimirCampo("Padres", e.parents, "Desconocido");
    _imprimirCampo("Hermanos", e.sibligns, "Desconocido");
    _imprimirCampo("Asesinados", e.killed, "Ninguno");
    _imprimirCampo("Casados o comprometidos", e.marriedEngaged, "Ninguno");

    printf("Descripcion: %s\n", e.description);
    printf("\n\n");
}

//obtengo modularidad y menos lineas de codigo haciendo siempre lo mismo para cada lista

//lee constantemente el scanf introducido y si es fin, corta bucle, sino, sigue preguntando sobre el mismo campo de la struct, insertando las respuestas.

//creo que esta funcion tmb deberia ser privada pero no estoy seguro

void _insertar_datos_listas(TLISTA *l, char *tipo) {
    TIPOELEMENTOLISTA elem;

    printf("    %s (fin para parar): ", tipo);
    scanf(" %[^\n]", elem.name);
    printf("\n");

    while (strcmp(elem.name, "fin") != 0) {
        insertarElementoLista(l, primeroLista(*l), elem);

        printf("    %s (fin para parar): ", tipo);
        scanf(" %[^\n]", elem.name);
        printf("\n");
    }
}


const char* _seleccionarTipoPersonaje() {
    int opcion;

    printf("Selecciona el tipo de personaje:\n");
    printf("    1. Persona\n");
    printf("    2. Gigante\n");
    printf("    3. Lobo\n");
    printf("    4. Dragón\n");
    printf("    5. Criatura\n");
    printf("Opción: ");
    scanf("%d", &opcion);
    printf("\n");

    switch (opcion) {
        case 1: return "persona";
        case 2: return "gigante";
        case 3: return "lobo";
        case 4: return "dragon";
        case 5: return "criatura";
        default:
            printf("Opción no válida. Se asignará 'desconocido'.\n");
            return "desconocido";
    }
}



//esta funcion no tiene nada pq inicializa las listas y pregunta los datos para rellenar la struct, pero verificar que quiera acabar lo hace _insertar_datos_Lista

void anhadirPersonaje(TABB *arbol) {
    TIPOELEMENTOABB nodo;

    crearLista(&nodo.parents);
    crearLista(&nodo.sibligns);
    crearLista(&nodo.killed);
    crearLista(&nodo.marriedEngaged);

    printf("Nombre: ");
    scanf(" %[^\n]", nodo.name);
    printf("\n");

    // Modular: obtenemos el tipo mediante una función auxiliar
    const char *tipo = _seleccionarTipoPersonaje();
    strcpy(nodo.character_type, tipo);

    printf("Casa (si es desconocido pon '?'): ");
    scanf(" %[^\n]", nodo.house);
    printf("\n");

    printf("Real (0 -> NO || 1 -> SI): ");
    scanf("%hu", &nodo.real);
    printf("\n");

    _insertar_datos_listas(&nodo.parents, "Padres");
    _insertar_datos_listas(&nodo.sibligns, "Hermanos");
    _insertar_datos_listas(&nodo.killed, "Asesinados");
    _insertar_datos_listas(&nodo.marriedEngaged, "Casados/Comprometidos");

    printf("Descripción del personaje: ");
    scanf(" %[^\n]", nodo.description);
    printf("\n");

    insertarElementoAbb(arbol, nodo);
    printf("Personaje '%s' añadido correctamente.\n", nodo.name);
}



//funcion recursiva de recorrido inorden en la que tengo que incluir la funcion _imprimirPersonaje que esta creada arriba.

//al ser inorden puedo imprimir por orden alfabetico

void listadoPersonajes(TABB arbol){
    TIPOELEMENTOABB e;
    if(!esAbbVacio(arbol)){
        listadoPersonajes(izqAbb(arbol));
        leerElementoAbb(arbol,&e);
        _imprimirPersonaje(e);
        listadoPersonajes(derAbb(arbol));
    }
}



void eliminarPersonaje(TABB *arbol) {

    TIPOELEMENTOABB e;

    printf("Introduce el nombre del personaje a eliminar: ");
    scanf(" %[^\n]", e.name);

    // La función miembro en abb.c (esMiembroAbb) es compleja porque depende de otras.
    // Básicamente devuelve 0 o -1 según si el elemento pertenece o no al árbol. a partir de ahi, suprimirElementoAbb lo busca y elimina
    //por eso no nos hace falta la funcion buscar miembro

    if (esMiembroAbb(*arbol, e)) {
        suprimirElementoAbb(arbol, e);
        printf("El personaje %s ha sido eliminado con éxito.\n", e.name);
    } else {
        printf("El personaje que deseas eliminar no ha sido registrado en la base de datos.\n");
    }
}

// Función para insertar un dato en la lista desde una cadena
void _insertar_datosFromStr(TLISTA *lista, char *dato) {
    TIPOELEMENTOLISTA elemento;

    // Copiar el dato en el campo correspondiente del elemento
    strcpy(elemento.name, dato);

    // Insertar el elemento en la lista al principio por facilidad. En estas listas, el orden no tiene mucha importancia
    insertarElementoLista(lista, primeroLista(*lista), elemento);
}


//funcion auxiliar strip line del PDF ofrecido

void _strip_line(char *linea) {
    linea[strcspn(linea, "\r\n")] = 0;  // elimina \n o \r del final
}

// Función para dividir una cadena separada por comas y enviar cada elemento a _insertar_datosFromStr
void _splitByComma(char *cadena, TLISTA *lista) {
    if (strcmp(cadena, "-") == 0) {
        // Si la cadena es "-", no hacemos nada y dejamos la lista vacía
        return;
    }

    char *token = strtok(cadena, ",");
    while (token != NULL) {
        // Insertar cada token en la lista usando _insertar_datosFromStr
        _insertar_datosFromStr(lista, token);
        token = strtok(NULL, ",");
    }
}




void cargarArchivo(const char *nombreArchivo, TABB *arbol) {

    printf("Cargando archivo '%s'...\n", nombreArchivo);

    char linea[1000];
    FILE *archivoEntrada = fopen(nombreArchivo, "r");

    if (archivoEntrada == NULL) {
        printf("Error al abrir el archivo '%s'\n", nombreArchivo);
    }

    while (fgets(linea, sizeof(linea), archivoEntrada)) {
        _strip_line(linea);
        TIPOELEMENTOABB personaje;
        crearLista(&personaje.parents);
        crearLista(&personaje.sibligns);
        crearLista(&personaje.killed);
        crearLista(&personaje.marriedEngaged);

        // Dividimos los campos por |
        char *nombre = strtok(linea, "|");
        char *type = strtok(NULL, "|");
        char *house = strtok(NULL, "|");
        char *real = strtok(NULL, "|");
        char *parents = strtok(NULL, "|");
        char *sibligns = strtok(NULL, "|");
        char *killed = strtok(NULL, "|");
        char *married = strtok(NULL, "|");
        char *description = strtok(NULL, "|");

        //Guardo lo obtenido con strtok en los campos de la struct del personaje que estamos leyendo en esa linea

        //Para los datos de las listas, primero voy a hacerles _splitByComa para que luego pueda insertar datos a lista correctamente.

        //Para ello empleamos la funcion privada _insertar_archivo2Lista para inicializar las listas a partir del .txt

        strcpy(personaje.name, nombre);
        strcpy(personaje.character_type, type);
        strcpy(personaje.house, house);
        personaje.real = (unsigned short)atoi(real);

        _splitByComma(parents, &personaje.parents);
        _splitByComma(sibligns, &personaje.sibligns);
        _splitByComma(killed, &personaje.killed);
        _splitByComma(married, &personaje.marriedEngaged);

        strcpy(personaje.description,description);


        //ahora que tenemos el elemento de la lista correctamente inicializado, lo insertamos en el arbol.

        insertarElementoAbb(arbol, personaje);

    }

    fclose(archivoEntrada);
    printf("Archivo '%s' procesado correctamente.\n", nombreArchivo);

}

/*
//Una vez finalizada la lectura de ficheros, hay que estructurar la escritura de los mismos.
en este caso, habria que tener en cuenta que para escribir en el fichero, hay que recorrer el arbol antes.
Sin embargo, el recorrido no puede ser inorden pq sino, se almacenará en orden alfabetico, por lo que quedara un arbol desequilibrado
Por tanto, hemos de crear una funcion privada de recorrido preorden y una funcion de escritura que se ejecutara cuando en el menú
se solicite salir.
*/

// Función para escribir la información de un nodo en el archivo de texto.

//Se le tiene que pasar el file pq sino ejecutaria fopen y fclose para cada elemento, creando muchos txt.


// Función auxiliar para escribir una lista en el archivo separada por comas

void _escribirListaEnArchivo(FILE *archivoSalida, TLISTA lista) {
    TPOSICION p;
    TIPOELEMENTOLISTA elem;

    if (esListaVacia(lista)) {
        fprintf(archivoSalida, "-"); // Si la lista está vacía, escribir "-"
    } else {
        p = primeroLista(lista);
        while (p != finLista(lista)) {
            recuperarElementoLista(lista, p, &elem);
            fprintf(archivoSalida, "%s", elem.name);
            p = siguienteLista(lista, p);
            if (p != finLista(lista)) {
                fprintf(archivoSalida, ","); // Separar elementos con comas
            }
        }
    }
}


void _volcarInfoTXT(FILE *archivoSalida, TIPOELEMENTOABB elemento) {
    // Escribir los campos básicos del personaje
    fprintf(archivoSalida, "%s|%s|%s|%d|",
            elemento.name,
            elemento.character_type,
            elemento.house,
            elemento.real);

    // Escribir las listas separadas por comas. Aqui solo imprimimos las barras. La funcion auxiliar imprime lo que va entre ellas
    _escribirListaEnArchivo(archivoSalida, elemento.parents);
    fprintf(archivoSalida, "|");
    _escribirListaEnArchivo(archivoSalida, elemento.sibligns);
    fprintf(archivoSalida, "|");
    _escribirListaEnArchivo(archivoSalida, elemento.killed);
    fprintf(archivoSalida, "|");
    _escribirListaEnArchivo(archivoSalida, elemento.marriedEngaged);
    fprintf(archivoSalida, "|");

    // Escribir la descripción del personaje
    fprintf(archivoSalida, "%s\n", elemento.description);
}



// Función privada para recorrer el árbol en preorden y pasar cada nodo a volcarInfoTXT
void preorden(TABB arbol, FILE *archivoSalida) {
    TIPOELEMENTOABB elemento;

    if (!esAbbVacio(arbol)) {
        // Leer el elemento actual del nodo
        leerElementoAbb(arbol, &elemento);

        // Pasar el elemento a la función volcarInfoTXT para escribirlo en el archivo
        _volcarInfoTXT(archivoSalida, elemento);

        // Recorrer el subárbol izquierdo
        preorden(izqAbb(arbol), archivoSalida);

        // Recorrer el subárbol derecho
        preorden(derAbb(arbol), archivoSalida);
    }
}


//funcion para buscar un personaje por su nombre y mostrar toda su informacion (directamente desde el arbol)
void buscarPersonaje(TABB arbol) {

    TIPOELEMENTOABB e;

    printf("Introduce el nombre del personaje a buscar: ");
    scanf(" %[^\n]", e.name);
    printf("\n");

    if (esMiembroAbb(arbol, e)) {
        buscarNodoAbb(arbol,e.name,&e);
        _imprimirPersonaje(e);
    } else {
        printf("El personaje '%s' no ha sido registrado en la base de datos.\n", e.name);
    }
}


//debemos recorrer el arbol y, segun el tipo de personaje que el usuario introduzca, imprimir solo esos personajes, con todos los datos
void listarPorTipo(TABB arbol, char *tipo) {
    
    // Recorremos el árbol en inorden y mostramos solo los personajes del tipo especificado
    TIPOELEMENTOABB e;
    if (!esAbbVacio(arbol)) {
        listarPorTipo(izqAbb(arbol),tipo);
        leerElementoAbb(arbol, &e);
        // Comprobamos si el tipo coincide con el tipo del personaje
        if (strcmp(e.character_type, tipo) == 0) {
            _imprimirPersonaje(e);
        }
        listarPorTipo(derAbb(arbol),tipo);
    }
}

//funcion auxiliar necesaria para copiar listas que necesito para modificar personajes

void copiarLista(TLISTA *origen, TLISTA *destino) {
    // Crear la lista destino
    crearLista(destino);

    // Verificar si la lista origen está vacía
    if (esListaVacia(*origen)) {
        return; // Si está vacía, no hay nada que copiar
    }

    // Recorrer la lista origen y copiar cada elemento
    TPOSICION p = primeroLista(*origen);
    TIPOELEMENTOLISTA elem;

    while (p != finLista(*origen)) {
        // Recuperar el elemento de la lista origen
        recuperarElementoLista(*origen, p, &elem);

        // Insertar el elemento en la lista destino
        insertarElementoLista(destino, finLista(*destino), elem);

        // Avanzar a la siguiente posición
        p = siguienteLista(*origen, p);
    }
}


//funcion para modificar personaje pero si modificamos su nombre tenemos que eliminar el nodo y volver a insertarlo porque cambia
//el orden alfabetico y por tanto, debe ir en otro sitio del arbol



void modificarPersonaje(TABB *arbol) {
    char seleccion;
    TIPOELEMENTOABB original, temporal;;

    printf("Introduce el nombre del personaje a modificar: ");
    scanf(" %[^\n]", original.name);
    printf("\n");

    if (!esMiembroAbb(*arbol, original)) {
        printf("El personaje '%s' no ha sido registrado en la base de datos.\n", original.name);
        return;
    }

    // Recuperamos los datos completos del personaje
    buscarNodoAbb(*arbol, original.name, &original);
    _imprimirPersonaje(original);


    printf("Qué quieres modificar (n/c/h/r/p/s/k/m/d)? ");
    scanf(" %c", &seleccion);
    while (getchar() != '\n'); // limpiar buffer de entrada

    // Copiamos el original a temporal para modificarlo
    strcpy(temporal.name, original.name);
    strcpy(temporal.character_type, original.character_type);
    strcpy(temporal.house, original.house);
    temporal.real = original.real;  
    strcpy(temporal.description, original.description);

    copiarLista(&original.parents, &temporal.parents);
    copiarLista(&original.sibligns, &temporal.sibligns);
    copiarLista(&original.killed, &temporal.killed);
    copiarLista(&original.marriedEngaged, &temporal.marriedEngaged);

    switch (seleccion) {

        // Cambiar nombre del personaje (requiere eliminar y reinsertar)
        case 'n': {
            char nuevoNombre[NAME_LENGTH];
            printf("\nIntroduce el nuevo nombre: ");
            scanf(" %[^\n]", nuevoNombre);
            printf("\n");
        
            strcpy(temporal.name, nuevoNombre);
        
            suprimirElementoAbb(arbol, original);
            insertarElementoAbb(arbol, temporal);
        
            printf("Nombre modificado correctamente.\n");
            return;
        }        

        // Cambiar tipo de personaje
        case 'c': {
            const char *tipo = _seleccionarTipoPersonaje();
            strcpy(temporal.character_type, tipo);
            printf("Tipo modificado correctamente.\n");
            break;
        }

        // Cambiar casa
        case 'h':
            printf("Introduce la nueva casa: ");
            scanf(" %[^\n]", temporal.house);
            printf("Casa modificada correctamente.\n");
            break;

        // Cambiar si es real o no
        case 'r':
            printf("¿Es real? (0 -> NO || 1 -> SI): ");
            scanf("%hu", &temporal.real);
            printf("Estado 'real' modificado correctamente.\n");
            break;

        // Modificar padres
        case 'p':
            _insertar_datos_listas(&temporal.parents, "Padres");
            printf("Padres modificados correctamente.\n");
            break;

        // Modificar hermanos
        case 's':
            _insertar_datos_listas(&temporal.sibligns, "Hermanos");
            printf("Hermanos modificados correctamente.\n");
            break;

        // Modificar asesinados
        case 'k':
            _insertar_datos_listas(&temporal.killed, "Asesinados");
            printf("Asesinados modificados correctamente.\n");
            break;

        // Modificar casados/comprometidos
        case 'm':
            _insertar_datos_listas(&temporal.marriedEngaged, "Casados/Comprometidos");
            printf("Casados/Comprometidos modificados correctamente.\n");
            break;

        // Modificar descripción
        case 'd':
            printf("Introduce la nueva descripción: ");
            scanf(" %[^\n]", temporal.description);
            printf("Descripción modificada correctamente.\n");
            break;

        default:
            printf("Opción no válida.\n");
            return;
    }



    suprimirElementoAbb(arbol, original);
    insertarElementoAbb(arbol, temporal);

    printf("Cambios guardados correctamente.\n");
}
