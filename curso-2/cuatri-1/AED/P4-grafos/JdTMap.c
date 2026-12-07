#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"
#include <string.h>

#define MAX_NODOS 100
#define INF 1e9 // Representa infinito para distancias
#define VELOCIDAD_CABALLO_TIERRA 5.5    // km/h
#define VELOCIDAD_CABALLO_MAR 11.25     // km/h  
#define VELOCIDAD_DRAGON 80.0           // km/h (constante para mar y tierra)

//FUNCIONES DEL PROGRAMA DE PRUEBA DE GRAFOS

//Opción a del menú, introducir un vertice en el grafo

void introducir_vertice(grafo *G) {
    tipovertice v1;
    printf("Introduce ciudad del vertice: ");
    scanf(" %[^\n]", v1.ciudad);
    printf("Introduce region del vertice: ");
    scanf(" %[^\n]", v1.region);
    if (existe_vertice(*G, v1))
        printf("Ese vertice ya esta en el grafo\n");
    else
        insertar_vertice(G, v1);
}
//Opción b del menú, eliminar un vértice del grafo

void eliminar_vertice(grafo *G) {
    tipovertice v1;
    printf("Introduce ciudad vertice: ");
    scanf(" %[^\n]", v1.ciudad);
    if (existe_vertice(*G, v1))
        borrar_vertice(G, v1);
    else
        printf("Ese vertice no existe en el grafo\n");
}

//Opción c del menú, crear una relación entre dos vértices

void nuevo_arco(grafo *G) {
    tipovertice v1, v2;
    float distancia; 
    char tipoConexion;
    //Insertamos una nueva relación pidiendo los datos al usuario controlando que existan los vértices
    printf("Nueva relacion vertice1-->vertice2\n");
    //Vértice origen del arco
    printf("Introduce ciudad vertice origen: ");
    scanf(" %[^\n]",v1.ciudad);
    if (!existe_vertice(*G, v1)) {
        printf("El vertice %s no existe en el grafo\n", v1.ciudad);
        return;
    }
    //Vértice destino del arco
    printf("Introduce ciudad vertice destino: ");
    scanf("%s", v2.ciudad);
    if (!existe_vertice(*G, v2)) {
        printf("El vertice %s no existe en el grafo\n", v2.ciudad);
        return;
    }

    printf("Introduce distancia entre los dos vertices: ");
    scanf("%f", &distancia);
    printf("Introduce tipo de conexion entre los dos vertices: mar -> 'm' || tierra -> 't':");
    scanf(" %c", &tipoConexion);

    if (distancia <= 0) {
        printf("La distancia debe ser un valor positivo\n");
        return;
    }
    if (tipoConexion != 't' && tipoConexion != 'm') {
        printf("El tipo de conexion debe ser 't' o 'm'\n");
        return;
    }
    //Creación del arco
    if (!son_adyacentes(*G, posicion(*G, v1), posicion(*G, v2)))
        crear_arco(G, posicion(*G, v1), posicion(*G, v2), distancia, tipoConexion);
}

//Opción d del menú, eliminar una relación entre dos vértices
void eliminar_arco(grafo *G) {
    tipovertice v1, v2;
    //Eliminamos una relación pidiendo los datos al usuario controlando que existan los vértices
    printf("Eliminar relacion vertice1-->vertice2\n");
    //Vértice origen del arco
    printf("Introduce ciudad vertice origen: ");
    scanf(" %[^\n]", v1.ciudad);
    if (!existe_vertice(*G, v1)) {
        printf("El vertice %s no existe en el grafo\n", v1.ciudad);
        return;
    }
    //Vértice destino del arco
    printf("Introduce ciudad vertice destino: ");
    scanf(" %[^\n]", v2.ciudad);

    if (!existe_vertice(*G, v2)) {
        printf("El vertice %ss no existe en el grafo\n", v2.ciudad);
        return;
    }
    //Eliminación del arco
    if (son_adyacentes(*G, posicion(*G, v1), posicion(*G, v2)))
        borrar_arco(G, posicion(*G, v1), posicion(*G, v2));
}

//Opción i del menú, imprimir el grafo
//Función que imprime el grafo utilizando num_vertices para saber cuántos vértices tiene
//y array_vertices para recuperar el vector de vértices y recorrerlo

