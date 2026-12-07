# Base Militar — Java + JDBC + PostgreSQL

Aplicación Swing para gestionar una base militar: autenticación, soldados, misiones, equipamiento, informes de misión y asignación médico–soldado.

Arquitectura en tres capas con fachadas:
- `src/main/java/gui`: ventanas Swing y modelos de tabla
- `src/main/java/aplicacion`: lógica y entidades
- `src/main/java/baseDatos`: DAOs y conexión JDBC

Base de datos: `sql/creacionBaseMilitar.sql` (esquema) y `sql/datosBaseMilitar.sql` (datos). Memoria en `docs/memoria.pdf`.

```bash
mvn compile exec:java   # requiere PostgreSQL con la BD creada (máquina virtual de la asignatura)
```
