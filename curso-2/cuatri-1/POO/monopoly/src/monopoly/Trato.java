package monopoly;

import partida.Jugador;

import java.util.ArrayList;
import java.util.List;

// Representa un trato propuesto entre dos jugadores.Almacena listas de nombres de propiedades y cantidades de dinero (enteros).
 // La verificación final y la ejecución del intercambio se hace al aceptarlo.

public class Trato {
// Atributos del trato
    private final String id;
    private final Jugador jugadorPropone;
    private final Jugador jugadorDestinatario;

    // Propiedades que el jugador que propone ofrece
    private final List<String> propiedadesOfrecidas = new ArrayList<>();
    // Dinero que el jugador que propone ofrece (0 si no ofrece dinero)
    private final int dineroOfrecidoPorProponente;

    // Propiedades que se piden al jugador destinatario
    private final List<String> propiedadesSolicitadas = new ArrayList<>();
    // Dinero que se pide al destinatario (0 si no se pide dinero)
    private final int dineroSolicitadoAlDestinatario;

    // Constructor
    public Trato(String id, Jugador jugadorPropone, Jugador jugadorDestinatario,
                 List<String> propiedadesOfrecidas, int dineroOfrecidoPorProponente,
                 List<String> propiedadesSolicitadas, int dineroSolicitadoAlDestinatario) {
        this.id = id;
        this.jugadorPropone = jugadorPropone;
        this.jugadorDestinatario = jugadorDestinatario;
        if (propiedadesOfrecidas != null) this.propiedadesOfrecidas.addAll(propiedadesOfrecidas);
        this.dineroOfrecidoPorProponente = dineroOfrecidoPorProponente;
        if (propiedadesSolicitadas != null) this.propiedadesSolicitadas.addAll(propiedadesSolicitadas);
        this.dineroSolicitadoAlDestinatario = dineroSolicitadoAlDestinatario;
    }

    // Getters de los atributos
    public String getId() { return id; }
    public Jugador getJugadorPropone() { return jugadorPropone; }
    public Jugador getJugadorDestinatario() { return jugadorDestinatario; }

    public List<String> getPropiedadesOfrecidas() { return propiedadesOfrecidas; }
    public int getDineroOfrecidoPorProponente() { return dineroOfrecidoPorProponente; }

    public List<String> getPropiedadesSolicitadas() { return propiedadesSolicitadas; }
    public int getDineroSolicitadoAlDestinatario() { return dineroSolicitadoAlDestinatario; }

    // Descripción textual del trato en formato "cambiar (left, right)".
    public String descripcionTrato() {
        String izquierdo = textualizarLista(propiedadesOfrecidas, dineroOfrecidoPorProponente);
        String derecho = textualizarLista(propiedadesSolicitadas, dineroSolicitadoAlDestinatario);
        return "cambiar (" + izquierdo + ", " + derecho + ")";
    }
// Convierte listas de propiedades y dinero en una cadena legible.
    private String textualizarLista(List<String> propiedades, int dinero) {
        ArrayList<String> partes = new ArrayList<>();
        if (propiedades != null) {
            for (String p : propiedades) if (p != null && !p.trim().isEmpty()) partes.add(p.trim());
        }
        if (dinero > 0) partes.add(String.valueOf(dinero));
        if (partes.isEmpty()) return "-";
        return String.join(" y ", partes);
    }

    //Formato de la pregunta que se muestra al destinatario al proponer:Ej.: "Luis, ¿te doy Solar14 y tú me das Solar10?"
    public String preguntaAlDestinatario(String textoOfrecido, String textoSolicitado) {
        return jugadorDestinatario.getNombre() + ", ¿te doy " + textoOfrecido + " y tú me das " + textoSolicitado + "?";
    }

    //Mensaje resumen cuando el destinatario acepta (desde su perspectiva).
    public String resumenAceptadoDesdeDestinatario(String textoOfrecido, String textoSolicitado) {
        return "Se ha aceptado el siguiente trato con " + jugadorPropone.getNombre() + ": le doy " +
                textoSolicitado + " y " + jugadorPropone.getNombre() + " me da " + textoOfrecido + ".";
    }
}