void imprimir_grafo(grafo G) {
    tipovertice *VECTOR; //Para almacenar el vector de vértices del grafo
    int N; //número de vértices del grafo

    //Para recorrerla, simplemente vamos a recorrer la matriz de adyacencia
    N = num_vertices(G);
    VECTOR = array_vertices(G);

    int i, j;
    printf("El grafo actual es:\n");
    for (i = 0; i < N; i++) {
        //Imprimo el vértice
        printf("Vertice(%d): %s\n", i, VECTOR[i].ciudad);
        //Chequeo sus arcos
        for (j = 0; j < N; j++){
            if (son_adyacentes(G, i, j)){
                if(tipoconexion(G, i, j)=='t'){
                    printf("\t--> %s\n", VECTOR[j].ciudad); //\t para la tabulacion
                    printf("\t\tDistancia: %.2f\n", distancia(G, i, j));
                }else{
                    printf("\t~~> %s\n", VECTOR[j].ciudad);
                    printf("\t\tDistancia: %.2f\n", distancia(G, i, j));
            }
        }
    }
    printf("\n");
}
}


void _strip_line(char *linea) {
    linea[strcspn(linea, "\r\n")] = 0;  // elimina \n o \r del final
}
void leerCSV(const char *nombreArchivo, grafo *G){

    printf("Cargando archivo '%s'\n", nombreArchivo);
    char linea[1000];

    FILE *archivoEntrada = fopen(nombreArchivo, "r");

    if (archivoEntrada == NULL) {
        printf("Error al abrir el archivo '%s'\n", nombreArchivo);
        return;
    }

    while (fgets(linea, sizeof(linea), archivoEntrada)) {
        _strip_line(linea);
        
        // Verificar que la línea no esté vacía
        if (strlen(linea) == 0) {
            continue;
        }
        
        // Dividimos los campos por coma (no por punto y coma)
        char *ciudad1 = strtok(linea, ",");
        char *region1 = strtok(NULL, ",");
        char *ciudad2 = strtok(NULL, ",");
        char *region2 = strtok(NULL, ",");
        char *distanciaStr = strtok(NULL, ",");
        char *tipoConexionStr = strtok(NULL, ",");


        tipovertice v1, v2;
        float distancia;
        char tipoConexion;

        // Rellenamos los vértices
        strcpy(v1.ciudad, ciudad1);
        strcpy(v1.region, region1);
        strcpy(v2.ciudad, ciudad2);
        strcpy(v2.region, region2);

        // Insertamos los vértices si no existen
        if (!existe_vertice(*G, v1)) {
            insertar_vertice(G, v1);
        }
        if (!existe_vertice(*G, v2)) {
            insertar_vertice(G, v2);
        }

        // Rellenamos la distancia y el tipo de conexión
        distancia = atof(distanciaStr);
        
        // Convertir "land" a 't' y "sea" a 'm'
        if (strcmp(tipoConexionStr, "land") == 0) {
            tipoConexion = 't';
        } else if (strcmp(tipoConexionStr, "sea") == 0) {
            tipoConexion = 'm';
        } else {
            printf("Tipo de conexión desconocido: %s\n", tipoConexionStr);
            continue;
        }

        // Creamos el arco entre los dos vértices
        crear_arco(G, posicion(*G, v1), posicion(*G, v2), distancia, tipoConexion);
    }
    printf("\nArchivo cargado con exito.\n");
    fclose(archivoEntrada);  // Close the file when done
}

void escribirCSV(const char *nombreArchivo,grafo *G){

    tipovertice *VECTOR;
    int N;
    int i, j;

    // Abrir el archivo CSV en modo escritura
    FILE *archivo = fopen(nombreArchivo, "w");
    if (archivo == NULL) {
        printf("Error: no se pudo crear el archivo '%s'\n", nombreArchivo);
        return;
    }

    N = num_vertices(*G);
    VECTOR = array_vertices(*G);

    for (i = 0; i < N; i++) {
        for (j = i + 1; j < N; j++) {  // <---- j empieza en i+1 para evitar leer el mismo arco dos veces.

            if (son_adyacentes(*G, i, j)) {
                float d = distancia(*G, i, j);
                char tipo = tipoconexion(*G, i, j);
                const char *tipoStr = (tipo == 't') ? "land" : "sea";

                fprintf(
                    archivo, "%s,%s,%s,%s,%.0f,%s\n",
                    VECTOR[i].ciudad,
                    VECTOR[i].region,
                    VECTOR[j].ciudad,
                    VECTOR[j].region,
                    d,
                    tipoStr
                );
            }
        }
    }
    fclose(archivo);
    printf("Archivo '%s' escrito correctamente.\n", nombreArchivo);
}

void _inicializarMatrices(grafo G, float D[MAX_NODOS][MAX_NODOS], int P[MAX_NODOS][MAX_NODOS]) {
    int N = num_vertices(G);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                D[i][j] = 0.0f;
                P[i][j] = 0;
            } else if (son_adyacentes(G, i, j)) {
                D[i][j] = distancia(G, i, j);
                P[i][j] = i;
            } else {
                D[i][j] = INF;
                P[i][j] = -1; // sin predecesor
            }
        }
    }
}

