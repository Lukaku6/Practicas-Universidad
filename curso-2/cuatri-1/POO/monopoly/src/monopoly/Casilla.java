package monopoly;

import partida.Avatar;
import partida.Jugador;

import java.util.ArrayList;
import java.util.LinkedHashSet;
import java.util.Set;

import monopoly.exceptions.*;

public abstract class Casilla {

    protected String nombre;
    protected String tipo;
    protected int posicion;
    protected float valor;
    protected float hipoteca;
    protected float impuesto;

    protected Jugador duenho;
    protected ArrayList<Avatar> avatares = new ArrayList<>();

    // Para Grupo (solo para los tipos Propiedad)
    protected Grupo grupo;

    // Estadísticas
    protected int visitas = 0;
    protected int ingresosTotales = 0;

    // Referencias globales
    protected static Tablero tablero;
    protected static Parking parkingGlobal;
    protected static Casilla carcelGlobal;

    public Casilla(String nombre, String tipo, int posicion, float valor, Jugador banca) {
        this.nombre = nombre;
        this.tipo = tipo;
        this.posicion = posicion;
        this.valor = valor;
        this.duenho = banca;
    }

    // Métodos obligatorios
    public abstract boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada, ArrayList<Jugador> todosJugadores);
    public abstract String infoCasilla();

    // Métodos comunes
    public void incrementarVisita() { visitas++; }
    public void sumarIngresos(int cantidad) { ingresosTotales += cantidad; }
    public void anhadirAvatar(Avatar avatar) { avatares.add(avatar); }
    public void eliminarAvatar(Avatar avatar) { avatares.remove(avatar); }
    public boolean estaAvatar() { return ! avatares.isEmpty(); }
    public String casEnVenta() { return ""; }

    // Compra de casilla
    public void comprarCasilla(Jugador solicitante, Jugador banca) throws UsuarioException {
        boolean comprable = "Solar".equals(tipo) || "Servicios".equals(tipo) || "Transporte".equals(tipo);
        if (!comprable) {
            throw new UsuarioException("No se puede comprar la casilla " + nombre + ".");
        }
        if (duenho != null && ! duenho.equals(banca)) {
            throw new NoEsDuenhoException(solicitante. getNombre(), nombre);
        }

        int precio = (int) valor;
        if (solicitante. getFortuna() >= precio) {
            solicitante.sumarFortuna(-precio);
            solicitante.sumarGastos(precio);
            this.duenho = solicitante;
            solicitante.sumarDineroInvertido(precio);
            solicitante.anhadirPropiedad(this);
            Juego.getConsola().imprimir("El jugador " + solicitante.getNombre() + " compra la casilla " + nombre + " por " + precio + "€.  Su fortuna actual es " + (int) solicitante.getFortuna() + "€.");
        } else {
            throw new FondosInsuficientesException("Comprar " + nombre + " (" + precio + "€)");
        }
    }

    // Getters básicos
    public float getImpuesto() { return impuesto; }
    public String getNombre() { return nombre; }
    public String getTipo() { return tipo; }
    public float getValor() { return valor; }
    public int getPosicion() { return posicion; }
    public Jugador getDuenho() { return duenho; }
    public ArrayList<Avatar> getAvatares() { return avatares; }
    public Grupo getGrupo() { return grupo; }
    public void setGrupo(Grupo g) { this.grupo = g; }

    public boolean isHipotecada() { return false; }
    public void setHipotecada(boolean h) {}
    public float getHipoteca() { return hipoteca; }

    public ArrayList<Edificio> getEdificios() { return new ArrayList<>(); }
    public void agregarEdificio(Edificio e) {}
    public void eliminarEdificio(Edificio e) {}
    public int contarEdificiosTipo(String tipo) { return 0; }

    public int getPrecioCasa() { return 0; }
    public int getPrecioHotel() { return 0; }
    public int getPrecioPiscina() { return 0; }
    public int getPrecioPista() { return 0; }
    public int getAlquilerCasa() { return 0; }
    public int getAlquilerHotel() { return 0; }
    public int getAlquilerPiscina() { return 0; }
    public int getAlquilerPista() { return 0; }
    public boolean perteneceGrupoCompleto(Jugador j) { return false; }

    public boolean estaAvatar(Avatar avatar) { return avatares.contains(avatar); }
    public int FrecuenciaVisita() { return this.visitas; }

    @Override
    public String toString() { return nombre; }

    public int getVisitas() { return visitas; }
    public int getIngresosTotales() { return ingresosTotales; }

    // Métodos estáticos
    public static void setTablero(Tablero t) { tablero = t; }
    public static void setParkingGlobal(Parking p) { parkingGlobal = p; }
    public static void setCarcelGlobal(Casilla c) { carcelGlobal = c; }

    // Getter para parkingGlobal
    public static Parking getParkingGlobal() { return parkingGlobal; }
}