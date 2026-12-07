package partida;

import monopoly.*;

import java.util.ArrayList;
import java.util.Random;

//Avatar:Representa al jugador en el tablero (una letra mayúscula aleatoria).
 //Se mueve por el tablero sumando posiciones; si pasa por "Salida" recibe SUMA_VUELTA.

public class Avatar {

    //Atributos
    private String id; // Identificador: una letra mayúscula generada aleatoriamente.
    private String tipo; // Sombrero, Esfinge, Pelota, Coche
    private Jugador jugador; // Jugador al que pertenece ese avatar.
    private Casilla lugar; // Casilla actual del avatar.

    //Constructor vacío
    public Avatar() {
    }

    /* Constructor principal:
     * - Asigna tipo, jugador, y casilla inicial.
     * - Genera un ID único (A..Z) no repetido con los existentes.
     * - Inserta el avatar en la casilla inicial.
     */
    public Avatar(String tipo, Jugador jugador, Casilla lugar, ArrayList<Avatar> avCreados) {
        this.tipo = tipo; //el tipo de avatar será el qie me pasen.
        this.jugador = jugador;
        this.lugar = lugar;
        generarId(avCreados);//genera un id unico
        if (this.lugar != null) {//si la casilla inicial no es nula
            this.lugar.anhadirAvatar(this);//añade el avatar a la casilla inicial
        }
    }

    //Movimiento del avatar:
     //Recorre el tablero por índice absoluto (0..39).
     // Si se supera el final (posición nueva < anterior) se considera que pasó por Salida y cobra SUMA_VUELTA.
     //Actualiza la lista de avatares de las casillas origen/destino.

    public void moverAvatar(ArrayList<ArrayList<Casilla>> casillas, int valorTirada) {
        if (casillas == null || casillas.isEmpty() || lugar == null) return;//si las casillas son nulas o vacías o la casilla actual es nula, no hace nada

        int posActual = lugar.getPosicion();//posición actual del avatar
        int nuevaPos = (posActual + Math.max(0, valorTirada)) % 40;//nueva posición del avatar, asegurándose de que el valor de la tirada no sea negativo
        // de 0 a valor tirada mod 40 para que no se pase de 39
        boolean pasoSalida = nuevaPos < posActual;//si la nueva posición es menor que la actual, significa que pasó por Salida y le toca cobrar

        // Encontrar casilla por índice absoluto
        Casilla destino = null;//casilla destino inicializada a nula
        for (ArrayList<Casilla> lado : casillas) {//recorre cada lado del tablero
            for (Casilla c : lado) {//recorre cada casilla del lado
                if (c.getPosicion() == nuevaPos) { destino = c; break; }//si la posición de la casilla es igual a la nueva posición, asigna la casilla destino y sale del bucle
            }
            if (destino != null) break;//si ya encontró la casilla destino, sale del bucle
        }
        if (destino == null) return;//si no encontró la casilla destino, no hace nada

        // Sacar del origen
        lugar.eliminarAvatar(this);//elimina el avatar de la casilla actual

        // Cobro por pasar por Salida
        if (pasoSalida && jugador != null) {//si pasó por Salida y el jugador no es nulo
            jugador.sumarFortuna(Valor.SUMA_VUELTA);//suma la fortuna del jugador con la cantidad correspondiente
            jugador.setVueltas(jugador.getVueltas() + 1);//incrementa el número de vueltas del jugador
            Juego.getConsola().imprimir("Ha pasado por la salida se le incrementa " + Valor.SUMA_VUELTA + " a su fortuna. Fortuna actual: " + jugador.getFortuna());
            jugador.sumarPorSalida(Valor.SUMA_VUELTA);

        }

        // Colocar en destino
        this.lugar = destino;//actualiza la casilla actual del avatar a la casilla destino
        destino.anhadirAvatar(this);//añade el avatar a la casilla destino
    }

    /* Genera una letra mayúscula única (A..Z) como ID para el avatar. */
    private void generarId(ArrayList<Avatar> avCreados) {
        Random rng = new Random();//crea un objeto Random para generar números aleatorios
        while (true) {//bucle infinito hasta que encuentre un ID único
            char ch = (char) ('A' + rng.nextInt(26));//genera una letra mayúscula aleatoria entre A y Z
            //nextInt(26) genera un número entre 0 y 25, que se suma a 'A' para obtener una letra mayúscula
            String cand = String.valueOf(ch);//convierte el carácter a String para compararlo con los IDs existentes
            //valueOf(ch) convierte el carácter a String
            boolean repetido = false;//variable para comprobar si el ID ya existe
            if (avCreados != null) {//si la lista de avatares creados no es nula
                for (Avatar a : avCreados) {//recorre cada avatar en la lista
                    if (a != null && cand.equals(a.getId())) { repetido = true; break; }//si el avatar no es nulo y el ID candidato ya existe, marca como repetido y sale del bucle
                }
            }
            if (!repetido) {//si el ID no está repetido
                this.id = cand;//asigna el ID al avatar
                if (avCreados != null) avCreados.add(this);//añade el avatar a la lista de avatares creados si la lista no es nula
                return;
            }
        }
    }

    // Getters y setters necesarios
    public String getId() { return id; }
    public String getTipo() { return tipo; }
    public Jugador getJugador() { return jugador; }
    public Casilla getLugar() { return lugar; }
    public void setLugar(Casilla lugar) { this.lugar = lugar; }
}