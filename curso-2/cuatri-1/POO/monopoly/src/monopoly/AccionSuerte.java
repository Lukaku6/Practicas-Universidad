package monopoly;

import partida.Jugador;
import java.util.ArrayList;


 //Suerte:Contiene TODA la lógica de las cartas Suerte que antes estaba en Casilla.
 //Se mantiene absolutamente todo; adaptado para usar la jerarquía Carta/Suerte.

public final class AccionSuerte extends Accion {


    //  Cartas Suerte (ahora usan Carta)
    //igual que antes, pero ahora son objetos Carta de tipo Suerte.
    private static int contadorSuerte = 0;
    private static final ArrayList<Carta> cartasSuerte = new ArrayList<>();

    static {//Static block para inicializar las cartas de Suerte
        // Cartas de Suerte (convertidas a Suerte)
        cartasSuerte.add(new Suerte(1, "Suerte", "Decides hacer un viaje de placer. Avanza hasta Solar19. Si pasas por la casilla de Salida, cobra 2.000.000€.", "mover", 0, "Solar19", true));
        cartasSuerte.add(new Suerte(2, "Suerte", "Los acreedores te persiguen por impago. Ve a la Cárcel. Ve directamente sin pasar por la casilla de Salida y sin cobrar los 2.000.000€.", "carcel", 0, "Carcel", false));
        cartasSuerte.add(new Suerte(3, "Suerte", "¡Has ganado el bote de la lotería! Recibe 1.000.000€.", "cobrar", 1000000, null, false));
        cartasSuerte.add(new Suerte(4, "Suerte", "Has sido elegido presidente de la junta directiva. Paga a cada jugador 250.000€.", "pagarTodos", 250000, null, false));
        cartasSuerte.add(new Suerte(5, "Suerte", "¡Hora punta de tráfico! Retrocede tres casillas.", "retroceder", 3, null, false));
        cartasSuerte.add(new Suerte(6, "Suerte", "Te multan por usar el móvil mientras conduces. Paga 150.000€.", "pagar", 150000, null, false));
        cartasSuerte.add(new Suerte(7, "Suerte", "Avanza hasta la casilla de transporte más cercana. Si no tiene dueño, puedes comprarla. Si tiene dueño, paga al dueño el doble de la operación indicada.", "transporte", 0, null, false));
    }

    // constructor que llama al constructor de la clase base Accion
    public AccionSuerte(int posicion, Jugador banca) {
        super("Suerte", posicion, banca);
    }


    //   EVALUAR CAÍDA
    @Override//sobrescribe el metodo evaluarCasilla de la clase Accion
    //esto pasa pq Accion es abstracta y cada subclase implementa su propia accion
    //por eso aqui se implementa la logica de evaluarCasilla para las casillas de Suerte
    //y se sobreescribe el metodo abstracto de la clase base Accion
    public boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada,
                                  ArrayList<Jugador> todosJugadores) {

        if (actual == null) return true;

        this.incrementarVisita();

        return procesarCarta(actual, banca, todosJugadores);
    }

    //   PROCESAR CARTA
    //como antes, pero ahora usa Carta y la jerarquía de clases
    private boolean procesarCarta(Jugador actual, Jugador banca, ArrayList<Jugador> todos) {
        Carta carta = obtenerCarta();
        Juego.getConsola().imprimir(actual.getNombre() + ", elige una carta: " + carta.getId());
        Juego.getConsola().imprimir("Acción: " + carta.getDescripcion());
        return ejecutarAccionCartas(carta, actual, banca, todos);
    }
