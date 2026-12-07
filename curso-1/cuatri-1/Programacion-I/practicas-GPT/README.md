# Prácticas GPT — Programación I

Tres programas en C con memoria dinámica y ficheros:

- **GPT1 · Agenda de contactos**: menú para añadir, eliminar, buscar y listar contactos (array dinámico de punteros a `struct`, con validación de teléfono y email).
- **GPT2 · Clientes CSV**: carga `customers-1000.csv` en estructuras dinámicas y busca clientes por correo.
- **GPT3 · Precios de vivienda**: lee el CSV de precios medios de vivienda por provincia y trimestre (2020–2023) y permite consultarlos y actualizarlos.

```bash
gcc main.c -o gpt && ./gpt
```
