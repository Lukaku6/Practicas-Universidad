package monopoly;

import partida. Avatar;
import partida.Jugador;
import java.util.ArrayList;


public class Grupo extends Casilla {

    // Atributos específicos de Grupo
    private ArrayList<Propiedad> miembros = new ArrayList<>();
    private String colorGrupo;
    private int numCasillas;

    // Constructor vacío
    public Grupo() {
        // Llamar al constructor de Casilla con valores dummy
        // (Grupo no es una casilla física, pero debe cumplir con la jerarquía)
        super("Grupo", "Grupo", -1, 0, null);
        this.colorGrupo = "";
        this.numCasillas = 0;
    }

    // Constructor con 2 propiedades
    public Grupo(Propiedad p1, Propiedad p2, String colorGrupo) {
        this();
        this.colorGrupo = colorGrupo;
        anadirPropiedad(p1);
        anadirPropiedad(p2);
    }

    // Constructor con 3 propiedades
    public Grupo(Propiedad p1, Propiedad p2, Propiedad p3, String colorGrupo) {
        this();
        this.colorGrupo = colorGrupo;
        anadirPropiedad(p1);
        anadirPropiedad(p2);
        anadirPropiedad(p3);
    }


     // Añadir propiedad al grupo.

    public void anadirPropiedad(Propiedad p) {
        if (p != null && !miembros.contains(p)) {
            miembros. add(p);
            p.setGrupo(this);
            numCasillas = miembros.size();
        }
    }


    //  Verificar si un jugador es dueño de todo el grupo.

    public boolean esDuenhoGrupo(Jugador jugador) {
        if (jugador == null || miembros.isEmpty()) return false;

        for (Propiedad p : miembros) {
            if (p.getDuenho() == null || ! p.getDuenho().equals(jugador))
                return false;
        }
        return true;
    }

    // Getters y setters
    public String getColorGrupo() { return colorGrupo; }
    public void setColorGrupo(String colorGrupo) {
        this.colorGrupo = colorGrupo;
        this.nombre = colorGrupo;  // Actualizar el nombre heredado
    }
    public ArrayList<Propiedad> getMiembros() { return miembros; }
    public int getNumCasillas() { return numCasillas; }


     //Implementación de métodos abstractos de Casilla.
     // Grupo NO se evalúa como casilla normal (no es física en el tablero).

    @Override
    public boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada, ArrayList<Jugador> todosJugadores) {
        // Grupo no es una casilla física, este método no se usa
        return true;
    }

    @Override
    public String infoCasilla() {
        StringBuilder sb = new StringBuilder();
        sb.append("{\n");
        sb.append("tipo: grupo,\n");
        sb.append("color: ").append(colorGrupo).append(",\n");
        sb.append("numCasillas: ").append(numCasillas).append(",\n");
        sb.append("miembros: [");

        for (int i = 0; i < miembros.size(); i++) {
            sb.append(miembros.get(i).getNombre());
            if (i < miembros.size() - 1) {
                sb.append(", ");
            }
        }

        sb.append("]\n");
        sb.append("}");
        return sb. toString();
    }

    @Override
    public String toString() {
        return "Grupo " + colorGrupo + " (" + numCasillas + " casillas)";
    }
}