//carta que se obtiene de la lista de cartas de Suerte
    private Carta obtenerCarta() {
        Carta carta = cartasSuerte.get(contadorSuerte % cartasSuerte.size());
        contadorSuerte = (contadorSuerte + 1) % cartasSuerte.size();
        return carta;
    }


    //   EJECUTAR ACCIÓN SEGÚN CARTA
    private boolean ejecutarAccionCartas(Carta carta, Jugador actual,
                                         Jugador banca, ArrayList<Jugador> todosJugadores) {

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

            case "transporte":
                return irTransporteCercano(actual, banca);

            default:
                return true;
        }
    }

    //LAS ACCIONES ESPECÍFICAS DE CADA CARTA:
    //son las mismas que antes de accion caja, pero adaptadas a la jerarquía Carta/Suerte.
    //   COBRAR
    private boolean cobrarDinero(Carta carta, Jugador actual) {
        actual.sumarFortuna(carta.getCantidad());
        actual.sumarPremiosOBote(carta.getCantidad());
        Juego.getConsola().imprimir("Cobras " + carta.getCantidad() + "€");
        return true;
    }


    //   PAGAR
    private boolean pagarDinero(Carta carta, Jugador actual) {
        if (actual.getFortuna() >= carta.getCantidad()) {

            actual.sumarFortuna(-carta.getCantidad());
            actual.sumarGastos(carta.getCantidad());

            Juego.getConsola().imprimir("Pagas " + carta.getCantidad() + "€");
            return true;

        } else {
            Juego.getConsola().imprimir("No tienes suficiente dinero para pagar "
                    + carta.getCantidad() + "€. Debes hipotecar propiedades.");
            return false;
        }
    }

    //   PAGAR A TODOS
    private boolean pagarATodos(Carta carta, Jugador actual,
                                ArrayList<Jugador> todosJugadores) {

        int total = carta.getCantidad() * (todosJugadores.size() - 1);

        if (actual.getFortuna() >= total) {
            for (Jugador j : todosJugadores) {
                if (!j.equals(actual)) {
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

        if (carcelGlobal != null && actual.getAvatar() != null) {

            Casilla origen = actual.getAvatar().getLugar();
            if (origen != null) origen.eliminarAvatar(actual.getAvatar());

            actual.getAvatar().setLugar(carcelGlobal);
            carcelGlobal.anhadirAvatar(actual.getAvatar());

            actual.setEnCarcel(true);
            actual.setTiradasCarcel(0);
            actual.incrementarVecesCarcel();

            Juego.getConsola().imprimir("Vas directamente a la cárcel sin pasar por la salida.");
        }

        return true;
    }


    //   MOVER A CASILLA (de carta mover)
    private boolean moverACasilla(Carta carta, Jugador actual, Jugador banca) {

        if (tablero == null) {
            Juego.getConsola().imprimir("Te mueves a " + carta.getDestino());
            return true;
        }

        Casilla destino = tablero.encontrar_casilla(carta.getDestino());
        if (destino == null) {
            Juego.getConsola().imprimir("Error: Casilla destino no encontrada: " + carta.getDestino());
            return true;
        }

        Casilla origen = actual.getAvatar().getLugar();
        int posOrigen = origen.getPosicion();
        int posDestino = destino.getPosicion();

        // mover
        origen.eliminarAvatar(actual.getAvatar());
        actual.getAvatar().setLugar(destino);
        destino.anhadirAvatar(actual.getAvatar());

        // pasar salida
        if (carta.isPasarPorSalida() && pasoPorSalida(posOrigen, posDestino)) {
            actual.sumarFortuna(2000000);
            actual.sumarPorSalida(2000000);
            Juego.getConsola().imprimir("Has pasado por la salida y cobras 2.000.000€");
        }

        Juego.getConsola().imprimir("Te mueves a " + carta.getDestino());

        if (carta.getCantidad() > 0) {
            actual.sumarFortuna(carta.getCantidad());
            Juego.getConsola().imprimir("Cobras " + carta.getCantidad() + "€");
        }

        return destino.evaluarCasilla(actual, banca, 0, null);
    }

    private boolean pasoPorSalida(int origen, int destino) {
        return destino < origen;
    }


    //   RETROCEDER
    private boolean retrocederCasillas(Carta carta, Jugador actual, Jugador banca) {

        if (tablero == null) {
            Juego.getConsola().imprimir("Retrocedes " + carta.getCantidad() + " casillas");
            return true;
        }

        int posActual = actual.getAvatar().getLugar().getPosicion();
        int nuevaPos = (posActual - carta.getCantidad() + 40) % 40;

        Casilla destino = tablero.encontrar_posicion(nuevaPos);

        if (destino != null) {

            Casilla origen = actual.getAvatar().getLugar();
            origen.eliminarAvatar(actual.getAvatar());

            actual.getAvatar().setLugar(destino);
            destino.anhadirAvatar(actual.getAvatar());

            Juego.getConsola().imprimir("Retrocedes " + carta.getCantidad()
                    + " casillas hasta " + destino.getNombre());

            return destino.evaluarCasilla(actual, banca, 0, null);
        }

        return true;
    }


    //   IR AL TRANSPORTE MÁS CERCANO

    private boolean irTransporteCercano(Jugador actual, Jugador banca) {

        if (tablero == null) {
            Juego.getConsola().imprimir("Te mueves al transporte más cercano");
            return true;
        }

        int posActual = actual.getAvatar().getLugar().getPosicion();
        Casilla transporteCercano = null;
        int menorDist = Integer.MAX_VALUE;

        for (ArrayList<Casilla> lado : tablero.getPosiciones()) {
            for (Casilla c : lado) {
                if ("Transporte".equals(c.getTipo())) {
                    int dist = (c.getPosicion() - posActual + 40) % 40;
                    if (dist > 0 && dist < menorDist) {
                        menorDist = dist;
                        transporteCercano = c;
                    }
                }
            }
        }

        if (transporteCercano != null) {

            Casilla origen = actual.getAvatar().getLugar();
            origen.eliminarAvatar(actual.getAvatar());

            actual.getAvatar().setLugar(transporteCercano);
            transporteCercano.anhadirAvatar(actual.getAvatar());

            Juego.getConsola().imprimir("Te mueves al transporte más cercano: " + transporteCercano.getNombre());

            if (transporteCercano.getDuenho() == null || transporteCercano.getDuenho().equals(banca)) {
                Juego.getConsola().imprimir("Esta casilla de transporte está disponible para comprar");
                return transporteCercano.evaluarCasilla(actual, banca, 0, null);
            }

            if (!transporteCercano.getDuenho().equals(actual)) {

                int alquilerDoble = 250000 * 2;

                if (actual.getFortuna() >= alquilerDoble) {

                    actual.sumarFortuna(-alquilerDoble);
                    actual.sumarGastos(alquilerDoble);

                    transporteCercano.getDuenho().sumarFortuna(alquilerDoble);

                    Juego.getConsola().imprimir("Pagas " + alquilerDoble
                            + "€ de alquiler (doble) a "
                            + transporteCercano.getDuenho().getNombre());
                    return true;

                } else {
                    Juego.getConsola().imprimir("No puedes pagar el alquiler doble de "
                            + alquilerDoble + "€. Debes hipotecar propiedades.");
                    return false;
                }
            }
        }

        return true;
    }
}