package monopoly;

import partida.Jugador;
import java.util.ArrayList;


//Caja (Comunidad):Contiene TODA la lógica de las cartas de Comunidad.

public final class AccionCaja extends Accion {//clase final que representa la casilla de Caja de Comunidad
    // Usa la jerarquía Carta. CajaComunidad para representar las cartas de Comunidad.
    // No tiene lógica propia, toda la lógica está en las cartas.
    // Hereda de Accion, que a su vez hereda de Casilla.
    // Cada vez que un jugador cae en esta casilla, se le asigna una carta de Comunidad
    // y se ejecuta la acción correspondiente.


    //static: una sola copia compartida por todas las instancias de AccionCaja
    //private: accesible solo dentro de la clase AccionCaja
    private static int contadorComunidad = 0;//contador para llevar el seguimiento de las cartas de comunidad
    private static final ArrayList<Carta> cartasComunidad = new ArrayList<>();//lista de cartas de comunidad


    static {//bloque de inicialización estático para llenar la lista de cartas de comunidad, se ejecuta una vez al cargar la clase
        // Añade las cartas de Comunidad a la lista
        cartasComunidad.add(new CajaComunidad(1, "Comunidad", "Paga 500.000€ por un fin de semana en un balneario de 5 estrellas.", "pagar", 500000, null, false));
        cartasComunidad.add(new CajaComunidad(2, "Comunidad", "Te investigan por fraude de identidad. Ve a la Cárcel. Ve directamente sin pasar por la casilla de Salida y sin cobrar los 2.000.000€.", "carcel", 0, "Carcel", false));
        cartasComunidad.add(new CajaComunidad(3, "Comunidad", "Colócate en la casilla de Salida. Cobra 2.000.000€.", "mover", 2000000, "Salida", false));
        cartasComunidad.add(new CajaComunidad(4, "Comunidad", "Devolución de Hacienda. Cobra 500.000€.", "cobrar", 500000, null, false));
        cartasComunidad.add(new CajaComunidad(5, "Comunidad", "Retrocede hasta Solar1 para comprar antigüedades exóticas.", "mover", 0, "Solar1", false));
        cartasComunidad.add(new CajaComunidad(6, "Comunidad", "Ve a Solar20 para disfrutar del San Fermín. Si pasas por la casilla de Salida, cobra 2.000.000€.", "mover", 0, "Solar20", true));
    }

    //accion caja constructor, super llama al constructor de la clase base Accion con los parametros nombre,posicion,banca y este a su vez llama al constructor de Casilla
    public AccionCaja(int posicion, Jugador banca) {
        super("Comunidad", posicion, banca);
    }

