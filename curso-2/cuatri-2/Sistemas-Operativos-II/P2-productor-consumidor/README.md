# P2 — Productor/consumidor

- `prod.c` / `cons.c`: procesos que comparten un buffer con `mmap` **sin** sincronizar (carreras críticas).
- `prod_sem.c` / `cons_sem.c`: la misma solución con semáforos POSIX con nombre.
- `SolHilos.c`: versión con hilos y semáforos.
- `informe1-3.pdf`: análisis de cada apartado · `letra.txt`: fichero de entrada.

```bash
gcc prod_sem.c -o prod -lpthread && gcc cons_sem.c -o cons -lpthread
./prod & ./cons
```
