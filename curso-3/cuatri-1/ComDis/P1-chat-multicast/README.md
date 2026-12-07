# P1 — Chat multicast

Varios usuarios se unen a un grupo multicast y se envían mensajes. Un hilo (`HiloReceptor`) escucha el grupo mientras la ventana (`VUsuario`) envía.

```bash
javac -d out src/multicast/*.java && java -cp out multicast.Main
```
