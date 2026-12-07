package monopoly;

import partida.Jugador;
import java.util.ArrayList;


  //Parking: Casilla especial de tipo Acción donde los jugadores cobran el bote acumulado.
  //Extiende de Accion (nivel 3 de jerarquía).

public final class Parking extends Accion {

    // Lista estática de contribuidores (compartida por todas las instancias)
    private static ArrayList<String> contribuidores = new ArrayList<>();

    // Constructor
    public Parking(int posicion, Jugador banca) {
        super("Parking", posicion, banca);
        // El bote se almacena en el atributo 'valor' heredado de Casilla
        this.valor = 0;
    }


    //  Evalúa cuando un jugador cae en el Parking.
    //  Si hay bote (valor > 0), el jugador lo cobra y se resetea todo.

    @Override
    public boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada, ArrayList<Jugador> todosJugadores) {
        if (actual == null) return true;

        this.incrementarVisita(); // Estadística

        int bote = (int) valor;

        if (bote > 0) {
            // Jugador cobra el bote
            actual.sumarFortuna(bote);
            actual.sumarPremiosOBote(bote);
            this.sumarIngresos(-bote);

            Juego.getConsola().imprimir(actual.getNombre() + " recibe " + bote + "€ del Parking.");

            // Resetear bote y contribuidores
            valor = 0;
            contribuidores.clear();
        }

        return true;
    }


    // Añade dinero al bote del Parking.
    //Llamado desde Impuesto cuando un jugador paga impuestos.

    public void depositarEnBote(int cantidad, String nombreJugador) {
        this.valor += cantidad;
        this.sumarIngresos(cantidad);
        if (! contribuidores.contains(nombreJugador)) {
            contribuidores.add(nombreJugador);
        }
    }


    //  Información detallada de la casilla Parking.

    @Override
    public String infoCasilla() {
        StringBuilder sb = new StringBuilder();
        sb.append("{\n");
        sb.append("bote: ").append((int) valor).append(",\n");
        sb.append("jugadores: [");

        for (int i = 0; i < contribuidores.size(); i++) {
            sb.append(contribuidores.get(i));
            if (i < contribuidores. size() - 1) {
                sb.append(", ");
            }
        }

        sb.append("]\n");
        sb.append("}");
        return sb.toString();
    }

    // Getter para los contribuidores (opcional)
    public static ArrayList<String> getContribuidores() {
        return contribuidores;
    }
}