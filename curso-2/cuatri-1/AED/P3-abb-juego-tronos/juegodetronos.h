#ifndef JUEGODETRONOS
#define JUEGODETRONOS
#include "lista.h"
#include "abb.h"


void listadoPersonajes(TABB arbol);

void anhadirPersonaje(TABB *arbol);

void eliminarPersonaje(TABB *arbol);

void cargarArchivo(const char *nombreArchivo, TABB *arbol);

void preorden(TABB arbol, FILE *archivoSalida);

void listarPorTipo(TABB arbol, char *tipo);

void buscarPersonaje(TABB arbol);

void modificarPersonaje(TABB *arbol);
#endif //JUEGODETRONOS