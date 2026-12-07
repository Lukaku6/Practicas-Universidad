# P5 — Tablas hash

Inserción y búsqueda de los jugadores de `jugadores_jdt.csv` en tablas hash, contando colisiones y pasos adicionales con distintas funciones hash:

- `encadenamiento/` y `encadenamiento-correo/`: encadenamiento (clave nombre / correo)
- `recolocacion/` y `recolocacion-correo/`: recolocación (lineal, cuadrática…)
- `informe.pdf`: comparativa de resultados

```bash
cd encadenamiento && make && cp ../jugadores_jdt.csv . && ./ejecutable
```
