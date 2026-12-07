#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <alloca.h>
#include <math.h>
#include <pthread.h>
#include <wait.h>

// variables globales
int g_1;
int g_2 = 1577050516;
char g_array[] = "Hola mundo";
static int g_static = 423187136;
int global;

// Funciones para el ejercicio 2
void f1(int a) {
    printf("\n======FUNCION F1======\n");
    int x = a;
    printf("Teclee un numero para avanzar y que se impriman las direcciones\n");
    scanf("%d", &x); // Pausa para observar el estado de la pila

    printf("La direccion de la variable local x en f1 es: %p\n", &x);
    printf("El valor del parámetro recibido en f1 es: %p\n", &a);
    printf("La direccion de la funcion f1 es: %p\n", &f1);
    printf("Teclee un numero para continuar...\n");
    scanf("%d", &x); // Pausa para observar el estado de la pila
}

void f2(int b) {
    printf("\n======FUNCION F2======\n");
    int x = b;
    printf("Teclee un numero para avanzar y que se impriman las direcciones\n");

    scanf("%d", &x); // Pausa para observar el estado de la pila

    printf("La direccion de la variable local x en f2 es: %p\n", &x);
    printf("El valor del parámetro recibido en f2 es: %p\n", &b);
    printf("La direccion de la funcion f2 es: %p\n", &f2);

    printf("Teclee un numero para continuar...\n");
    scanf("%d", &x); // Pausa para observar el estado de la pila
}

// Función para el ejercicio 6
void* funcion_hilo(void* arg) {
    int parametro = *(int*)arg;   //copia en stack del hilo
    int local_hilo = global * parametro;  // Variable local del hilo
    int temp;
    // malloc en el hilo
    int* puntero_malloc = malloc(1024*10000);
    *puntero_malloc = local_hilo;

    printf("\nHilo: %lu \n", pthread_self());//para devolver el id del hilo
    printf("Dirección variable global:          %p\n", (void*)&global);
    printf("Dirección del parámetro recibido:   %p\n", (void*)&parametro);
    printf("Dirección variable local del hilo:  %p\n", (void*)&local_hilo);
    printf("Dirección malloc del hilo:          %p\n", (void*)puntero_malloc);
    printf("Teclee un numero para continuar...\n");
    scanf("%d", &temp);

    free(puntero_malloc);
    return NULL;
}

