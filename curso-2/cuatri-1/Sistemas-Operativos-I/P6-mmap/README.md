# P6 — Ficheros proyectados en memoria

`entregable.c` proyecta el fichero de entrada y el de salida con `mmap`; padre e hijo procesan cada uno una parte (mayúsculas y sustitución de cada dígito N por N asteriscos) y se coordinan con señales.

```bash
gcc entregable.c -o p6 && ./p6 entrada.txt salida.txt
```