// Algoritmo de Floyd-Warshall (versión con float para distancias)
void _floydWarshall(int N, float D[MAX_NODOS][MAX_NODOS], int P[MAX_NODOS][MAX_NODOS]) {
    for (int k = 0; k < N; k++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (D[i][k] + D[k][j] < D[i][j]) { //si el camino de pasar por el nuevo vertice intermedio es menor al que teniamos
                    D[i][j] = D[i][k] + D[k][j];
                    P[i][j] = P[k][j];
                }
            }
        }
    }
}


// Función recursiva para imprimir el camino usando nombres (no índices)
void _imprimirCamino(grafo G, int P[MAX_NODOS][MAX_NODOS], int origen, int destino) {
    tipovertice *VECTOR = array_vertices(G);
    if (origen == destino) {
        printf("%s", VECTOR[origen].ciudad);
        return;
    }
    
    int intermedio = P[origen][destino];
    _imprimirCamino(G, P, origen, intermedio);
    
    // Determinar el tipo de conexión entre el vértice intermedio y el destino
    //recordemos que al ser recursiva, podemos obtener la conexión correcta.
    char tipoConexion = tipoconexion(G, intermedio, destino);
    
    if (tipoConexion == 't') {
        printf(" --> ");
    } else if (tipoConexion == 'm') {
        printf(" ~~> ");
    } else {
        printf(" -> "); // Por si hay algún valor no esperado
    }
    
    printf("%s", VECTOR[destino].ciudad);
}

// ahora imprime nombres usando imprimirCamino
void imprimirRutaCorta(grafo G) {
    int N = num_vertices(G);
    float D[MAX_NODOS][MAX_NODOS];
    int P[MAX_NODOS][MAX_NODOS];

    
    _inicializarMatrices(G, D, P);

    _floydWarshall(N, D, P);

    // Pedir ciudades al usuario y mostrar resultado
    tipovertice vo, vd;
    printf("Ciudad origen: ");
    scanf(" %[^\n]", vo.ciudad);
    printf("Ciudad destino: ");
    scanf(" %[^\n]", vd.ciudad);

    int pos_o = posicion(G, vo);
    int pos_d = posicion(G, vd);

    if (pos_o < 0 || pos_d < 0) {
        printf("Una de las ciudades no existe en el grafo.\n");
        return;
    }

    if (D[pos_o][pos_d] >= INF || P[pos_o][pos_d] == -1) {
        printf("No existe camino entre %s y %s\n", vo.ciudad, vd.ciudad);
    } else {
        printf("Distancia minima: %.2f km\nCamino: ", D[pos_o][pos_d]);
        _imprimirCamino(G, P, pos_o, pos_d);
        printf("\n");
    }
}

float _calcular_tiempo(grafo G, int i, int j, char medio_transporte) {
    if (!son_adyacentes(G, i, j)) {
        return INF;
    }
    
    float dist = distancia(G, i, j);
    char tipo = tipoconexion(G, i, j);
    
    switch(medio_transporte) {
        case 'c': // Caballo
            if (tipo == 't') {
                return dist / VELOCIDAD_CABALLO_TIERRA;
            } else { // 'm'
                return dist / VELOCIDAD_CABALLO_MAR;
            }
            break;
            
        case 'd': // Dragón
            return dist / VELOCIDAD_DRAGON;
            break;
            
        default:
            return INF;
    }
}

void _inicializarMatricesTiempo(grafo G, float T[MAX_NODOS][MAX_NODOS], int P[MAX_NODOS][MAX_NODOS], char medio_transporte) {
    int N = num_vertices(G);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                T[i][j] = 0.0f;
                P[i][j] = i;
            } else if (son_adyacentes(G, i, j)) {
                T[i][j] = _calcular_tiempo(G, i, j, medio_transporte);
                P[i][j] = i;
            } else {
                T[i][j] = INF;
                P[i][j] = -1; // sin predecesor
            }
        }
    }
}


