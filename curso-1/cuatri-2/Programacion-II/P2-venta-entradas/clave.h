typedef char TELEMENTO;
/* tipo de datos de los elementos de la contraseña */
typedef void *clave;
/* tipo clave opaco, el usuario del TAD sólo ve el .h, no tiene que
saber como está implementada la clave por dentro */
void crear(clave *c, unsigned short longitud, unsigned short cifrado);
/* para crear una clave se proporciona un puntero a la dirección de
memoria donde el TAD almacenará la clave, la función crear del TAD
asignará memoria, y guardará encapsuladamente la longitud y número
de cifrado de la clave */
void asignar(clave *c, unsigned short posicion, TELEMENTO valor);
/* para introducir individualmente cada posición de la clave */ 

void liberar(clave *c);
/* para liberar la memoria de la clave */


TELEMENTO recuperar(clave c, unsigned short posicion);
/* para recuperar individualmente cada posición de la clave */

clave cadena2clave(char *cad, unsigned short cifrado);
/* para convertir una cadena de caracteres en una clave */


int compruebaclave(clave c, int modoOperacion);



unsigned short longitud(clave c);


void imprimir(clave c, int modo);

void getContraseña(clave c, char *contrasena);

int recuperaCifrado(clave c);

/*

Opcion 1 imprime la clave con los caracteres visibles
Opcion 2 imprime la clave con TODOS los caracteres ocultos 
Opcion 3 imprime la clave con ALGUNOS caracteres ocultos de forma aleatoria 

*/

