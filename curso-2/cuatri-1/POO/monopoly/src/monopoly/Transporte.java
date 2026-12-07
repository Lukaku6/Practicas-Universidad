package monopoly;

import partida.Jugador;
import java.util.ArrayList;

//  Transporte:Representa las casillas de tipo "Transporte".
 //Contiene  la lógica que antes estaba en el case "Transporte"de la Casilla original.

public final class Transporte extends Propiedad {

    private static final int ALQUILER_TRANSPORTE = 250000;
// igual que la Casilla original
    public Transporte(String nombre, int posicion, float precio, float hipoteca, Jugador banca) {
        super(nombre, "Transporte", posicion, precio, banca);
        this.hipoteca = hipoteca;
    }

    //
    //   ALQUILER
    @Override//sobrescribe el metodo alquiler de la clase Propiedad
    public float alquiler(int tirada) {
        return ALQUILER_TRANSPORTE;
    }


    //   VALOR
    @Override//sobrescribe el metodo valor de la clase Casilla
    public float valor() {
        return valor;
    }


    //   EVALUAR CAÍDA EN TRANSPORTE, no cambio nada
    @Override
    public boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada,
                                  ArrayList<Jugador> todosJugadores) {

        if (actual == null) return true;

        this.incrementarVisita();  // estadística

        // si no está vacio el dueño y el dueño no es el jugador actual ni la banca toca pagar
        if (duenho != null && !duenho.equals(actual) && !duenho.equals(banca)) {

            if (hipotecada) {
                Juego.getConsola().imprimir("La propiedad está hipotecada, no se paga alquiler.");
                return true;
            }

            int aPagar = ALQUILER_TRANSPORTE;

            if (actual.getFortuna() >= aPagar) {
                actual.sumarFortuna(-aPagar);
                actual.sumarGastos(aPagar);
                duenho.sumarFortuna(aPagar);

                // estadísticas
                actual.sumarPagoAlquiler(aPagar);
                duenho.sumarCobroAlquiler(aPagar);
                this.sumarIngresos(aPagar);

                Juego.getConsola().imprimir(actual.getNombre()
                        + " paga " + aPagar + "€ de transporte a "
                        + duenho.getNombre() + ".");
                return true;

            } else {
                Juego.getConsola().imprimir(actual.getNombre()
                        + " no puede pagar " + aPagar
                        + "€ de transporte. Debe hipotecar o bancarrota.");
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
        sb.append("tipo: transporte,\n");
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
            sb.append("tipo: transporte,\n");
            sb.append("valor: ").append((int) valor).append("\n");
            sb.append("}");
            return sb.toString();
        }
        return "";
    }
}
