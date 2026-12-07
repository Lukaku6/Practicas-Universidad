# Árbol de expresiones

Lee una expresión aritmética **infija**, construye su **árbol de expresión** con ayuda de una pila de operadores y otra de operandos, y la muestra en notación **prefija** (preorden) y **postfija** (postorden).

- `abin.c/.h`: TAD árbol binario
- `pilaOperadores.c/.h`, `pilaOperandos.c/.h`: pilas auxiliares
- `FuncionesExpresion.c/.h`: construcción del árbol
- `recorridos.c/.h`: recorridos pre/in/postorden

```bash
gcc *.c -o expresion && ./expresion
```
