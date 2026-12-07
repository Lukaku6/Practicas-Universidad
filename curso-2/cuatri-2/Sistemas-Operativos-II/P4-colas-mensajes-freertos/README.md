# P4 — Colas de mensajes y FreeRTOS

- `ej1/`: productor y consumidor que se intercambian los caracteres de `letra.txt` mediante dos colas de mensajes POSIX (`mq_open`, `mq_send`, `mq_receive`), con su informe.
- `ej2/`: tareas de FreeRTOS (port de Linux) con prioridades (`simple_task_priorities.c`) y sincronizadas con semáforos (`task_semaforos.c`), con informe (en pareja). El `makefile` espera el código de FreeRTOS en `FreeRTOS/` (no incluido).

```bash
cd ej1 && gcc prod.c -o prod -lrt && gcc cons.c -o cons -lrt
./cons salida.txt 100000 & ./prod letra.txt 100000
```
