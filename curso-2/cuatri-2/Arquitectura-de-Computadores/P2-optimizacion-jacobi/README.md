# P2 — Optimización del método de Jacobi

Resolución de `Ax = b` (matriz diagonal dominante) con Jacobi, midiendo ciclos para n = 1250, 2000 y 3200:

- `v1/`: versión base (con `-O0`… `-O3`)
- `v2/`: optimizaciones secuenciales (bloques, desenrollado, reducción, división de lazos y todas juntas)
- `v3/`: paralelización con **OpenMP**
- `v4/`: vectorización con **AVX** (`_mm256_*`)
- `resultados/`: CSV de cada versión, scripts `comparativa.py` y gráficas de speedup
- `informe.pdf`: informe entregado (trabajo en pareja)

```bash
gcc -O2 v1/v1.c -I. -o v1 -lm && ./v1 1250
gcc -O2 -fopenmp v3/v3.c -I. -o v3 -lm && ./v3 1250 4
gcc -O2 -mavx2 -mfma v4/v4.c -I. -o v4 -lm && ./v4 1250
```
