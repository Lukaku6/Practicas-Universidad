# P1 — Rendimiento de la caché

Reducción suma sobre un vector accedido con salto `D` hasta referenciar unas `L` líneas de caché distintas; se mide el coste medio en ciclos por acceso.

- `main.c`: acceso indirecto con `double` · `mainInt.c`: acceso indirecto con `int` · `mainDirecta.c`: acceso directo
- `script_experimentos*.sh`: lanzan las combinaciones de `D` y `L` (10 repeticiones) en el clúster
- `resultados*.csv`: resultados (`D, L, R, ciclos por acceso`) · `informe.pdf`: informe (trabajo en pareja)

```bash
gcc main.c -o main -O0 && ./main <D> <L>
```
