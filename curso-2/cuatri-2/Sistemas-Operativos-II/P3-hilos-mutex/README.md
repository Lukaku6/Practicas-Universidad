# P3 — Hilos con mutex y variables de condición (trabajo en pareja)

- `problemaHilos.c`: productores y consumidores con hilos sobre un buffer FIFO circular sin sincronización (para observar el problema).
- `mutexHilos.c`: solución con `pthread_mutex` y variables de condición.
- `numeros.txt`: datos de entrada · `informe1.pdf`, `informe2.pdf`: análisis.

```bash
gcc mutexHilos.c -o p3 -pthread && ./p3
```
