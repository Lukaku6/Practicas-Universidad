# Sistemas Operativos I (2º · 1er cuatrimestre)

Prácticas en **C** sobre Linux (llamadas al sistema POSIX). Se compilan con `gcc fichero.c -o prog -lpthread -lm`.

| Carpeta | Contenido |
|---|---|
| `P1-monitorizacion` | Programas para observar uso de memoria, CPU y E/S en el monitor del sistema |
| `P2-procesos` | `fork`, `wait` y `exec`: variables compartidas tras el fork, hijos zombis/huérfanos y cálculo repartido entre procesos |
| `P3-senales` | Señales: `alarm`, `SIGUSR1/2`, `sigaction` y bloqueo de señales entre padre, hijo y nieto |
| `P4-hilos` | Hilos POSIX: hilos «generosos» con `sched_yield` y problema de Basilea en paralelo |
| `P5-memoria` | Mapa de memoria de un proceso (`/proc/<pid>/maps`): variables, pila, heap, hilos y `execv` |
| `P6-mmap` | Ficheros proyectados en memoria (`mmap`) compartidos entre padre e hijo sincronizados con señales |
