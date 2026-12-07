# Complejidad de algoritmos

`main.c` mide el tiempo de ejecución (con `clock()`) para tamaños de vector `n` entre un inicio, un fin y un paso elegidos por menú:

- **Pares**: cuenta los pares de elementos que suman un número dado (O(n²)) → `tiemposPares.txt`
- **Insertion sort** (O(n²)) → `tiemposInsertion.txt`
- **Quicksort** (O(n log n)) → `tiemposQuick.txt`

`plot_graficas.R` (y `repreTiemposPares.m` en MATLAB/Octave) dibujan T(n) frente a n; las gráficas finales están en `graficas/` y el análisis en `informe.pdf`.

```bash
make && ./ejecutable          # genera los ficheros de tiempos
Rscript plot_graficas.R       # cambia el fichero de entrada dentro del script
```
