# P4 — Router (prefijo más largo)

`router.c` lee una tabla de encaminamiento (`tabla.txt`, líneas `red/prefijo,interfaz`) y, para una IP de destino, elige la interfaz de salida con la regla del **prefijo más largo** (`inet_net_pton`).

```bash
gcc router.c -o router -lresolv && ./router tabla.txt 194.64.10.1
```
