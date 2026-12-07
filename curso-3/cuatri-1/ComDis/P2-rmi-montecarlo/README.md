# P2 — Montecarlo distribuido con RMI

El cliente reparte la generación de puntos aleatorios entre N servidores RMI y combina los resultados para estimar π.

- `estatico/`: reparto fijo de puntos entre servidores.
- `dinamico/`: reparto por bloques bajo demanda (`GestorBloques`), con un único objeto remoto.
- `resultados_estatico.txt`: tiempos medidos con 1, 2, 3… servidores.
- `memoria.odt`: memoria de la práctica.

```bash
javac -d out dinamico/p2/*.java
java -cp out p2.Server <puerto>  # en cada servidor
java -cp out p2.Cliente 4       # nº de servidores a usar
```
