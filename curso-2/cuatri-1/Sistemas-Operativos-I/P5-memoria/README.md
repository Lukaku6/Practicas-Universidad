# P5 — Mapa de memoria

`practica_completa.c` imprime direcciones de variables globales, locales, parámetros, funciones y memoria dinámica (también en hilos y tras `fork`) para compararlas con `/proc/<pid>/maps`. En el último ejercicio el hijo cambia de imagen con `execv` al programa `nuevo`.

```bash
gcc nuevo.c -o nuevo && gcc practica_completa.c -o p5 -lpthread && ./p5
```
