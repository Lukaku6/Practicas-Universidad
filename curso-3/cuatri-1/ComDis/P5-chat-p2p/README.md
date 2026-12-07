# P5 — Chat P2P (trabajo en grupo)

Chat entre pares con **RMI**: el servidor solo gestiona usuarios, amistades y quién está en línea (SQLite); los mensajes van directamente de cliente a cliente mediante callbacks.

- `Aplicacion/`: `Servidor`/`ServidorImpl` y `Cliente`/`ClienteImpl` (objetos remotos)
- `BD/`: DAOs sobre SQLite (`creacion.sql`, `transacciones.sql`)
- `GUI/`: ventanas JavaFX (login, amigos, búsqueda, solicitudes, cambio de contraseña)

```bash
mvn clean compile
mvn exec:java@servidor    # y en otra terminal: mvn exec:java@cliente
```