int main(void)
{
    int scan = 0;

    /*
    =======================================================================================================================================
    EJERCICIO 1 - Direcciones de variables y análisis del mapa de memoria
    =======================================================================================================================================
    */
    
    printf("\n==================== EJERCICIO 1 ====================\n");
    
    // variables locales
    int l_a = 1;
    int l_b = 2;
    char l_buff[16];

    // array 3D local
    int a3[10][10][10];

    // Inicializar el array 3D
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            for(int k=0;k<10;k++){
                a3[i][j][k] = i*100 + j*10 + k;
            }
        }
    }

    //imprimir direcciones de las variables y el main
    printf("Direcciones (hex):\n");
    printf(" &global_1         = %p\n", &g_1);
    printf(" &global_2         = %p\n", (void*)&g_2);
    printf(" &global_array     = %p\n", (void*)g_array);
    printf(" &global_static    = %p\n", (void*)&g_static);
    printf(" main (func)       = %p\n\n", (void*)main);

    printf(" &local_a          = %p\n", (void*)&l_a);
    printf(" &local_b          = %p\n", (void*)&l_b);
    printf(" &local_buff       = %p\n", (void*)l_buff);
    printf(" &local_a3         = %p\n", (void*)a3);

    //comprobamos posiciones de algunos elementos del array 3D, para ver sus posiciones en memoria
    printf("\nComprobación de orden del array 3D (direcciones de algunos elementos):\n");
    printf(" a3[0][0][0] = %p, val=%d\n", (void*)&a3[0][0][0], a3[0][0][0]);
    printf(" a3[0][0][1] = %p, val=%d\n", (void*)&a3[0][0][1], a3[0][0][1]);
    printf(" a3[0][1][0] = %p, val=%d\n", (void*)&a3[0][1][0], a3[0][1][0]);
    printf(" a3[1][0][0] = %p, val=%d\n", (void*)&a3[1][0][0], a3[1][0][0]);

    printf("\nPrimeros 0-10 elementos en memoria (direccion -> valor):\n");
    int *p = &a3[0][0][0];
    for(int i=0; i<11; i++){
        printf(" %p -> %d\n", (void*)(p+i), *(p+i));
    }
    //Observamos q se almacenan de forma contigua en memoria, primero aumentan el k, luego j y finalmente i

    printf("\nPID = %d\n", getpid());
    printf("Teclee un numero para continuar...\n");
    scanf("%d", &scan);

    /*
    =======================================================================================================================================
    Con el mapa observamos que la funcion main cae en el rango de la linea r-xp,
    las variables globales caen en el rango de la linea rw-p correspondiente a la direccion desde la que se ejecuta el .c, tambien la no inicializada
    todas las locales, incluido el array 3D, caen en el rango de la linea rw-p correspondiente al stack.
    =======================================================================================================================================
    FIN Apartado 1
    */

    /*
    =======================================================================================================================================
    EJERCICIO 2 - Análisis de variables locales y parámetros en funciones
    =======================================================================================================================================
    */
    
    printf("\n==================== EJERCICIO 2 ====================\n");
    printf("======PROGRAMA PRINCIPAL======\n");
    printf("Mapa de memoria del proceso: /proc/%d/maps\n", getpid());

    int num1=5;
    int num2=10;
    printf("La direccion de la variable local num1 en main es: %p\n", &num1);
    printf("La direccion de la variable local num2 en main es: %p\n", &num2);

    int temp;
    printf("Teclee un numero para continuar y enviar valores a f1 y f2\n");
    scanf("%d", &temp);

    printf("Enviando valores a f1 y f2\n");
    f1(num1);
    f2(num2);

    /*
    ===============================================================================================
    VARIABLES LOCALES 
    Las posiciones de memoria impresas en las funciones f1 y f2 caen dentro del margen de direcciones del stack
    IMPORTANTE: tanto num1, como num2, como x en f1 como x en f2 estan dentro del stack; OJO, x de f1 y x de f2 tienen la misma direccion
    porque son variables locales y f1 se ejecuta primero, luego al salir de f1, la posicion de x queda libre y f2 ocupa esa misma posicion 
    para su variable local x. Por asi decirlo, se ha machacado esa posicion de memoria en el stack.

    PARÁMETROS DE LAS FUNCIONES:
    Los parámetros a y b tambien estan en el stack, en posiciones cercanas a las de las variables locales x de cada funcion.
    se ve en el ejemplo de ejecucion. Al pasarse por valor y no por referencia, los parametros a y b son copias de num1 y num2, por eso 
    tienen direcciones distintas a num1 y num2.

    CÓDIGOS DE LAS FUNCIONES:
    caen en el r-xp del mapa de memoria, que es donde estan los codigos ejecutables del programa
    ===============================================================================================
    FIN Ejercicio 2
    */

    /*
    =======================================================================================================================================
    EJERCICIO 3 - Gestión de memoria dinámica: malloc, realloc, alloca, free
    =======================================================================================================================================
    */
    
    printf("\n==================== EJERCICIO 3 ====================\n");
    scanf("%d", &scan);

    // --- malloc pequeños---
    void *p1p = malloc(1000);
    void *p2p = malloc(1000);
    void *p3p = malloc(1000);
    if (!p1p || !p2p || !p3p)
    {
        printf("fallo en el primer malloc");
        return 1;
    }
    printf(" Primer malloc(%d) -> %p\n", 1000, p1p);
    printf(" Segundo malloc(%d) -> %p\n", 1000, p2p);
    printf(" Tercer malloc(%d) -> %p\n", 1000, p3p);

    // parada para inspeccionar el mapa de memoria
    scanf("%d", &scan);

    // --- liberar memoria ---
    printf("free(p1p)\n");
    free(p1p);
    printf("free(p2p)\n");
    free(p2p);
    printf("free(p3p)\n");
    free(p3p);

    // parada para inspeccionar el mapa de memoria
    scanf("%d", &scan);

    // --- malloc grandes ---
    void *p1 = malloc(1000000);
    void *p2 = malloc(1000000);
    void *p3 = malloc(1000000);
    if (!p1 || !p2 || !p3)
    {
        printf("fallo en el primer malloc");
        return 1;
    }
    printf(" Primer malloc(%d) -> %p\n", 1000000, p1);
    printf(" Segundo malloc(%d) -> %p\n", 1000000, p2);
    printf(" Tercer malloc(%d) -> %p\n", 1000000, p3);

    // parada para inspeccionar el mapa de memoria
    scanf("%d", &scan);

    // --- liberar memoria ---
    printf("free(p1)\n");
    free(p1);
    printf("free(p2)\n");
    free(p2);
    printf("free(p3)\n");
    free(p3);

    // parada para inspeccionar el mapa de memoria
    scanf("%d", &scan);

    // --- alloca tras el free ---
    p2 = alloca(100000);
    if (!p2)
    {
        printf("fallo en el segundo alloca");
        return 1;
    }
    printf(" Alloca(%d) -> %p\n", 100000, p2);

    // parada para inspeccionar el mapa de memoria
    scanf("%d", &scan);

    // --- malloc para realloc ---
    p3 = malloc(10000000);
    if (!p3)
    {
        printf("fallo en el tercer malloc");
        return 1;
    }
    printf(" Malloc(%d) -> %p\n", 10000000, p3);

    // parada para inspeccionar el mapa de memoria
    scanf("%d", &scan);

    // --- realloc ---
    void *p3b = realloc(p3, 5000000);
    if (!p3b)
    {
        printf("fallo en realloc\n");
        free(p3);
        return 1;
    }
    printf(" Realloc a (%d) -> %p\n", 5000000, p3b);

    //parada para inspeccionar el mapa de memoria
    scanf("%d", &scan);

    // --- liberar memoria ---
    printf("\nfree(p3b)\n");
    free(p3b);

    // --- malloc de un array de doubles ---
    double *v = malloc(1000 * sizeof(double));
    if (!v)
    {
        printf("fallo en malloc de 1000 doubles\n");
        return 1;
    }

    printf("malloc de %d doubles -> %p\n", 1000, v);
    printf("sizeof(*v)     = %zu\n", sizeof(*v));
    printf("tam. reserva   = %zu\n", 1000 * sizeof(*v)); // tamaaño total pedido

    // parada para inspeccionar el mapa de memoria
    scanf("%d", &scan);

    // --- liberar memoria ---
    printf("\nfree(v)\n");
    free(v);

    /*
    =======================================================================================================================================
    Para reservas de memoria de mallocs pequeños, suelen caer en la zona del heap, la cual se agranda para poder
    recoger mas reservas de este tipo. En el caso de reservas de memoria grandes, suelen caer en una zona distinta,
    aun considerada heap, ya que la forma utilizada para gestionar las reservas es distinta de las que van directas a 
    heap, al realizar mas de una se observa que las reservas no tienen porque ser contiguas debajo del heap, sino que 
    se reservan donde el sistema ve oportuno.
    Para reservas de memoria con alloca, estas caen en la zona del stack, y se liberan automaticamente al salir de la
    funcion, hay que ser precavidos con su uso, ya que el stack es limitado y si se trata de hacer reservas muy grandes
    produciria un segmentation fault por sobrepasar el limite del stack (stack overflow).
    Para cambios en la reserva con realloc, si la nueva reserva es demasiado grande y no cabe en la posicion original,
    el sistema se ve obligado a reservar en otra posicion, observamos esto viendo que cambia la direccion de memoria.
    En un malloc de doubles, el sizeof del puntero devuelto por el malloc nos da el tamaño de un double, ya que el
    puntero es un puntero a un double, para conseguir su tamaño total, hay q multiplicar el numeor de double pedidos
    por su tamaño. Con 1000 doubles la reserva se hace directamente en el heap. 
    Al realizar el free sobre el puntero modificado (w), se produce un error, ya que es un punteo invalido, al ser 
    distinto del devuelto por el malloc.
    =======================================================================================================================================
    FIN Apartado 3
    */

    /*
    =======================================================================================================================================
    EJERCICIO 4 - Fork, malloc en proceso hijo y execv
    =======================================================================================================================================
    */
    
    printf("\n==================== EJERCICIO 4 ====================\n");
    
    pid_t pid;
    printf("==== PROCESO PADRE ====\n");
    printf("PID del padre: %d\n", getpid());
    printf("Mapa de memoria del padre (ANTES del malloc): /proc/%d/maps\n", getpid());
    printf("Teclee un numero para continuar con la creacion de un proceso hijo\n");
    scanf("%d", &temp);

    pid = fork();

    if (pid == 0) {
        printf("\n==== PROCESO HIJO ====\n");
        printf("PID del hijo: %d\n", getpid());
        printf("Mapa de memoria del hijo (ANTES del malloc): /proc/%d/maps\n", getpid());
        printf("Teclee un numero para continuar...\n");
        scanf("%d", &temp);

        // Reservar memoria con malloc
        void *mem = malloc(1024 * 100000); // 1 MB
        if (!mem) {
            perror("malloc");
            exit(1);
        }

        printf("Se ha hecho malloc. Dirección: %p\n", mem);
        printf("Mapa de memoria del hijo (DESPUÉS del malloc): /proc/%d/maps\n", getpid()); //nueva región anónima rw-p
        printf("Teclee un numero para continuar...\n");
        scanf("%d", &temp);

        free(mem);
        printf("Se ha liberado la memoria malloc.\n");
        printf("Mapa de memoria del hijo (DESPUÉS del free): /proc/%d/maps\n", getpid()); //la región anónima rw-p sigue ahí
        printf("Teclee un numero para continuar con el cambio de imagen del proceso...\n");
        scanf("%d", &temp);

        // Cambiar la imagen del proceso con execv
        char *args[] = {"./nuevo", NULL};
        execv(args[0], args); 

        perror("execv falló");
        exit(0);
    } 
    else if (pid > 0) {
        //PROCESO PADRE
        wait(NULL); //como solo hay un hijo, uso wait y no waitpid
        printf("\nEl hijo ha terminado.\n");
        printf("Momento de verificar el mapa de memoria del padre nuevamente: /proc/%d/maps\n", getpid());
        printf("Teclee un numero para continuar...\n");
        scanf("%d", &temp);
    } 
    else {
        perror("fork");
        exit(1);
    }

    /*
    =======================================================================================================================================
    FIN Ejercicio 4
    =======================================================================================================================================
    */

    /*
    =======================================================================================================================================
    EJERCICIO 5 - Uso de biblioteca matemática
    =======================================================================================================================================
    */
    
    printf("\n==================== EJERCICIO 5 ====================\n");
    
    printf("\nPID = %d\n", getpid());
    scanf("%d", &scan);

    double x = 0.5;
    double y = sin(x);
    printf("sin(%f) = %f\n", x, y);

    // parada para inspeccionar el mapa de memoria
    scanf("%d", &scan);

    /*
    =======================================================================================================================================
    FIN Ejercicio 5
    =======================================================================================================================================
    */

    /*
    =======================================================================================================================================
    EJERCICIO 6 - Hilos con pthread
    =======================================================================================================================================
    */
    
    printf("\n==================== EJERCICIO 6 ====================\n");
    
    int local_main;
    pthread_t h1, h2;

    local_main = 10;   // Variable local al main

    printf("\nAhora procedemos a probar la ejecucion con hilos\n");
    printf("Teclee un numero para continuar...\n");
    scanf("%d", &temp);

    printf("===HILO PRINCIPAL===\n");
    printf("Dirección variable global:          %p\n", (void*)&global);
    printf("Dirección variable local en main:   %p\n", (void*)&local_main);

    // Crear hilos y pasarles la variable local del main
    pthread_create(&h1, NULL, funcion_hilo, &local_main); //la paso por referencia, la direccion deberia ser la misma
    pthread_create(&h2, NULL, funcion_hilo, &local_main);

    pthread_join(h1, NULL);
    pthread_join(h2, NULL);

    printf("Teclee un numero para acabar ejecucion del programa...\n");
    scanf("%d", &temp);

    /*
    Localiza todas estas direcciones en el mapa de direcciones del proceso, e identifica las regiones
    en las que se encuentran:

    global cae en una posicion que no cambia, data segment, no es ni heap ni stack
    La dirección del a variable global está en .data/.bss del ejecutable 
    (segmento estático del programa).

    local del main, cae en stack del main

    local de los hilos caen en la region de stack de cada hilo, que son regiones anonimas
    que se caracterizan por ser rw-p cercanas a la zona del heap

    mallocs de los hilos siempre caen el el heap. El heap es TODO lo del mapa que tiene 
    hueco en blanco, no solo lo que aparece como [heap]. Por tanto, los mallocs caen en partes
    del heap que estan libres

    Identifica donde están las pilas y los montículos de memoria dinámica de todos los hilos
    
    Al crear los hilos, se crean regiones anonimas rw-p que pueden ser tanto stack como heap de cada hilo
    Stack se va a crear si o si tras la creacion del hilo, sin embargo, heap el hilo puede generar ampliacion o no hacerlo
    El mapa no nos ofrece informacion suficiente para distinguir entre stack y heap en las regiones anonimas rw-p

    Solo podriamos asegurar que una region anonima rw-p es heap si ahi cae un dato mallocado por ese hilo
    
    =======================================================================================================================================
    FIN Ejercicio 6
    =======================================================================================================================================
    */

    return 0;
}