typedef int TELEMENTO;
// Definición de la estructura de la pila
typedef void* Pila;

// Funciones del TAD Pila
void inicializarPila(Pila* pila);
int esVacia(Pila pila);
void push(Pila* pila, TELEMENTO dato);
TELEMENTO pop(Pila* pila);
TELEMENTO cima(Pila pila);
void destruirPila(Pila* pila);