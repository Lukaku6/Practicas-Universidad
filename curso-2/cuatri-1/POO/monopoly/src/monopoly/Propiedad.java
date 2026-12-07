package monopoly;

import partida.Jugador;
import java.util.ArrayList;

public abstract class Propiedad extends Casilla {//clase abstracta que representa una propiedad en el juego de Monopoly

    //protected como en Casilla para que las subclases puedan acceder directamente

    protected boolean hipotecada = false;
    protected Grupo grupo;
    protected ArrayList<Edificio> edificios = new ArrayList<>();

    public Propiedad(String nombre, String tipo, int posicion, float precio, Jugador banca) {
        super(nombre, tipo, posicion, precio, banca);
        this.hipoteca = precio / 2.0f;
    }//constructor de la clase Propiedad que llama al constructor de la clase base Casilla

    //getters necesarios para Juego

    public boolean isHipotecada() {
        return hipotecada;
    }

    public void setHipotecada(boolean h) {
        this.hipotecada = h;
    }

    public Grupo getGrupo() {
        return grupo;
    }

    public ArrayList<Edificio> getEdificios() {
        return edificios;
    }

    public int contarEdificiosTipo(String tipo) {
        int count = 0;
        for (Edificio e : edificios) {
            if (e.getTipo().equalsIgnoreCase(tipo)) count++;
        }
        return count;
    }

    public boolean perteneceGrupoCompleto(Jugador j) {
        return grupo != null && grupo.esDuenhoGrupo(j);
    }

    public float getHipoteca() {
        return hipoteca;
    }

    public Jugador getDuenho() {
        return duenho;
    }

    // Métodos

    public boolean perteneceAJugador(Jugador jugador) {
        return duenho != null && duenho.equals(jugador);
    }

    public void hipotecar() {
        this.hipotecada = true;
    }

    public void comprar(Jugador comprador) {
        this.duenho = comprador;
        comprador.anhadirPropiedad(this);
    }

    public abstract float alquiler(int tirada);

    public abstract float valor();

    public void setGrupo(Grupo g) {
        this.grupo = g;
    }

    public void agregarEdificio(Edificio e) {
        if (e != null) edificios.add(e);
    }

    public void eliminarEdificio(Edificio e) {
        edificios.remove(e);
    }

    @Override//sobrescribe el metodo casEnVenta de la clase Casilla
    public String casEnVenta() {
        if (duenho != null && "Banca".equalsIgnoreCase(duenho.getNombre())) {
            StringBuilder sb = new StringBuilder();
            sb.append("{\n");
            sb.append("tipo: ").append(tipo.toLowerCase()).append(",\n");
            if ("Solar".equals(tipo) && grupo != null) {
                sb.append("grupo: ").append(grupo.getColorGrupo()).append(",\n");
            }
            sb.append("valor: ").append((int) valor).append("\n");
            sb.append("}");
            return sb.toString();
        }
        return "";
    }
    public boolean alquiler() {
        return true; // o false según como lo uses
    }


    @Override//sobrescribe el metodo infoCasilla de la clase Casilla
    public String infoCasilla() {
        return "{ tipo: propiedad, nombre: " + nombre + " }";
    }
}
