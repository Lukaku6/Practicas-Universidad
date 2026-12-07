package monopoly;

import partida.Jugador;
import java.util.ArrayList;


public final class Especial extends Casilla {

    public Especial(String nombre, int posicion, Jugador banca) {
        super(nombre, "Especial", posicion, 0, banca);
    }

    @Override
    public boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada, ArrayList<Jugador> todosJugadores) {
        if (actual == null) return true;
        this.incrementarVisita();

        //  IR A CÁRCEL
        if ("IrCarcel".equalsIgnoreCase(nombre)) {
            if (carcelGlobal != null && actual.getAvatar() != null) {
                Casilla origen = actual.getAvatar().getLugar();
                if (origen != null)
                    origen.eliminarAvatar(actual.getAvatar());

                actual.getAvatar().setLugar(carcelGlobal);
                carcelGlobal. anhadirAvatar(actual.getAvatar());

                actual.setEnCarcel(true);
                actual.setTiradasCarcel(0);
                actual.incrementarVecesCarcel();

                Juego.getConsola().imprimir("El avatar va a la Cárcel.");
            }
            return true;
        }

        //  CARCEL (al caer no pasa nada)
        if ("Carcel".equalsIgnoreCase(nombre)) {
            // No hay acción
            return true;
        }

        //  SALIDA
        if ("Salida".equalsIgnoreCase(nombre)) {
            // No hay acción al caer
            return true;
        }

        return true;
    }

    @Override
    public String infoCasilla() {
        StringBuilder sb = new StringBuilder();

        if ("Carcel".equalsIgnoreCase(nombre)) {
            sb.append("{\n");
            sb.append("salir: ").append(500000).append("\n");
            sb.append("}");
        } else {
            sb.append("{\n");
            sb.append("tipo: especial,\n");
            sb.append("nombre: ").append(nombre).append("\n");
            sb.append("}");
        }

        return sb.toString();
    }

    @Override
    public String casEnVenta() {
        return "";
    }
}