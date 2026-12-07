# P6 — Usuarios y grupos

- `grupos.sh`: crea los grupos de cada departamento (gerencia, administración, programación…) y de rol (jefes, empleados).
- `usuarios.py`: crea usuarios del sistema con contraseña cifrada (MD5-crypt) y los asigna a su departamento y rol.

Ejecutar como root en una máquina de pruebas: `sudo ./grupos.sh` y `sudo ./usuarios.py --help`.
