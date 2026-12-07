# P3 — Señales

- `7.c`: con `alarm` y `SIGALRM` imprime raíces cuadradas cada segundo; `SIGUSR1` termina el programa limpiamente.
- `8final.c`: padre, hijo y nieto se comunican con `SIGUSR1`/`SIGUSR2` usando `sigaction`, `kill` y bloqueo de señales.

```bash
gcc 8final.c -o p3 -lm && ./p3
```
