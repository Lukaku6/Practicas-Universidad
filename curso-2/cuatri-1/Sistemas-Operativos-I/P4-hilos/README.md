# P4 — Hilos

- `entregable1.c`: 8 hilos generan puntos aleatorios; los «generosos» ceden la CPU con `sched_yield` y se comparan los tiempos.
- `entregable2.c`: problema de Basilea (Σ 1/n² → π²/6) repartido entre H hilos con sumas parciales, comparado con el cálculo secuencial.

```bash
gcc entregable2.c -o p4 -lpthread -lm && ./p4
```
