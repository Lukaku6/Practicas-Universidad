# Leer los datos (ajustando el nombre de las columnas)
datos <- read.table("tiemposQuick.txt", header = FALSE, col.names = c("n", "t.n"))

# Ver las primeras filas para confirmar la lectura
head(datos)

# Crear el gráfico con ajustes para mejor visualización
plot(datos$n, datos$t.n, 
     type = "o",           # Usar "o" para puntos y líneas
     pch = 19,             # Símbolo de puntos rellenos
     col = "blue",
     main = "Gráfica de T(n) vs n (tiemposQuick)",
     xlab = "Tamaño del arreglo (n)",
     ylab = "Tiempo de ejecución (T(n)) en segundos",
     lwd = 2,
     las = 1,              # Ejes en estilo horizontal
     cex.axis = 0.8,       # Tamaño de los números en ejes
     cex.lab = 0.9)        # Tamaño de las etiquetas

# Añadir línea de tendencia (lowess)
lines(lowess(datos$n, datos$t.n, f = 0.2), col = "red", lwd = 2, lty = 2)

legend("topleft", 
       legend = c("Datos observados", "Tendencia"),
       col = c("blue", "red"),
       lty = c(1, 2),
       pch = c(19, NA),    # Símbolo solo para los datos
       lwd = 2,
       bty = "n",          # Sin caja alrededor de la leyenda
       cex = 0.8)

# Añadir cuadrícula para mejor lectura
grid()

# Mostrar los datos en consola
print(datos)

