# P4 — Publicación/suscripción

Un servidor publica periódicamente los intervalos RR de `rr1.txt` y los clientes suscritos los dibujan en una gráfica **JavaFX** durante el tiempo de suscripción (renovable desde la ventana). Dos versiones:

- `rmi/`: con **callbacks RMI** (`ServidorImpl` guarda los suscriptores, `HiloRenovacion` renueva la suscripción sin bloquear la ventana).
- `rabbitmq/`: con **RabbitMQ** (exchange *fanout*, una cola temporal por cliente).

```bash
cd rmi && mvn javafx:run@servidor        # luego: mvn javafx:run (cliente)
cd rabbitmq && mvn javafx:run@servidor   # luego: mvn javafx:run@cliente (requiere RabbitMQ en localhost)
```

En `rabbitmq/` el servidor recibe la ruta de `rr1.txt` como primer argumento (por defecto usa una ruta local de `Servidor.java`).
