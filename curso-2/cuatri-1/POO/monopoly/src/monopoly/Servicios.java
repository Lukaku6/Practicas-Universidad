package monopoly;

import partida.Jugador;
import java.util.ArrayList;

//Servicios:Representa las casillas de tipo "Servicios".


public final class Servicios extends Propiedad {//clase que representa las casillas de tipo servicios del tablero

    private static final int FACTOR_SERVICIO = 50000;  // igual que la Casilla original

    public Servicios(String nombre, int posicion, float precio, float hipoteca, Jugador banca) {
        super(nombre, "Servicios", posicion, precio, banca);
        this.hipoteca = hipoteca;
    }


    // ALQUILER
    @Override
    public float alquiler(int tirada) {
        return 4 * tirada * FACTOR_SERVICIO;
    }


    //   VALOR
    @Override
    public float valor() {
        return valor;
    }


    //   EVALUAR CAÍDA EN SERVICIOS
    @Override
    public boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada, ArrayList<Jugador> todosJugadores) {
        if (actual == null) return true;
        this.incrementarVisita();  // estadística

        // si no está vacio el dueño y el dueño no es el jugador actual ni la banca toca pagar servicio
        if (duenho != null && !duenho.equals(actual) && !duenho.equals(banca)) {
            if (hipotecada) {
                Juego.getConsola().imprimir("La propiedad está hipotecada, no se paga alquiler.");
                return true;
            }
            // calcula lo que tiene que pagar
            int aPagar = (int) (4 * tirada * FACTOR_SERVICIO);

            // igual que antes, si puede pagar
            if (actual.getFortuna() >= aPagar) {

                actual.sumarFortuna(-aPagar);
                actual.sumarGastos(aPagar);
                duenho.sumarFortuna(aPagar);

                // estadísticas
                actual.sumarPagoAlquiler(aPagar);
                duenho.sumarCobroAlquiler(aPagar);
                this.sumarIngresos(aPagar);

                Juego.getConsola().imprimir(actual.getNombre()
                        + " paga " + aPagar + "€ por servicio a "
                        + duenho.getNombre() + ".");
                return true;

            } else {
                Juego.getConsola().imprimir(actual.getNombre()
                        + " no puede pagar " + aPagar
                        + "€ de servicio. Debe hipotecar o bancarrota.");
                return false;
            }
        }

        return true;
    }


    //   INFO CASILLA
    @Override//sobrescribe el metodo infoCasilla de la clase Casilla
    public String infoCasilla() {
        StringBuilder sb = new StringBuilder();
        sb.append("{\n");
        sb.append("tipo: servicio,\n");
        sb.append("valor: ").append((int) valor).append("\n");
        sb.append("}");
        return sb.toString();
    }


    //   CAS EN VENTA

    @Override//sobrescribe el metodo casEnVenta de la clase Casilla
    public String casEnVenta() {
        if (duenho != null && "Banca".equalsIgnoreCase(duenho.getNombre())) {
            StringBuilder sb = new StringBuilder();
            sb.append("{\n");
            sb.append("tipo: servicio,\n");
            sb.append("valor: ").append((int) valor).append("\n");
            sb.append("}");
            return sb.toString();
        }
        return "";
    }
}
