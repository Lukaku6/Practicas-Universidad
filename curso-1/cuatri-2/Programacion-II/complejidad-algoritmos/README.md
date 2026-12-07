# Complejidad de algoritmos

Tiempos de ejecución medidos para distintos tamaños de entrada `n` y sus gráficas T(n):

- `tiemposInsertion.txt`: ordenación por inserción (O(n²))
- `tiemposPares.txt`: algoritmo de pares (O(n²))
- `tiemposQuick.txt`: Quicksort (O(n log n))

`plot_graficas.R` dibuja T(n) frente a n con una línea de tendencia (lowess). Las gráficas finales están en `graficas/`.

```r
Rscript plot_graficas.R   # cambia el fichero de entrada dentro del script
```