// Función principal para encontrar la ruta más rápida. Es la funcion completa
void imprimirRutaRapida(grafo G) {
    int N = num_vertices(G);
    float T[MAX_NODOS][MAX_NODOS]; // Matriz de tiempos
    int P[MAX_NODOS][MAX_NODOS];   // Matriz de predecesores
    
    // Pedir medio de transporte al usuario
    char medio;
    printf("Seleccione medio de transporte:\n");
    printf("c - Caballo (tierra: 5.5 km/h, mar: 11.25 km/h)\n");
    printf("d - Dragon (80 km/h constante)\n");
    printf("Opcion: ");
    scanf(" %c", &medio);
    
    if (medio != 'c' && medio != 'd') {
        printf("Opcion no valida.\n");
        return;
    }
    
    // Pedir ciudades al usuario
    tipovertice vo, vd;
    printf("Ciudad origen: ");
    scanf(" %[^\n]", vo.ciudad);
    printf("Ciudad destino: ");
    scanf(" %[^\n]", vd.ciudad);

    int pos_o = posicion(G, vo);
    int pos_d = posicion(G, vd);

    if (pos_o < 0 || pos_d < 0) {
        printf("Una de las ciudades no existe en el grafo.\n");
        return;
    }
    
    // Inicializar y ejecutar Floyd-Warshall para tiempos
    _inicializarMatricesTiempo(G, T, P, medio);
    _floydWarshall(N, T, P);

    if (T[pos_o][pos_d] >= INF || P[pos_o][pos_d] == -1) {
        printf("No existe camino entre %s y %s\n", vo.ciudad, vd.ciudad);
    } else {
        // Mostrar resultados
        const char *nombre_medio = (medio == 'd') ? "dragon" : "caballo";
        _imprimirCamino(G, P, pos_o, pos_d);
        printf("\nEl tiempo total desde %s hasta %s en %s es de %.2f horas\n\n",
            vo.ciudad, vd.ciudad, nombre_medio, T[pos_o][pos_d]);
    }
}

// Función auxiliar para calcular el tiempo dado distancia, tipo de conexión y medio de transporte
float _calcularTiempoSimple(float distancia, char tipo, char medio) {
    switch(medio) {
        case 'c': // Caballo
            if (tipo == 't') {
                return distancia / VELOCIDAD_CABALLO_TIERRA;
            } else { // 'm'
                return distancia / VELOCIDAD_CABALLO_MAR;
            }
            break;
            
        case 'd': // Dragón
            return distancia / VELOCIDAD_DRAGON;
            break;
            
        default:
            return INF;
    }
}

void ArbolExpansionMinima(grafo G) {
    int num = num_vertices(G);
    if (num == 0){
        printf("El grafo está vacío.\n");
        return;
    }

    int Selected[MAXVERTICES]; //array 1 en árbol, 0 no en arbol
    int numArcos = 0; //contador de arcos
    float tiempoTotal = 0.0f; //tiempo total acumulado
    tipovertice* VERTICES = array_vertices(G);

    //inicialización, ningun vértice seleccionado
    for (int i = 0; i < num; i++){
        Selected[i] = 0;
    }

    //Seleccionamos el primer vértice (ciudad 0)
    Selected[0] = 1;
    printf("\nÁrbol de Expansión Mínima:\n");

    //construir el árbol (n vértices y n-1 arcos)
    while (numArcos < num - 1){
        float minimo = INF;
        int vx = -1, vy = -1; //arco de menor coste a añadir

        //buscar arco de menor tiempo que conecte vértice en el árbol (i) con uno fuera (j)
        for (int i = 0; i < num; i++){
            if (Selected[i]){ //si se encuentra en el árbol
                for (int j = 0; j < num; j++){
                    if (!Selected[j] && son_adyacentes(G, i, j)){
                        //j no está en el árbol pero es adyacente a i
                        float dist = distancia(G, i, j);
                        char tipo = tipoconexion(G, i, j);
                        float tiempo = _calcularTiempoSimple(dist, tipo, 'c'); //calculamos tiempo solo caballo
                        
                        //verificamos que el tiempo sea el menor encontrado hasta ese momento
                        if (tiempo < minimo){
                            minimo = tiempo;
                            vx = i;
                            vy = j;
                        }
                    }
                }
            }
        }
        
        //si encontramos un arco válido
        if (vx != -1 && vy != -1){
            //Añadir vy al árbol
            Selected[vy] = 1;
            numArcos++;

            //obtener info arco a imprimir
            char tipo = tipoconexion(G, vx, vy);
            char* simbolo = (tipo == 't') ? "--" : "~~";

            printf("%20s %s %-20s: %10.2f horas\n", 
                   VERTICES[vx].ciudad, simbolo, VERTICES[vy].ciudad, minimo);
            tiempoTotal += minimo; //acumular tiempo
        } else {
            //no hay más arcos disponibles, grafo no conectado completamente
            printf("El grafo no está completamente conectado\n");
            break;
        }
    }
    
    if (numArcos == num - 1) {
        printf("\nTiempo total del árbol de expansión mínima: %.2f horas\n", tiempoTotal);
    }
}