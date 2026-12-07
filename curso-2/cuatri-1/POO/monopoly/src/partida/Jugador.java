package partida;

import java.util.ArrayList;

import monopoly.*;

//Jugador:
 //- Mantiene nombre, avatar, fortuna y propiedades.
 // - Gestiona estado de cárcel y sus intentos de salida.

public class Jugador {

    //Atributos (del esqueleto)
    private String nombre;
    private Avatar avatar;
    private float fortuna;
    private float gastos;
    private boolean enCarcel;
    private int tiradasCarcel;
    private int vueltas;
    private ArrayList<Casilla> propiedades;


    //campos para estadisticas:
    //NUEVOS CAMPOS PARA ESTADÍSTICAS
    private float dineroInvertido = 0;
    private float pagoTasasEImpuestos = 0;
    private float pagoDeAlquileres = 0;
    private float cobroDeAlquileres = 0;
    private float cobroPorSalida = 0;
    private float premiosOBote = 0;
    private int vecesEnCarcel = 0;


    //Constructor vacío. Se usará para crear la banca.
    public Jugador() {
        this.nombre = "Banca";
        this.avatar = null;
        this.fortuna = Valor.FORTUNA_BANCA; // según esqueleto
        this.gastos = 0;//Al iniciar  no ha gastado nada
        this.enCarcel = false;// al iniciar no está en la cárcel
        this.tiradasCarcel = 0; // al iniciar no ha intentado salir de la cárcel
        this.vueltas = 0; // al iniciar no ha dado vueltas al tablero
        this.propiedades = new ArrayList<>();
    }

    /* Constructor principal:
     * - Crea un jugador normal con su fortuna inicial (Valor.FORTUNA_INICIAL).
     * - Crea y registra su avatar en la casilla de inicio.
     */
    public Jugador(String nombre, String tipoAvatar, Casilla inicio, ArrayList<Avatar> avCreados) {
        this.nombre = nombre;
        this.fortuna = Valor.FORTUNA_INICIAL;
        this.gastos = 0;
        this.enCarcel = false;
        this.tiradasCarcel = 0;
        this.vueltas = 0;
        this.propiedades = new ArrayList<>();
        this.avatar = new Avatar(tipoAvatar, this, inicio, avCreados);
    }

    // Añadir/quitar propiedades
    public void anhadirPropiedad(Casilla casilla) {
        if (casilla != null && !propiedades.contains(casilla)) propiedades.add(casilla);//añade la casilla a las propiedades si no es nula y no está ya en la lista
    }

    public void eliminarPropiedad(Casilla casilla) {//elimina la casilla de las propiedades
        propiedades.remove(casilla);
    }//aun no la usamos en esta entrega pero si la usaremos en las proximas


    // Modificar fortuna (suma o resta si el valor es negativo)
    public void sumarFortuna(float valor) {
        this.fortuna += valor;
    }//suma la fortuna del jugador con el valor pasado como parámetro

    // Sumar gastos (estadística simple)
    public void sumarGastos(float valor) {
        this.gastos += valor;
    }//suma los gastos del jugador con el valor pasado como parámetro

    /* Encarcelar al jugador:
     * - Mueve su avatar a la casilla "Carcel" (buscándola en el tablero).
     * - Marca estado enCarcel y resetea contador de intentos.
     */
    public void encarcelar(ArrayList<ArrayList<Casilla>> pos) {
        if (avatar != null && pos != null) {//si el avatar y las posiciones no son nulas
            // Buscar cárcel
            Casilla carcel = null;//inicializa la casilla cárcel a nula
            for (ArrayList<Casilla> lado : pos) {//recorre cada lado del tablero
                for (Casilla c : lado) {//recorre cada casilla del lado
                    if ("Carcel".equalsIgnoreCase(c.getNombre())) {//si el nombre de la casilla es "Carcel" (ignorando mayúsculas/minúsculas)
                        carcel = c; break;//asigna la casilla cárcel y sale del bucle
                    }
                    // Usamos  equalsIgnoreCase para evitar problemas con mayúsculas/minúsculas
                }
                if (carcel != null) break;//si ya encontró la casilla cárcel, sale del bucle
            }
            if (carcel != null) {//si encontró la casilla cárcel
                if (avatar.getLugar() != null) avatar.getLugar().eliminarAvatar(avatar);//elimina el avatar de su casilla actual
                avatar.setLugar(carcel);//actualiza la casilla actual del avatar a la cárcel
                carcel.anhadirAvatar(avatar);//añade el avatar a la cárcel
            }
        }
        this.enCarcel = true;//marca al jugador como en la cárcel
        this.tiradasCarcel = 0;//resetea el contador de intentos de salida de la cárcel
        this.incrementarVecesCarcel();
    }


    // Getters y setters necesarios
    public String getNombre() { return nombre; }
    public Avatar getAvatar() { return avatar; }
    public float getFortuna() { return fortuna; }
    public boolean isEnCarcel() { return enCarcel; }
    public void setEnCarcel(boolean enCarcel) { this.enCarcel = enCarcel; }
    public int getTiradasCarcel() { return tiradasCarcel; }
    public void setTiradasCarcel(int tiradasCarcel) { this.tiradasCarcel = tiradasCarcel; }
    public int getVueltas() { return vueltas; }
    public void setVueltas(int vueltas) { this.vueltas = vueltas; }
    public ArrayList<Casilla> getPropiedades() { return propiedades; }

    //getters y setters de estadísticas:
    public float getDineroInvertido() { return dineroInvertido; }
    public float getPagoTasasEImpuestos() { return pagoTasasEImpuestos; }
    public float getPagoDeAlquileres() { return pagoDeAlquileres; }
    public float getCobroDeAlquileres() { return cobroDeAlquileres; }
    public float getCobroPorSalida() { return cobroPorSalida; }
    public float getPremiosOBote() { return premiosOBote; }
    public int getVecesEnCarcel() { return vecesEnCarcel; }

    public void sumarDineroInvertido(float cantidad) { dineroInvertido += cantidad; }
    public void sumarPagoTasas(float cantidad) { pagoTasasEImpuestos += cantidad; }
    public void sumarPagoAlquiler(float cantidad) { pagoDeAlquileres += cantidad; }
    public void sumarCobroAlquiler(float cantidad) { cobroDeAlquileres += cantidad; }
    public void sumarPorSalida(float cantidad) { cobroPorSalida += cantidad; }
    public void sumarPremiosOBote(float cantidad) { premiosOBote += cantidad; }
    public void incrementarVecesCarcel() { vecesEnCarcel++; }

    public void setAvatar(Avatar avatar) { this.avatar = avatar; }

}