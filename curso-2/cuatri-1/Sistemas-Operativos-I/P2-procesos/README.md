# P2 — Procesos

- `entregable1.c`: qué comparten padre e hijo tras `fork` (variables globales, locales, dinámicas y un fichero abierto).
- `entregable2.c`: dos hijos: el primero queda zombi hasta que el padre lo recoge con `wait` y el segundo queda huérfano y acaba ejecutando `ls -l` con `execlp`.
- `entregable3.c`: media de `tan(sqrt(i))` repartida en P procesos hijos frente al cálculo en un solo hijo.

```bash
gcc entregable3.c -o e3 -lm && ./e3 <N> <P>
```