    //   EVALUAR CAÍDA EN CAJA DE COMUNIDAD
    @Override//sobrescribe el metodo evaluarCasilla de la clase Accion
    public boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada, ArrayList<Jugador> todosJugadores) {

        if (actual == null) return true;//si el jugador actual es nulo, devuelve true para evitar errores

        this.incrementarVisita();//incrementa el contador de visitas a esta casilla
        return procesarCarta(actual, banca, todosJugadores);//procesa la carta de comunidad para el jugador actual
    }


    //   PROCESAR CARTA
    private boolean procesarCarta(Jugador actual, Jugador banca, ArrayList<Jugador> todos) {//procesa la carta de comunidad para el jugador actual
        Carta carta = obtenerCarta();//obtiene la siguiente carta de comunidad
        // Muestra la carta al jugador
        Juego.getConsola().imprimir(actual.getNombre() + ", elige una carta: " + carta.getId());
        Juego.getConsola().imprimir("Acción: " + carta.getDescripcion());
        //getConsola() obtiene la consola del juego para imprimir mensajes al jugador.
        //getConsola hace que el juego sea interactivo y el jugador pueda ver las acciones que se realizan pq la consola muestra mensajes.
        // con getConsola se imprme por cosola el nombre del jugador actual y la descripcion de la carta que ha sacado

        return ejecutarAccionCartas(carta, actual, banca, todos);//ejecuta la accion correspondiente a la carta y devuelve el resultado
    }

    private Carta obtenerCarta() {//obtiene la siguiente carta de comunidad de la lista
        // Obtiene la carta de comunidad correspondiente al contador y actualiza el contador
        Carta carta = cartasComunidad.get(contadorComunidad % cartasComunidad.size());//Aritmética modular para asegurar que el contador no exceda el tamaño de la lista
        // Actualiza el contador para la siguiente carta.
        contadorComunidad = (contadorComunidad + 1) % cartasComunidad.size();
        return carta;
    }

    //   EJECUTAR ACCIÓN SEGÚN LA CARTA
    //ejecuta la accion correspondiente a la carta de comunidad
    private boolean ejecutarAccionCartas(Carta carta, Jugador actual, Jugador banca, ArrayList<Jugador> todosJugadores) {

        switch (carta.getAccion()) {
            case "mover":
                return moverACasilla(carta, actual, banca);

            case "cobrar":
                return cobrarDinero(carta, actual);

            case "pagar":
                return pagarDinero(carta, actual);

            case "pagarTodos":
                return pagarATodos(carta, actual, todosJugadores);

            case "carcel":
                return irACarcel(actual);

            case "retroceder":
                return retrocederCasillas(carta, actual, banca);

            default:
                return true;
        }
    }


    //   COBRAR
    private boolean cobrarDinero(Carta carta, Jugador actual) {//cobrar dinero segun la carta de comunidad
        actual.sumarFortuna(carta.getCantidad());
        actual.sumarPremiosOBote(carta.getCantidad());
        //suma la cantidad de dinero indicada en la carta a la fortuna del jugador actual
        Juego.getConsola().imprimir("Cobras " + carta.getCantidad() + "€");
        return true;
    }


    //   PAGAR
    private boolean pagarDinero(Carta carta, Jugador actual) {// pagar dinero segun la carta de comunidad
        if (actual.getFortuna() >= carta.getCantidad()) {//si el jugador actual tiene suficiente dinero para pagar la cantidad indicada en la carta

            actual.sumarFortuna(-carta.getCantidad());
            actual.sumarGastos(carta.getCantidad());//suma la cantidad de dinero indicada en la carta a los gastos del jugador actual

            Juego.getConsola().imprimir("Pagas " + carta.getCantidad() + "€");
            return true;

        } else {
            Juego.getConsola().imprimir("No tienes suficiente dinero para pagar "
                    + carta.getCantidad() + "€. Debes hipotecar propiedades.");
            return false;
        }
    }


    //   PAGAR A TODOS
    private boolean pagarATodos(Carta carta, Jugador actual, ArrayList<Jugador> todosJugadores) {// pagar a todos los jugadores segun la carta de comunidad

        int total = carta.getCantidad() * (todosJugadores.size() - 1);//calcula el total que debe pagar el jugador actual a todos los demas jugadores
        // (size -1) porque no se paga a uno mismo

        if (actual.getFortuna() >= total) {//si el jugador actual tiene suficiente dinero para pagar el total
            for (Jugador j : todosJugadores) {
                if (!j.equals(actual)) {//si el jugador j no es el jugador actual
                    actual.sumarFortuna(-carta.getCantidad());
                    actual.sumarGastos(carta.getCantidad());
                    j.sumarFortuna(carta.getCantidad());
                }
            }
            Juego.getConsola().imprimir("Pagas " + carta.getCantidad() + "€ a cada jugador");
            return true;

        } else {
            Juego.getConsola().imprimir("No tienes suficiente dinero para pagar a todos.");
            return false;
        }
    }


    //   IR A CÁRCEL
    private boolean irACarcel(Jugador actual) {

        // Encuentra la casilla de la cárcel en el tablero
        if (carcelGlobal != null && actual.getAvatar() != null) {

            // Elimina el avatar del jugador de su casilla actual
            Casilla origen = actual.getAvatar().getLugar();
            if (origen != null)
                origen.eliminarAvatar(actual.getAvatar());

            // Mueve el avatar del jugador a la cárcel
            actual.getAvatar().setLugar(carcelGlobal);
            carcelGlobal.anhadirAvatar(actual.getAvatar());

            // Actualiza el estado del jugador para reflejar que está en la cárcel
            actual.setEnCarcel(true);
            actual.setTiradasCarcel(0);
            actual.incrementarVecesCarcel();

            Juego.getConsola().imprimir("Vas directamente a la cárcel sin pasar por la salida.");
        }

        return true;
    }


    //   MOVER A CASILLA
    private boolean moverACasilla(Carta carta, Jugador actual, Jugador banca) {
        // Mueve al jugador a la casilla indicada en la carta
        if (tablero == null) {
            Juego.getConsola().imprimir("Te mueves a " + carta.getDestino());
            return true;
        }
        // Encuentra la casilla destino en el tablero
        Casilla destino = tablero.encontrar_casilla(carta.getDestino());
        if (destino == null) {
            Juego.getConsola().imprimir("Error: Casilla destino no encontrada: " + carta.getDestino());
            return true;
        }
        // Mueve el avatar del jugador a la casilla destino
        Casilla origen = actual.getAvatar().getLugar();
        int posOrigen = origen.getPosicion();
        int posDestino = destino.getPosicion();
        // Elimina el avatar del jugador de su casilla actual
        origen.eliminarAvatar(actual.getAvatar());
        actual.getAvatar().setLugar(destino);
        destino.anhadirAvatar(actual.getAvatar());
        // Si la carta indica pasar por la salida y se ha pasado, cobra 2.000.000€
        if (carta.isPasarPorSalida() && posDestino < posOrigen) {
            actual.sumarFortuna(2000000);
            actual.sumarPorSalida(2000000);
            Juego.getConsola().imprimir("Has pasado por la salida y cobras 2.000.000€");
        }
        // Informa al jugador del movimiento
        Juego.getConsola().imprimir("Te mueves a " + carta.getDestino());
        // Si la carta indica una cantidad a cobrar, la cobra
        if (carta.getCantidad() > 0) {
            actual.sumarFortuna(carta.getCantidad());
            Juego.getConsola().imprimir("Cobras " + carta.getCantidad() + "€");
        }

        return destino.evaluarCasilla(actual, banca, 0, null);
    }


    //   RETROCEDER CASILLAS
    private boolean retrocederCasillas(Carta carta, Jugador actual, Jugador banca) {
// Retrocede al jugador la cantidad de casillas indicada en la carta
        if (tablero == null) {//si el tablero es nulo, no se puede mover
            Juego.getConsola().imprimir("Retrocedes " + carta.getCantidad() + " casillas");
            return true;
        }

        // Calcula la nueva posición retrocediendo
        int posActual = actual.getAvatar().getLugar().getPosicion();
        int nuevaPos = (posActual - carta.getCantidad() + 40) % 40;

        // Encuentra la casilla destino en el tablero
        Casilla destino = tablero.encontrar_posicion(nuevaPos);

        if (destino != null) {//si la casilla destino no es nula, se mueve el avatar del jugador a la casilla destino
            // Mueve el avatar del jugador a la casilla destino

            Casilla origen = actual.getAvatar().getLugar();
            origen.eliminarAvatar(actual.getAvatar());
// Elimina el avatar del jugador de su casilla actual
            actual.getAvatar().setLugar(destino);
            destino.anhadirAvatar(actual.getAvatar());

            Juego.getConsola().imprimir("Retrocedes " + carta.getCantidad()
                    + " casillas hasta " + destino.getNombre());

            return destino.evaluarCasilla(actual, banca, 0, null);
        }

        return true;
    }
}