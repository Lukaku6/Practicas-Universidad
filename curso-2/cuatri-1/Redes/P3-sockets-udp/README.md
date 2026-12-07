# P3 — Sockets UDP (trabajo en pareja)

- `emisor.c` / `receptor.c`: envío de datagramas UDP (pruebas con tamaños de buffer y varios mensajes).
- `clienteUDP.c` / `servidorUDP.c`: versión UDP del servidor de mayúsculas de la P2.
- `informe.pdf`: respuestas y pruebas de los apartados.

```bash
gcc receptor.c -o receptor && ./receptor <puerto>
gcc emisor.c -o emisor && ./emisor <puerto_propio> <IP_destino> <puerto_destino>
```
