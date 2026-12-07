# P2 — Sockets TCP (trabajo en pareja)

- `1-basico/`: servidor que envía mensajes a un cliente TCP (pruebas con varios `send`/`recv` y esperas).
- `2-mayusculas/`: el cliente envía un fichero línea a línea y el servidor se lo devuelve en mayúsculas, que el cliente guarda en otro fichero.
- `informe.pdf`: respuestas y pruebas de los apartados.

```bash
gcc servidor.c -o servidor && ./servidor <puerto>
gcc cliente.c -o cliente && ./cliente <IP> <puerto>
```
