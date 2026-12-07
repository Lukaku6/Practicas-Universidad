# Monopoly ETSE (trabajo en grupo)

Monopoly jugable por consola con comandos (`crear jugador`, `lanzar dados`, `comprar`, `edificar`, `hipotecar`, `trato`…). Diseño orientado a objetos con herencia, clases abstractas, interfaces y excepciones propias:

- `src/monopoly/`: tablero, casillas (`Propiedad` → `Solar`, `Transporte`, `Servicios`; `Accion`, `Impuesto`, `Especial`), edificios, cartas de Suerte/Caja, tratos y consola
- `src/monopoly/exceptions/`: excepciones del juego · `src/partida/`: `Jugador`, `Avatar`, `Dado`
- `comandos.txt`: partida de ejemplo; se ejecuta escribiendo `comandos` dentro del juego

```bash
javac -d out $(find src -name "*.java") && java -cp out monopoly.MonopolyETSE
```
