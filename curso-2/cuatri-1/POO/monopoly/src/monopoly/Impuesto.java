package monopoly;

import partida.Jugador;
import java.util.ArrayList;


 // Impuesto: Representa las casillas de tipo "Impuesto".
 // Deposita el dinero en el Parking global.

public final class Impuesto extends Casilla {

    private static final int PAGO_IMPUESTO = 2000000;

    public Impuesto(String nombre, int posicion, Jugador banca) {
        super(nombre, "Impuesto", posicion, 0, banca);
        this.hipoteca = 0;
        this.valor = 0;
    }

    @Override
    public boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada, ArrayList<Jugador> todosJugadores) {
        if (actual == null) return true;
        this. incrementarVisita();

        if (actual.getFortuna() >= PAGO_IMPUESTO) {
            actual.sumarFortuna(-PAGO_IMPUESTO);
            actual.sumarGastos(PAGO_IMPUESTO);
            actual.sumarPagoTasas(PAGO_IMPUESTO);

            // DEPOSITAR EN PARKING
            if (parkingGlobal != null) {
                parkingGlobal. depositarEnBote(PAGO_IMPUESTO, actual.getNombre());
            }

            Juego.getConsola().imprimir(actual.getNombre()
                    + " paga " + PAGO_IMPUESTO + "€ en " + nombre + ". Se deposita en Parking.");
            return true;

        } else {
            Juego.getConsola().imprimir(actual.getNombre()
                    + " no puede pagar el impuesto de " + PAGO_IMPUESTO + "€.  Debe declararse en bancarrota.");
            return false;
        }
    }

    @Override
    public String infoCasilla() {
        StringBuilder sb = new StringBuilder();
        sb.append("{\n");
        sb.append("tipo: impuesto,\n");
        sb.append("apagar: ").append(PAGO_IMPUESTO).append("\n");
        sb.append("}");
        return sb.toString();
    }

    @Override
    public String casEnVenta() {
        return "";
    }
}