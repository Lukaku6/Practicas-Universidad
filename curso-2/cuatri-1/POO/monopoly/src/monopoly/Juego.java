package monopoly;

import java.io.File;
import java.util.ArrayList;
import java.util.Locale;
import java.util.Scanner;
import java.util.HashMap;
import java.util.Map;
import partida.*;

import monopoly.exceptions.*;

//Menú principal:
//Interpreta y ejecuta los comandos del usuario.

public class Juego implements Comando {//clase principal del juego que implementa la interfaz Comando
    //implementa todos los comandos que el usuario puede introducir

    private static ConsolaNormal consola = new ConsolaNormal();
    //consola para entrada/salida de datos

    private ArrayList<Jugador> jugadores;
    private ArrayList<Avatar> avatares;
    private int indiceTurno = 0;
    private int lanzamientosConsecutivos;
    private Tablero tablero;
    private Dado dado1;
    private Dado dado2;
    private Jugador banca;
    private boolean tirado;
    private boolean solvente;

    // Mapa de propuestas (id -> Trato)
    private Map<String, Trato> propuestas = new HashMap<>();
    private int siguienteIdPropuesta = 1;

    private static final int PRECIO_SALIR_CARCEL = 500000;
    private static final int MAX_DOBLES = 3;

    public Juego() {
        this.jugadores = new ArrayList<>();
        this.avatares = new ArrayList<>();
        this.banca = new Jugador();
        this.tablero = new Tablero(banca);
        this.dado1 = new Dado();
        this.dado2 = new Dado();
        this.tirado = false;
        this.solvente = true;
        this.lanzamientosConsecutivos = 0;

        consola.imprimir("MONOPOLY ETSE - Introduce comandos. (Escribe 'comandos' para ejecutar desde fichero)");
        iniciarPartida();
    }

    // Método estático para obtener la consola
    public static ConsolaNormal getConsola() {
        return consola;
    }

    private void iniciarPartida() {
        while (true) {//bucle principal del juego
            String comando = consola.leer("$> ");//lee el comando introducido por el usuario
            if (comando.equalsIgnoreCase("salir")) break;//si el comando es "salir", sale del bucle y termina el juego
            if (comando.isEmpty()) continue;//si el comando esta vacio, vuelve al inicio del bucle

            try {//analiza y ejecuta el comando introducido por el usuario

                analizarComando(comando);
            } catch (JugadorExistenteException e) {
                consola.imprimir("ERROR (Jugador existente): " + e.getMessage());
            } catch (CasillaNoEncontradaException e) {
                consola.imprimir("ERROR (Casilla): " + e.getMessage());
            } catch (NoEstaEnCasillaException e) {
                consola.imprimir("ERROR (Posición): " + e.getMessage());
            } catch (NoEsDuenhoException e) {
                consola.imprimir("ERROR (Propiedad): " + e.getMessage());
            } catch (HipotecaException e) {
                consola.imprimir("ERROR (Hipoteca): " + e.getMessage());
            } catch (FondosInsuficientesException e) {
                consola.imprimir("ERROR (Fondos): " + e.getMessage());
            } catch (UsuarioException e) {
                consola.imprimir("ERROR (Acción no permitida): " + e.getMessage());
            } catch (JuegoException e) {
                consola.imprimir("ERROR (Juego): " + e.getMessage());
            } catch (Exception e) {
                consola.imprimir("ERROR inesperado: " + e.getMessage());
            }
        }
        consola.cerrar();
    }

    private void analizarComando(String comando) throws JuegoException {//analiza y ejecuta el comando introducido por el usuario
        //throws JuegoException para manejar EXCEPCIONES específicos del juego
        //cada comando se analiza y ejecuta en bloques if separados
        //convierte el comando a minusculas para facilitar la comparacion
        String cmd = comando.toLowerCase(Locale.ROOT);

        //comprobamos que se escriben los comandos correctamente
        if (cmd.equals("comandos")) {
            ejecutarDesdeFichero();
            return;
        }

        if (cmd.startsWith("crear jugador")) {
            String[] p = comando.split("\\s+");
            if (p.length < 4) {
                consola.imprimir("Error: formato 'crear jugador <nombre> <tipo>'");
                return;
            }
            comandoCrearJugador(p[2], p[3]);
            return;
        }

        if (cmd.equals("jugador")) {
            comandoJugador();
            return;
        }

        if (cmd.equals("listar jugadores")) {
            comandoListar("jugadores");
            return;
        }

        if (cmd.equals("listar avatares")) {
            comandoListar("avatares");
            return;
        }

        if (cmd.startsWith("lanzar dados")) {
            if (cmd.matches("^lanzar dados \\d\\+\\d$")) {
                String[] parts = comando.split("\\s+");
                String[] nums = parts[2].split("\\+");
                int a = Integer.parseInt(nums[0]);
                int b = Integer. parseInt(nums[1]);
                comandoLanzarDadosForzados(a, b);
            } else {
                comandoLanzar();
            }
            return;
        }

        if (cmd.startsWith("comprar ")) {
            String nombre = comando.substring("comprar ".length()).trim();
            comandoComprar(nombre);
            return;
        }

        if (cmd.equals("salir carcel") || cmd.equals("salir cárcel")) {
            comandoSalirCarcel();
            return;
        }

        if (cmd.equals("acabar turno")) {
            comandoAcabar();
            return;
        }

        if (cmd. startsWith("describir jugador ")) {
            String[] partes = comando.split("\\s+");
            if (partes.length >= 3) {
                comandoDescribirJugador(partes[2]);
            }
            return;
        }

        if (cmd.startsWith("describir avatar ")) {
            String id = comando.substring("describir avatar ".length()).trim();
            comandoDescribirAvatar(id);
            return;
        }

        if (cmd.startsWith("describir ")) {
            String nombre = comando.substring("describir ". length()).trim();
            comandoDescribirCasilla(nombre);
            return;
        }

        if (cmd.equals("ver tablero")) {
            comandoVerTablero();
            return;
        }

        if (cmd.equals("listar enventa")) {
            comandoListar("enventa");
            return;
        }

        if (cmd. startsWith("edificar ")) {
            String[] partes = comando.trim().split("\\s+");
            if (partes.length < 2) {
                consola.imprimir("Uso: edificar <tipo> [cantidad]");
                return;
            }
            Jugador jugador = jugadores.get(indiceTurno);
            if (jugador. getAvatar() == null || jugador.getAvatar().getLugar() == null) {
                consola.imprimir("Avatar o casilla no inicializada.");
                return;
            }

            String casilla = jugador.getAvatar().getLugar().getNombre();
            String tipoEdificio = partes[1];

            if (tipoEdificio.equalsIgnoreCase("casa")) {
                int cantidad = 1;
                if (partes.length >= 3) {
                    try {
                        cantidad = Integer.parseInt(partes[2]);
                    } catch (NumberFormatException e) {
                        consola.imprimir("La cantidad debe ser un número entre 1 y 4.");
                        return;
                    }
                }

                if (cantidad < 1 || cantidad > 4) {
                    consola.imprimir("Debes indicar una cantidad entre 1 y 4.");
                    return;
                }

                comandoEdificarConCantidad(casilla, "casa", cantidad);
                return;
            }

            comandoEdificar(tipoEdificio);
            return;
        }

        if (cmd.startsWith("listar edificios")) {
            String resto = comando.substring("listar edificios". length()).trim();
            if (resto.isEmpty()) {
                comandoListarEdificios();
            } else {
                comandoListarEdificiosGrupo(resto);
            }
            return;
        }

        if (cmd.startsWith("hipotecar ")) {
            String nombre = comando.substring("hipotecar ".length()).trim();
            comandoHipotecar(nombre);
            return;
        }

        if (cmd. startsWith("deshipotecar ")) {
            String nombre = comando.substring("deshipotecar ". length()).trim();
            comandoDeshipotecar(nombre);
            return;
        }

        if (cmd.startsWith("vender ")) {
            String[] partes = comando.trim().split("\\s+");
            if (partes.length < 3) {
                consola.imprimir("Uso: vender <tipo> <casilla> [cantidad]");
                return;
            }
            String tipoEdificio = partes[1];
            String casilla = partes[2];
            int cantidad = 1;
            if (partes.length >= 4) {
                try {
                    cantidad = Integer.parseInt(partes[3]);
                } catch (NumberFormatException e) {
                    consola.imprimir("La cantidad debe ser un número entre 1 y 4.");
                    return;
                }
            }
            if (cantidad < 1 || cantidad > 4) {
                consola.imprimir("Debes indicar una cantidad entre 1 y 4.");
                return;
            }
            comandoVenderConCantidad(casilla, tipoEdificio, cantidad);
            return;
        }

        if (cmd.startsWith("estadisticas")) {
            String resto = comando.substring("estadisticas".length()).trim();
            if (resto.isEmpty()) {
                comandoEstadisticas();
            } else {
                comandoEstadisticasJugador(resto);
            }
            return;
        }

        if (cmd.startsWith("salir")) {
            consola.imprimir("Saliendo del juego...");
            System.exit(0);
        }

        // COMANDOS DE TRATOS
        if (cmd.startsWith("trato ")) {
            comandoProponerTrato(comando);
            return;
        }


        if (cmd.startsWith("aceptar trato")) {
            String id = comando.substring("aceptar ". length()).trim();
            comandoAceptarTrato(id);
            return;
        }

        if (cmd.equals("listar tratos")) {
            comandoListarTratos();
            return;
        }

        if (cmd.startsWith("eliminar trato")) {
            String id = comando.substring("eliminar ".length()).trim();
            comandoEliminarTrato(id);
            return;
        }

        consola.imprimir("Comando no reconocido: " + comando);
    }
    //consola. es para acceder a los metodos de la clase ConsolaNormal

    private void ejecutarDesdeFichero() {
        try {//como antes pero con consola
            consola.imprimir(System.getProperty("user.dir"));
            Scanner archivo = new Scanner(new File("comandos.txt"));
            int count = 0;
            while (archivo.hasNextLine()) {
                String linea = archivo.nextLine().trim();
                if (!linea.isEmpty()) {
                    consola.imprimir(linea);
                    try {
                        analizarComando(linea);
                    } catch (JuegoException je) {
                        consola.imprimir("Error en comando del fichero: " + je.getMessage());
                    }
                    count++;
                }
            }
            archivo.close();
            consola.imprimir("ok" + count + " comandos ejecutados desde archivo");
        } catch (Exception e) {
            consola.imprimir("Error: No se pudo leer el archivo 'comandos.txt'");
        }
    }

    private void descJugador(String[] partes) {
        if (partes.length < 3) {
            consola.imprimir("Uso: describir jugador <nombre>");
            return;
        }

        String nombre = partes[2];
        for (Jugador j : jugadores) {
            if (j.getNombre().equalsIgnoreCase(nombre)) {
                consola.imprimir("{");
                consola.imprimir("nombre: " + j.getNombre() + ",");
                consola.imprimir("avatar: " + j.getAvatar().getId() + ",");
                consola.imprimir("fortuna: " + (int) j.getFortuna() + ",");
                consola.imprimir("vueltas: " + (int) j.getVueltas() + ",");

                consola.imprimir("propiedades: ");
                if (j.getPropiedades().isEmpty()) {
                    consola.imprimir("-");
                } else {
                    StringBuilder sb = new StringBuilder("[");
                    for (int i = 0; i < j.getPropiedades().size(); i++) {
                        Casilla c = j.getPropiedades().get(i);
                        sb.append(c.getNombre());
                        if (i < j.getPropiedades().size() - 1) sb.append(", ");
                    }
                    sb.append("]");
                    consola.imprimir(sb.toString());
                }

                consola.imprimir("hipotecas: ");
                boolean tieneHipotecas = false;
                StringBuilder hipos = new StringBuilder("[");
                for (Casilla c : j.getPropiedades()) {
                    if (c.isHipotecada()) {
                        if (tieneHipotecas) hipos.append(", ");
                        hipos.append(c.getNombre());
                        tieneHipotecas = true;
                    }
                }
                if (tieneHipotecas) {
                    hipos.append("]");
                    consola.imprimir(hipos.toString());
                } else {
                    consola.imprimir("-");
                }

                consola.imprimir("edificios: ");
                boolean tieneEdificios = false;
                StringBuilder edif = new StringBuilder("[");
                for (Casilla c : j.getPropiedades()) {
                    if (c.getEdificios() != null && !c.getEdificios().isEmpty()) {
                        if (tieneEdificios) edif.append(", ");
                        edif.append(c.getNombre()).append(": ");
                        int casas = c.contarEdificiosTipo("casa");
                        int hoteles = c.contarEdificiosTipo("hotel");
                        int piscinas = c.contarEdificiosTipo("piscina");
                        int pistas = c.contarEdificiosTipo("pista_deporte");

                        ArrayList<String> tipos = new ArrayList<>();
                        if (casas > 0) tipos.add("casa-" + casas);
                        if (hoteles > 0) tipos.add("hotel-" + hoteles);
                        if (piscinas > 0) tipos.add("piscina-" + piscinas);
                        if (pistas > 0) tipos.add("pista-" + pistas);

                        edif.append(String.join(", ", tipos));
                        tieneEdificios = true;
                    }
                }
                if (tieneEdificios) {
                    edif.append("]");
                    consola.imprimir(edif.toString());
                } else {
                    consola.imprimir("-");
                }

                consola.imprimir("}");
                return;
            }
        }
        consola.imprimir("Jugador no encontrado: " + nombre);
    }

    private void descAvatar(String ID) {
        for (Avatar a : avatares) {
            if (a.getId().equals(ID)) {
                consola.imprimir("{");
                consola.imprimir("id: " + a.getId() + ",");
                consola.imprimir("tipo: " + a.getTipo() + ",");
                consola.imprimir("jugador: " + a.getJugador().getNombre() + ",");
                consola.imprimir("casilla: " + (a.getLugar() != null ? a.getLugar().getNombre() : "null"));
                consola.imprimir("}");
                return;
            }
        }
        consola.imprimir("Avatar no encontrado: " + ID);
    }

    private void descCasilla(String nombre) {
        Casilla c = tablero.encontrar_casilla(nombre);
        if (c == null) {
            consola.imprimir("Casilla no encontrada: " + nombre);
            return;
        }
        if ("Suerte".equalsIgnoreCase(c.getTipo()) || "Comunidad".equalsIgnoreCase(c.getTipo()) ||
                ("Especial".equalsIgnoreCase(c.getTipo()) && "IrCarcel".equalsIgnoreCase(c.getNombre()))) {
            consola.imprimir("No tiene sentido describir esta casilla.");
            return;
        }
        consola.imprimir(c.infoCasilla());

        if ("Especial".equalsIgnoreCase(c.getTipo()) && "Carcel".equalsIgnoreCase(c.getNombre())) {
            StringBuilder sb = new StringBuilder();
            for (Jugador j : jugadores) {
                if (j.isEnCarcel()) {
                    sb.append("[").append(j.getNombre()).append(",").append(j.getTiradasCarcel()).append("] ");
                }
            }
            if (sb.length() > 0) {
                consola.imprimir("{");
                consola.imprimir("jugadores: " + sb.toString().trim());
                consola.imprimir("}");
            }
        }
    }

    private void lanzarDados() {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores");
            return;
        }
        Jugador j = jugadores.get(indiceTurno);
        int[] tirada = {dado1.hacerTirada(), dado2.hacerTirada()};
        procesarTirada(j, tirada[0], tirada[1]);
    }

    private void lanzarDadosForzados(int a, int b) {
        if (a < 0) a = 0;
        if (a > 6) a = 6;
        if (b < 0) b = 0;
        if (b > 6) b = 6;
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores");
            return;
        }
        Jugador j = jugadores.get(indiceTurno);
        procesarTirada(j, a, b);
    }

    private void procesarTirada(Jugador j, int d1, int d2) {
        int total = d1 + d2;
        boolean dobles = (d1 == d2);
        consola.imprimir(d1 + " + " + d2 + " = " + total + (dobles ? " (dobles)" : ""));

        if (j.isEnCarcel()) {
            if (dobles) {
                j.setEnCarcel(false);
                j.setTiradasCarcel(0);
                consola.imprimir(j.getNombre() + " saca dobles y sale de la cárcel. Avanza " + total + " casillas.");
                moverYEvaluar(j, total, false);
            } else {
                j.setTiradasCarcel(j.getTiradasCarcel() + 1);
                if (j.getTiradasCarcel() >= 3) {
                    if (j.getFortuna() >= PRECIO_SALIR_CARCEL) {
                        j.sumarFortuna(-PRECIO_SALIR_CARCEL);
                        j.sumarGastos(PRECIO_SALIR_CARCEL);
                        j.setEnCarcel(false);
                        j.setTiradasCarcel(0);
                        consola.imprimir(j.getNombre() + " paga " + PRECIO_SALIR_CARCEL + "€ y sale de la cárcel. Avanza " + total + " casillas.");
                        moverYEvaluar(j, total, false);
                    } else {
                        consola.imprimir(j.getNombre() + " no puede pagar para salir de la cárcel. Bancarrota.");
                    }
                } else {
                    consola.imprimir(j.getNombre() + " no saca dobles y permanece en la cárcel (intentos: " + j.getTiradasCarcel() + ").");
                }
            }
            consola.imprimir(tablero.toString());
            return;
        }

        String desde = j.getAvatar().getLugar().getNombre();
        moverYEvaluar(j, total, true);
        String hasta = j.getAvatar().getLugar().getNombre();
        consola.imprimir("El avatar " + j.getAvatar().getId() + " avanza " + total + " posiciones, desde " + desde + " hasta " + hasta + ".");
        consola.imprimir(tablero.toString());

        if (dobles) {
            lanzamientosConsecutivos++;
            if (lanzamientosConsecutivos >= MAX_DOBLES) {
                enviarACarcelDirecto(j);
                consola.imprimir(tablero.toString());
                lanzamientosConsecutivos = 0;
                return;
            } else {
                return;
            }
        } else {
            lanzamientosConsecutivos = 0;
        }
    }

    private void moverYEvaluar(Jugador j, int pasos, boolean pagaSalida) {
        Avatar a = j.getAvatar();
        a.moverAvatar(tablero.getPosiciones(), pasos);
        Casilla c = a.getLugar();
        boolean ok = c.evaluarCasilla(j, banca, pasos, jugadores);
        if (!ok) {
            consola.imprimir("El jugador " + j.getNombre() + " debe hipotecar o declararse en bancarrota.");
        }
    }

    private void enviarACarcelDirecto(Jugador j) {
        Casilla carcel = tablero.encontrar_casilla("Carcel");
        j.getAvatar().getLugar().eliminarAvatar(j.getAvatar());
        j.getAvatar().setLugar(carcel);
        carcel.anhadirAvatar(j.getAvatar());
        j.setEnCarcel(true);
        j.incrementarVecesCarcel();
        j.setTiradasCarcel(0);
        consola.imprimir("Tercer doble consecutivo. " + j.getNombre() + " va directamente a la Cárcel.");
    }

    private void comprar(String nombre) throws JuegoException {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores");
            return;
        }
        Casilla c = tablero.encontrar_casilla(nombre);
        if (c == null) {
            throw new CasillaNoEncontradaException(nombre);
            //si la casilla no existe, lanza una excepcion
            //throw new: crea una nueva excepcion y la lanza
        }

        Jugador jActual = jugadores.get(indiceTurno);
        Casilla casillaAvatar = jActual.getAvatar().getLugar();
        if (!casillaAvatar.getNombre().equalsIgnoreCase(nombre)) {
            throw new NoEstaEnCasillaException("comprar", nombre);
        }
        c.comprarCasilla(jActual, banca);
    }

    private void salirCarcel() {
        if (jugadores.isEmpty()) return;
        Jugador j = jugadores.get(indiceTurno);
        if (!j.isEnCarcel()) {
            consola.imprimir(j.getNombre() + " no está en la cárcel.");
            return;
        }
        if (j.getFortuna() >= PRECIO_SALIR_CARCEL) {
            j.sumarFortuna(-PRECIO_SALIR_CARCEL);
            j.sumarGastos(PRECIO_SALIR_CARCEL);
            j.setEnCarcel(false);
            j.setTiradasCarcel(0);
            consola.imprimir(j.getNombre() + " paga " + PRECIO_SALIR_CARCEL + "€ y sale de la cárcel. Puede lanzar los dados.");
        } else {
            consola.imprimir(j.getNombre() + " no puede pagar para salir de la cárcel.");
        }
    }

    private void listarVenta() {
        int count = 0;
        for (ArrayList<Casilla> lado : tablero.getPosiciones()) {
            for (Casilla c : lado) {
                String out = c.casEnVenta();
                if (!out.isEmpty()) {
                    consola.imprimir(c.getNombre() + " " + out + ",");
                    count++;
                }
            }
        }
        if (count == 0) consola.imprimir("(No hay propiedades en venta)");
    }

    private void listarJugadores() {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores");
            return;
        }

        for (int idx = 0; idx < jugadores.size(); idx++) {
            Jugador j = jugadores.get(idx);
            consola.imprimir("{");
            consola.imprimir("nombre: " + j.getNombre() + ",");
            consola.imprimir("avatar: " + j.getAvatar().getId() + ",");
            consola.imprimir("fortuna: " + (int) j.getFortuna() + ",");

            // Propiedades
            consola.imprimir("propiedades: ");
            if (j.getPropiedades().isEmpty()) {
                consola.imprimir("-");
            } else {
                StringBuilder sb = new StringBuilder("[");
                for (int i = 0; i < j.getPropiedades().size(); i++) {
                    Casilla c = j.getPropiedades().get(i);
                    sb.append(c.getNombre());
                    if (i < j.getPropiedades().size() - 1) sb.append(", ");
                }
                sb.append("]");
                consola.imprimir(sb.toString());
            }

            // Hipotecas
            consola.imprimir("hipotecas: ");
            boolean tieneHipotecas = false;
            StringBuilder hipos = new StringBuilder("[");
            for (Casilla c : j.getPropiedades()) {
                if (c.isHipotecada()) {
                    if (tieneHipotecas) hipos.append(", ");
                    hipos.append(c.getNombre());
                    tieneHipotecas = true;
                }
            }
            if (tieneHipotecas) {
                hipos.append("]");
                consola.imprimir(hipos.toString());
            } else {
                consola.imprimir("-");
            }

            // Edificios: mostrar por casilla (nombre de la casilla, cantidades y costes)
            consola.imprimir("edificios: ");
            boolean tieneEdificios = false;
            for (Casilla c : j.getPropiedades()) {
                int casas = c.contarEdificiosTipo("casa");
                int hoteles = c.contarEdificiosTipo("hotel");
                int piscinas = c.contarEdificiosTipo("piscina");
                int pistas = c.contarEdificiosTipo("pista_deporte");

                int totalEnCasilla = casas + hoteles + piscinas + pistas;
                if (totalEnCasilla > 0) {
                    tieneEdificios = true;
                    StringBuilder linea = new StringBuilder();
                    linea.append("  - ").append(c.getNombre()).append(": ");

                    ArrayList<String> partes = new ArrayList<>();
                    if (casas > 0) partes.add(casas + " casa(s)");
                    if (hoteles > 0) partes.add(hoteles + " hotel(es)");
                    if (piscinas > 0) partes.add(piscinas + " piscina(s)");
                    if (pistas > 0) partes.add(pistas + " pista(s)");

                    linea.append(String.join(", ", partes));
                    linea.append(" (");

                    ArrayList<String> costes = new ArrayList<>();
                    if (casas > 0) costes.add((int) c.getPrecioCasa() + "€/casa");
                    if (hoteles > 0) costes.add((int) c.getPrecioHotel() + "€/hotel");
                    if (piscinas > 0) costes.add((int) c.getPrecioPiscina() + "€/piscina");
                    if (pistas > 0) costes.add((int) c.getPrecioPista() + "€/pista");

                    linea.append(String.join(", ", costes));
                    linea.append(")");

                    consola.imprimir(linea.toString());
                }
            }
            if (!tieneEdificios) {
                consola.imprimir("No tienes edificios construidos.");
            }

            consola.imprimir("}" + (idx < jugadores.size() - 1 ? "," : ""));
        }
    }

    private void listarAvatares() {
        if (avatares.isEmpty()) {
            consola.imprimir("No hay avatares");
            return;
        }
        for (Avatar a : avatares) {
            consola.imprimir("{");
            consola.imprimir("id: " + a.getId() + ",");
            consola.imprimir("tipo: " + a.getTipo() + ",");
            consola.imprimir("jugador: " + a.getJugador().getNombre() + ",");
            consola.imprimir("casilla: " + (a.getLugar() != null ? a.getLugar().getNombre() : "null"));
            consola.imprimir("}");
        }
    }

    private void acabarTurno() {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores");
            return;
        }
        indiceTurno = (indiceTurno + 1) % jugadores.size();
        lanzamientosConsecutivos = 0;
        Jugador j = jugadores.get(indiceTurno);
        consola.imprimir("El jugador actual es " + j.getNombre() + ".");
        mostrarPropuestasParaJugador(j);
    }

    private void construirEdificio(String nombreCasilla, String tipoEdificio) throws JuegoException {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores.");
            return;
        }

        Jugador jugador = jugadores.get(indiceTurno);
        Casilla c = tablero.encontrar_casilla(nombreCasilla);

        if (c == null) {
            throw new CasillaNoEncontradaException(nombreCasilla);
        }

        if (!"Solar".equalsIgnoreCase(c.getTipo())) {
            throw new UsuarioException("Solo se pueden construir edificios en solares.");
        }

        if (c.getDuenho() == null || !c.getDuenho().equals(jugador)) {
            throw new NoEsDuenhoException(jugador.getNombre(), c.getNombre());
        }

        Casilla casillaAvatar = jugador.getAvatar().getLugar();
        if (! casillaAvatar.equals(c)) {
            throw new NoEstaEnCasillaException("construir", nombreCasilla);
        }

        if (c.isHipotecada()) {
            throw new HipotecaException("No puedes construir en una propiedad hipotecada.");
        }

        if (! c.perteneceGrupoCompleto(jugador)) {
            throw new UsuarioException("No posees todas las casillas del grupo.");
        }

        // Contar edificios actuales
        int casasActuales = c.contarEdificiosTipo("casa");
        int hotelesActuales = c. contarEdificiosTipo("hotel");
        int piscinasActuales = c. contarEdificiosTipo("piscina");
        int pistasActuales = c.contarEdificiosTipo("pista_deporte");

        // SWITCH para determinar qué tipo de edificio construir
        switch (tipoEdificio.toLowerCase()) {
            case "casa":
                construirCasa(c, jugador, casasActuales, hotelesActuales);
                break;

            case "hotel":
                construirHotel(c, jugador, casasActuales, hotelesActuales);
                break;

            case "piscina":
                construirPiscina(c, jugador, hotelesActuales, piscinasActuales);
                break;

            case "pista":
            case "pista_deporte":
            case "pistadeporte":
                construirPista(c, jugador, hotelesActuales, piscinasActuales, pistasActuales);
                break;

            default:
                throw new UsuarioException("Tipo de edificio no válido:  " + tipoEdificio + ". Usa:  casa, hotel, piscina o pista_deporte");
        }
    }


    private void construirCasa(Casilla c, Jugador jugador, int casasActuales, int hotelesActuales) throws JuegoException {
        if (hotelesActuales > 0) {
            throw new UsuarioException("No puedes construir casas porque ya hay un hotel en " + c.getNombre() + ".");
        }

        if (casasActuales >= 4) {
            throw new UsuarioException("Ya hay 4 casas en " + c.getNombre() + ". Debes construir un hotel.");
        }

        float precioCasa = c.getPrecioCasa();

        if (jugador.getFortuna() < precioCasa) {
            throw new FondosInsuficientesException("Necesitas " + (int) precioCasa + "€ para construir una casa.");
        }

        // Construir la casa
        jugador.sumarFortuna(-precioCasa);
        jugador.sumarGastos(precioCasa);
        jugador.sumarDineroInvertido(precioCasa);

        c.agregarEdificio(new Casa(precioCasa, c. getAlquilerCasa()));

        consola.imprimir("Construida 1 casa en " + c.getNombre() + " por " + (int) precioCasa + "€.  " +
                "Total de casas: " + (casasActuales + 1) + ".");
    }


    private void construirHotel(Casilla c, Jugador jugador, int casasActuales, int hotelesActuales) throws JuegoException {
        if (hotelesActuales > 0) {
            throw new UsuarioException("Ya hay un hotel en " + c. getNombre() + ".");
        }

        if (casasActuales != 4) {
            throw new UsuarioException("Necesitas exactamente 4 casas para construir un hotel.  Actualmente hay " +
                    casasActuales + " casa(s).");
        }

        float precioHotel = c.getPrecioHotel();

        if (jugador.getFortuna() < precioHotel) {
            throw new FondosInsuficientesException("Necesitas " + (int) precioHotel + "€ para construir un hotel.");
        }

        // Eliminar las 4 casas automáticamente
        ArrayList<Edificio> edificios = c.getEdificios();
        int eliminadas = 0;
        for (int i = edificios.size() - 1; i >= 0 && eliminadas < 4; i--) {
            if (edificios.get(i).getTipo().equalsIgnoreCase("casa")) {
                edificios.remove(i);
                eliminadas++;
            }
        }

        // Construir el hotel
        jugador.sumarFortuna(-precioHotel);
        jugador.sumarGastos(precioHotel);
        jugador.sumarDineroInvertido(precioHotel);

        c.agregarEdificio(new Hotel(precioHotel, c. getAlquilerHotel()));

        consola.imprimir("Construido 1 hotel en " + c.getNombre() + " por " + (int) precioHotel +
                "€. Se han eliminado automáticamente las 4 casas.");
    }


    private void construirPiscina(Casilla c, Jugador jugador, int hotelesActuales, int piscinasActuales) throws JuegoException {
        if (piscinasActuales > 0) {
            throw new UsuarioException("Ya hay una piscina en " + c. getNombre() + ".");
        }

        if (hotelesActuales == 0) {
            throw new UsuarioException("Necesitas al menos un hotel para construir una piscina en " + c.getNombre() + ".");
        }

        float precioPiscina = c.getPrecioPiscina();

        if (jugador.getFortuna() < precioPiscina) {
            throw new FondosInsuficientesException("Necesitas " + (int) precioPiscina + "€ para construir una piscina.");
        }

        // Construir la piscina
        jugador.sumarFortuna(-precioPiscina);
        jugador.sumarGastos(precioPiscina);
        jugador.sumarDineroInvertido(precioPiscina);

        c.agregarEdificio(new Piscina(precioPiscina, c.getAlquilerPiscina()));

        consola.imprimir("Construida 1 piscina en " + c.getNombre() + " por " + (int) precioPiscina + "€.");
    }


    private void construirPista(Casilla c, Jugador jugador, int hotelesActuales, int piscinasActuales, int pistasActuales) throws JuegoException {
        if (pistasActuales > 0) {
            throw new UsuarioException("Ya hay una pista de deporte en " + c.getNombre() + ".");
        }

        if (hotelesActuales == 0) {
            throw new UsuarioException("Necesitas al menos un hotel para construir una pista de deporte en " + c.getNombre() + ".");
        }

        if (piscinasActuales == 0) {
            throw new UsuarioException("Necesitas una piscina para construir una pista de deporte en " + c.getNombre() + ".");
        }

        float precioPista = c.getPrecioPista();

        if (jugador.getFortuna() < precioPista) {
            throw new FondosInsuficientesException("Necesitas " + (int) precioPista + "€ para construir una pista de deporte.");
        }

        // Construir la pista
        jugador.sumarFortuna(-precioPista);
        jugador.sumarGastos(precioPista);
        jugador.sumarDineroInvertido(precioPista);

        c.agregarEdificio(new PistaDeporte(precioPista, c.getAlquilerPista()));

        consola.imprimir("Construida 1 pista de deporte en " + c.getNombre() + " por " + (int) precioPista + "€.");
    }

    private void construirEdificio(String nombreCasilla, String tipoEdificio, int cantidad) throws JuegoException {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores.");
            return;
        }

        if (!"casa".equalsIgnoreCase(tipoEdificio) && cantidad != 1) {
            consola.imprimir("Esta función solo permite construir casas con cantidad >1.");
            return;
        }

        if (cantidad < 1 || cantidad > 4) {
            consola.imprimir("Debes construir entre 1 y 4 casas.");
            return;
        }

        Jugador jugador = jugadores.get(indiceTurno);
        Casilla c = tablero.encontrar_casilla(nombreCasilla);

        if (c == null) {
            throw new CasillaNoEncontradaException(nombreCasilla);
        }

        if (!"Solar".equalsIgnoreCase(c.getTipo())) {
            throw new UsuarioException("Solo se pueden construir casas en solares.");
        }

        if (c.getDuenho() == null || !c.getDuenho().equals(jugador)) {
            throw new NoEsDuenhoException(jugador.getNombre(), c.getNombre());
        }

        Casilla casillaAvatar = jugador.getAvatar().getLugar();
        if (!casillaAvatar.equals(c)) {
            throw new NoEstaEnCasillaException("construir", nombreCasilla);
        }

        Casilla s = (Casilla) c;

        if (s.isHipotecada()) {
            throw new HipotecaException("No puedes construir en una propiedad hipotecada.");
        }

        if (!s.perteneceGrupoCompleto(jugador)) {
            throw new UsuarioException("No posees todas las casillas del grupo.");
        }

        int casasActuales = s.contarEdificiosTipo("casa");
        if (casasActuales >= 4) {
            throw new UsuarioException("Ya hay 4 casas en " + s.getNombre() + ".");
        }

        int casasTotales = casasActuales + cantidad;
        if (casasTotales > 4) {
            throw new UsuarioException("No puedes construir más de 4 casas. Actualmente hay " + casasActuales + ".");
        }

        float precioCasa = s.getPrecioCasa();
        float costeTotal = precioCasa * cantidad;

        if (jugador.getFortuna() < costeTotal) {
            throw new FondosInsuficientesException("Necesitas " + (int) costeTotal + "€ para construir.");
        }

        jugador.sumarFortuna(-costeTotal);
        jugador.sumarGastos(costeTotal);
        jugador.sumarDineroInvertido(costeTotal);

        for (int i = 0; i < cantidad; i++) {
            s.agregarEdificio(new Casa(precioCasa, s.getAlquilerCasa()));
        }

        consola.imprimir("Construidas " + cantidad + " casa(s) en " + s.getNombre() +
                " por un total de " + (int) costeTotal + "€.");
    }

    private void listarEdificios() {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores en la partida.");
            return;
        }

        boolean tieneEdificios = false;

        for (Jugador jugador : jugadores) {
            consola.imprimir("Edificios de " + jugador.getNombre());

            for (Casilla c : jugador.getPropiedades()) {
                if (c.getEdificios() != null && !c.getEdificios().isEmpty()) {
                    tieneEdificios = true;
                    consola.imprimir("Propiedad: " + c.getNombre() + " (Grupo: " +
                            (c.getGrupo() != null ? c.getGrupo().getColorGrupo() : "N/A") + ")");
                    int casas = c.contarEdificiosTipo("casa");
                    int hoteles = c.contarEdificiosTipo("hotel");
                    int piscinas = c.contarEdificiosTipo("piscina");
                    int pistas = c.contarEdificiosTipo("pista_deporte");

                    if (casas > 0)
                        consola.imprimir("  - " + casas + " casa(s)" + " (Coste individual: " + (int) ((Casilla) c).getPrecioCasa() + "€)");
                    if (hoteles > 0)
                        consola.imprimir("  - " + hoteles + " hotel(es) (Coste individual: " + (int) ((Casilla) c).getPrecioHotel() + "€)");
                    if (piscinas > 0)
                        consola.imprimir("  - " + piscinas + " piscina(s) (Coste individual: " + (int) ((Casilla) c).getPrecioPiscina() + "€)");
                    if (pistas > 0)
                        consola.imprimir("  - " + pistas + " pista(s) (Coste individual: " + (int) ((Casilla) c).getPrecioPista() + "€)");
                }
            }

            if (!tieneEdificios) {
                consola.imprimir("No tienes edificios construidos.");
            }

            consola.imprimir("================================");
        }
    }

    private void listarEdificiosGrupo(String colorGrupo) {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores en la partida.");
            return;
        }

        Jugador jugador = jugadores.get(indiceTurno);
        boolean encontrado = false;

        consola.imprimir("=== Edificios del grupo " + colorGrupo.toLowerCase() + " ===");

        for (Casilla c : jugador.getPropiedades()) {
            if (c.getGrupo() != null && c.getGrupo().getColorGrupo().equalsIgnoreCase(colorGrupo)) {
                encontrado = true;

                consola.imprimir("{");
                consola.imprimir("propiedad: " + c.getNombre() + ",");

                int casas = c.contarEdificiosTipo("casa");
                int hoteles = c.contarEdificiosTipo("hotel");
                int piscinas = c.contarEdificiosTipo("piscina");
                int pistas = c.contarEdificiosTipo("pista_deporte");
                consola.imprimir("casas: " + (casas > 0 ? "[casa-" + casas + "]" : "-") + ",");
                consola.imprimir("hoteles: " + (hoteles > 0 ? "[hotel-" + hoteles + "]" : "-") + ",");
                consola.imprimir("piscinas: " + (piscinas > 0 ? "[piscina-" + piscinas + "]" : "-") + ",");
                consola.imprimir("pistasDeporte: " + (pistas > 0 ? "[pista-" + pistas + "]" : "-") + ",");

                int alquiler = (int) c.getImpuesto();
                alquiler += casas * c.getAlquilerCasa();
                alquiler += hoteles * c.getAlquilerHotel();
                alquiler += piscinas * c.getAlquilerPiscina();
                alquiler += pistas * c.getAlquilerPista();

                consola.imprimir("alquiler: " + alquiler);
                consola.imprimir("}");
            }
        }

        if (!encontrado) {
            consola.imprimir("No tienes propiedades del grupo " + colorGrupo + ".");
            return;
        }

        boolean puedeConstruirCasa = false;
        boolean puedeConstruirHotel = false;
        boolean puedeConstruirPiscina = false;
        boolean puedeConstruirPista = false;

        for (Casilla c : jugador.getPropiedades()) {
            if (c.getGrupo() != null && c.getGrupo().getColorGrupo().equalsIgnoreCase(colorGrupo)) {
                if (c.getDuenho() == jugador && "Solar".equalsIgnoreCase(c.getTipo())) {
                    int casas = c.contarEdificiosTipo("casa");
                    int hoteles = c.contarEdificiosTipo("hotel");
                    int piscinas = c.contarEdificiosTipo("piscina");
                    int pistas = c.contarEdificiosTipo("pista_deporte");

                    if (hoteles == 0 && casas < 4) puedeConstruirCasa = true;
                    if (casas == 4 && hoteles == 0) puedeConstruirHotel = true;
                    if (hoteles > 0 && piscinas == 0) puedeConstruirPiscina = true;
                    if (hoteles > 0 && piscinas > 0 && pistas == 0) puedeConstruirPista = true;
                }
            }
        }

        consola.imprimir("");
        if (puedeConstruirPista || puedeConstruirPiscina || puedeConstruirHotel || puedeConstruirCasa) {
            consola.imprimir("Aún se puede edificar ");
            ArrayList<String> tipos = new ArrayList<>();
            if (puedeConstruirPista) tipos.add("una pista de deporte");
            if (puedeConstruirPiscina) tipos.add("una piscina");
            if (puedeConstruirHotel) tipos.add("un hotel");
            if (puedeConstruirCasa) tipos.add("casas");

            consola.imprimir(String.join(" y ", tipos));
            consola.imprimir(".");
        } else {
            consola.imprimir("No se pueden construir más edificios en este grupo.");
        }

        consola.imprimir("================================");
    }

    private void hipotecarPropiedad(String nombreCasilla) throws JuegoException {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores en la partida.");
            return;
        }

        Jugador jugador = jugadores.get(indiceTurno);
        Casilla c = tablero.encontrar_casilla(nombreCasilla);

        if (c == null) {
            throw new CasillaNoEncontradaException(nombreCasilla);
        }

        if (!( "Solar".equalsIgnoreCase(c.getTipo())
                || "Transporte".equalsIgnoreCase(c.getTipo())
                || "Servicios".equalsIgnoreCase(c.getTipo()) )) {
            throw new UsuarioException("Solo se pueden hipotecar casillas de tipo Solar, Transporte o Servicio.");
        }

        if (c.getDuenho() == null || !c.getDuenho().equals(jugador)) {
            throw new NoEsDuenhoException(jugador.getNombre(), c.getNombre());
        }

        if (c.isHipotecada()) {
            throw new HipotecaException(jugador.getNombre() + " no puede hipotecar " + c.getNombre() + ". Ya está hipotecada.");
        }

        if (c.getEdificios() != null && !c.getEdificios().isEmpty()) {
            throw new HipotecaException("No puedes hipotecar " + c.getNombre() + " porque tiene edificios. Debes venderlos antes.");
        }

        float cantidad = c.getHipoteca();
        jugador.sumarFortuna(cantidad);
        c.setHipotecada(true);

        consola.imprimir(jugador.getNombre() + " recibe " + (float) cantidad + "€ por la hipoteca de " + c.getNombre() );
    }

    private void deshipotecarPropiedad(String nombreCasilla) throws JuegoException {
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores en la partida.");
            return;
        }

        Jugador jugador = jugadores.get(indiceTurno);
        Casilla c = tablero.encontrar_casilla(nombreCasilla);

        if (c == null) {
            throw new CasillaNoEncontradaException(nombreCasilla);
        }

        if (!( "Solar".equalsIgnoreCase(c.getTipo())
                || "Transporte".equalsIgnoreCase(c.getTipo())
                || "Servicios".equalsIgnoreCase(c.getTipo()) )) {
            throw new UsuarioException("Solo se pueden deshipotecar casillas de tipo Solar, Transporte o Servicio.");
        }

        if (c.getDuenho() == null || !c.getDuenho().equals(jugador)) {
            throw new NoEsDuenhoException(jugador.getNombre(), c.getNombre());
        }

        if (!c.isHipotecada()) {
            throw new HipotecaException(jugador.getNombre() + " no puede deshipotecar " + c.getNombre() + ". No está hipotecada.");
        }

        float cantidad = c.getHipoteca();
        if (jugador.getFortuna() < cantidad) {
            throw new FondosInsuficientesException("Deshipotecar " + c.getNombre() + " requiere " + (int) cantidad + "€.");
        }

        jugador.sumarFortuna(-cantidad);
        jugador.sumarGastos(cantidad);
        jugador.sumarDineroInvertido(cantidad);
        c.setHipotecada(false);

        consola.imprimir(jugador.getNombre() + " paga " + (float) cantidad + "€ por deshipotecar " + c.getNombre() );
    }

    private void venderEdificios(String nombreCasilla, String tipoEdificio, int cantidad) throws JuegoException {

        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores en la partida.");
            return;
        }

        Jugador jugador = jugadores.get(indiceTurno);
        Casilla c = tablero.encontrar_casilla(nombreCasilla);

        if (c == null) {
            throw new CasillaNoEncontradaException(nombreCasilla);
        }

        if (!"Solar".equalsIgnoreCase(c.getTipo())) {
            throw new UsuarioException("Solo se pueden vender edificios en solares.");
        }

        if (c.getDuenho() == null || !c.getDuenho().equals(jugador)) {
            throw new NoEsDuenhoException(jugador.getNombre(), c.getNombre());
        }

        if (c.isHipotecada()) {
            throw new HipotecaException("No puedes vender edificios en una propiedad hipotecada.");
        }

        final String tipoFinal = tipoEdificio.toLowerCase();

        int cantidadedificios = c.contarEdificiosTipo(tipoFinal);
        if (cantidadedificios == 0) {
            throw new UsuarioException("No hay edificios de tipo " + tipoFinal + " en " + c.getNombre() + ".");
        }

        float precioUnitario;
        switch (tipoFinal) {
            case "casa":
                precioUnitario = c.getPrecioCasa();
                break;
            case "hotel":
                precioUnitario = c.getPrecioHotel();
                break;
            case "piscina":
                precioUnitario = c.getPrecioPiscina();
                break;
            case "pista":
            case "pista_deporte":
                precioUnitario = c.getPrecioPista();
                tipoEdificio = "pista_deporte";
                break;
            default:
                throw new UsuarioException("Tipo de edificio no válido.");
        }

        int disponibles = c.contarEdificiosTipo(tipoFinal);
        if (disponibles == 0) {
            throw new UsuarioException("No hay edificios de tipo " + tipoFinal + " en " + c.getNombre() + ".");
        }

        if (cantidad > disponibles) {
            throw new UsuarioException("Solo hay " + disponibles + " " + tipoFinal + "(s) en " + c.getNombre() + ".");
        }
        if (tipoFinal.equals("hotel")) {
            int piscinas = c.contarEdificiosTipo("piscina");
            int pistas = c.contarEdificiosTipo("pista_deporte");
            if (piscinas > 0 || pistas > 0) {
                throw new UsuarioException("No puedes vender hoteles mientras haya piscinas o pistas de deporte en la propiedad. Vende primero esos edificios.");
            }
        }
        if (tipoFinal.equals("piscina")) {
            int pistas = c.contarEdificiosTipo("pista_deporte");
            if (pistas > 0) {
                throw new UsuarioException("No puedes vender piscinas mientras haya pistas de deporte en la propiedad. Vende primero esos edificios.");
            }
        }

        int eliminados = 0;
        for (int i = c.getEdificios().size() - 1; i >= 0 && eliminados < cantidad; i--) {
            Edificio e = c.getEdificios().get(i);
            if (e.getTipo().equalsIgnoreCase(tipoFinal)) {
                c.getEdificios().remove(i);
                eliminados++;
            }
        }

        float total = (precioUnitario) * eliminados;
        jugador.sumarFortuna(total);
        consola.imprimir(jugador.getNombre() + " ha vendido " + eliminados + " " + tipoFinal +
                (eliminados > 1 ? "s" : "") + " en " + c.getNombre() + " por " + (int) total + "€. En la propiedad queda " +
                (cantidadedificios - eliminados) + " " + tipoFinal + (cantidadedificios - eliminados != 1 ? "s." : "."));
    }

    private void estadisticasJugador(String nombre) {
        Jugador jugador = null;
        for (Jugador j : jugadores) {
            if (j.getNombre().equalsIgnoreCase(nombre)) {
                jugador = j;
                break;
            }
        }

        if (jugador == null) {
            consola.imprimir("Jugador no encontrado: " + nombre);
            return;
        }

        consola.imprimir("{");
        consola.imprimir("dineroInvertido: " + (int) jugador.getDineroInvertido() + ",");
        consola.imprimir("pagoTasasEImpuestos: " + (int) jugador.getPagoTasasEImpuestos() + ",");
        consola.imprimir("pagoDeAlquileres: " + (int) jugador.getPagoDeAlquileres() + ",");
        consola.imprimir("cobroDeAlquileres: " + (int) jugador.getCobroDeAlquileres() + ",");
        consola.imprimir("pasarPorCasillaDeSalida: " + (int) jugador.getCobroPorSalida() + ",");
        consola.imprimir("premiosInversionesOBote: " + (int) jugador.getPremiosOBote() + ",");
        consola.imprimir("vecesEnLaCarcel: " + jugador.getVecesEnCarcel());
        consola.imprimir("}");
    }

    private void estadisticasJuego() {
        Casilla casillaMasRentable = null;
        Casilla casillaMasFrecuentada = null;
        Grupo grupoMasRentable = null;
        Jugador jugadorMasVueltas = null;
        Jugador jugadorEnCabeza = null;

        float maxIngresosCasilla = 0;
        float maxIngresosGrupo = 0;
        int maxVisitas = 0;
        int maxVueltas = 0;
        float maxFortuna = 0;

        HashMap<Grupo, Float> ingresosPorGrupo = new HashMap<>();

        for (ArrayList<Casilla> lado : tablero.getPosiciones()) {
            for (Casilla c : lado) {

                if (c.getTipo().equalsIgnoreCase("Solar") ||
                        c.getTipo().equalsIgnoreCase("Servicios") ||
                        c.getTipo().equalsIgnoreCase("Transporte")) {

                    if (c.getIngresosTotales() > maxIngresosCasilla) {
                        maxIngresosCasilla = c.getIngresosTotales();
                        casillaMasRentable = c;
                    }

                    if (c.getGrupo() != null) {
                        float totalGrupo = ingresosPorGrupo.getOrDefault(c.getGrupo(), 0f) + c.getIngresosTotales();
                        ingresosPorGrupo.put(c.getGrupo(), totalGrupo);
                        if (totalGrupo > maxIngresosGrupo) {
                            maxIngresosGrupo = totalGrupo;
                            grupoMasRentable = c.getGrupo();
                        }
                    }
                }

                if (c.getVisitas() > maxVisitas) {
                    maxVisitas = c.getVisitas();
                    casillaMasFrecuentada = c;
                }
            }
        }

        for (Jugador j : jugadores) {
            if (j.getVueltas() > maxVueltas) {
                maxVueltas = j.getVueltas();
                jugadorMasVueltas = j;
            }
            if (j.getFortuna() > maxFortuna) {
                maxFortuna = j.getFortuna();
                jugadorEnCabeza = j;
            }
        }

        consola.imprimir("{");
        consola.imprimir("casillaMasRentable: " +
                (casillaMasRentable != null ? casillaMasRentable.getNombre() : "-") + ",");
        consola.imprimir("grupoMasRentable: " +
                (grupoMasRentable != null ? grupoMasRentable.getColorGrupo() : "-") + ",");
        consola.imprimir("casillaMasFrecuentada: " +
                (casillaMasFrecuentada != null ? casillaMasFrecuentada.getNombre() : "-") + ",");
        consola.imprimir("jugadorMasVueltas: " +
                (jugadorMasVueltas != null ? jugadorMasVueltas.getNombre() : "-") + ",");
        consola.imprimir("jugadorEnCabeza: " +
                (jugadorEnCabeza != null ? jugadorEnCabeza.getNombre() : "-"));
        consola.imprimir("}");
    }

    //Gestión de tratos entre jugadores

    //Proponer un trato. Formato:
     //trato Luis: cambiar (Solar14, Solar10) trato Pedro: cambiar (Solar1, 2500000)
     // trato Maria: cambiar (Solar1, Solar14 y 300000)

    private void proponerTrato(String comando) throws JuegoException {
        // Extraer el contenido después de "trato ", throws: es para indicar que puede lanzar una excepcion
        String resto = comando.substring("trato ".length()).trim();//trim(): elimina espacios en blanco al inicio y al final de la cadena
         //buscar el indice del primer ':' en la cadena resto
        //colon es dos puntos en ingles, se pone para ahorrar algo de tiempo
        int colon = resto.indexOf(':');//indexOf: devuelve el indice de la primera aparicion del caracter especificado
         //si no se encuentra el caracter, devuelve -1
         //si no se encuentra ':', lanzar una excepcion de formato invalido
        if (colon == -1) {//si no se encuentra ':', lanzar una excepcion de formato invalido
            throw new UsuarioException("Formato inválido de trato. Uso: trato <JugadorDestino>: cambiar (...).");
            //UsuarioException: es una excepcion personalizada para errores del usuario
            //throw new: crea una nueva excepcion y la lanza
        }
        String nombreDestino = resto.substring(0, colon).trim();//extraer el nombre del jugador destino antes de los dos puntos
         //extraer el contenido despues de los dos puntos
        String after = resto.substring(colon + 1).trim();//extraer el contenido despues de los dos puntos
         // Validar que la parte despues de los dos puntos comienza con "cambiar"
         //si no comienza con "cambiar", lanzar una excepcion de formato invalido
         //toLowerCase(Locale.ROOT): convierte la cadena a minusculas usando las reglas de localizacion especificadas

        if (!after.toLowerCase(Locale.ROOT).startsWith("cambiar")) {//si no comienza con "cambiar", lanzar una excepcion de formato invalido
            throw new UsuarioException("Formato inválido de trato: se esperaba 'cambiar'.");
            //throw new: crea una nueva excepcion y la lanza
        }

        int parenOpen = after.indexOf('(');//buscar el indice del primer '(' en la cadena after
         //buscar el indice del ultimo ')' en la cadena after
         //si no se encuentra '(' o ')', o si ')' esta antes de '(', lanzar una excepcion de formato invalido
        int parenClose = after.lastIndexOf(')');//buscar el indice del ultimo ')' en la cadena after
         //si no se encuentra '(' o ')', o si ')' esta antes de '(', lanzar una excepcion de formato invalido
        if (parenOpen == -1 || parenClose == -1 || parenClose < parenOpen) {//si no se encuentra '(' o ')', o si ')' esta antes de '(', lanzar una excepcion de formato invalido
            throw new UsuarioException("Formato inválido: falta '(...)' en el trato.");
            //throw new: crea una nueva excepcion y la lanza
        }

        String inside = after.substring(parenOpen + 1, parenClose).trim();//extraer el contenido dentro de los parentesis
         // Dividir el contenido dentro de los parentesis en dos partes separadas por la primera coma
         //si no hay dos partes, lanzar una excepcion de formato invalido
         //split(",", 2): divide la cadena en un array de cadenas usando la coma como separador, maximo 2 partes
         //trim(): elimina espacios en blanco al inicio y al final de la cadena
        String[] lados = inside.split(",", 2);// Dividir el contenido dentro de los parentesis en dos partes separadas por la primera coma
         //si no hay dos partes, lanzar una excepcion de formato invalido
        if (lados.length != 2) {//si no hay dos partes, lanzar una excepcion de formato invalido
            throw new UsuarioException("Formato inválido del trato: debe contener dos partes separadas por coma.");
        }

        Jugador jugadorQuePropone = jugadores.isEmpty() ? null : jugadores.get(indiceTurno);//obtener el jugador que propone el trato (jugador actual)
         //si no hay jugadores, lanzar una excepcion indicando que no hay jugador que proponga el trato
        if (jugadorQuePropone == null) throw new UsuarioException("No hay jugador que proponga el trato.");//si no hay jugadores, lanzar una excepcion indicando que no hay jugador que proponga el trato

         //buscar el jugador destino por su nombre
            //si no se encuentra el jugador destino, lanzar una excepcion indicando que el jugador no

        Jugador jugadorDestino = buscarJugadorPorNombre(nombreDestino);//buscar el jugador destino por su nombre
         //si no se encuentra el jugador destino, lanzar una excepcion indicando que el jugador no existe
        if (jugadorDestino == null) throw new UsuarioException("Jugador no encontrado: " + nombreDestino);
        // Parsear ambas mitades del trato
         //lados[0]: oferta del proponente
         //lados[1]: oferta del destinatario

        OfferSide ofertaProponente = parseOfferSide(lados[0]);
        OfferSide ofertaDestinatario = parseOfferSide(lados[1]);

        // Validaciones: propiedades indicadas deben existir y pertenecer a los jugadores correspondientes
        for (String nombreProp : ofertaProponente.propiedades) {
            Casilla c = tablero.encontrar_casilla(nombreProp);
            if (c == null) throw new CasillaNoEncontradaException(nombreProp);//si no se encuentra la casilla, lanzar una excepcion indicando que no se encontro la casilla
             //si la propiedad no pertenece al jugador que propone, lanzar una excepcion indicando que la propiedad no pertenece al jugador
             //getDuenho(): obtiene el dueño de la casilla
            if (c.getDuenho() == null || !c.getDuenho().equals(jugadorQuePropone)) {
                throw new UsuarioException("No se puede proponer el trato: " + nombreProp + " no pertenece a " + jugadorQuePropone.getNombre() + ".");
            }
        }

        for (String nombreProp : ofertaDestinatario.propiedades) {//recorrer las propiedades ofrecidas al destinatario
             //encontrar la casilla por su nombre
            Casilla c = tablero.encontrar_casilla(nombreProp);//encontrar la casilla por su nombre
             //si no se encuentra la casilla, lanzar una excepcion indicando que no se encontro la casilla
            if (c == null) throw new CasillaNoEncontradaException(nombreProp);
            if (c.getDuenho() == null || !c.getDuenho().equals(jugadorDestino)) {//si la propiedad no pertenece al jugador destino, lanzar una excepcion indicando que la propiedad no pertenece al jugador
                 //getDuenho(): obtiene el dueño de la casilla
                 //equals(): compara si dos objetos son iguales
                 //getNombre(): obtiene el nombre del jugador
                 //throw new: crea una nueva excepcion y la lanza
                 //UsuarioException: es una excepcion personalizada para errores del usuario
                 //si la propiedad no pertenece al jugador destino, lanzar una excepcion indicando que la propiedad no pertenece al jugador
                throw new UsuarioException("No se puede proponer el trato: " + nombreProp + " no pertenece a " + jugadorDestino.getNombre() + ".");
            }
        }

        // Validación dinero ofrecido por el proponente
        if (ofertaProponente.dinero > 0) {//si el dinero ofrecido por el proponente es mayor que 0
             //si el jugador que propone no tiene suficiente dinero, lanzar una excepcion indicando que no dispone del dinero suficiente
            if (jugadorQuePropone.getFortuna() < ofertaProponente.dinero) {
                throw new UsuarioException("No se puede proponer el trato: " + jugadorQuePropone.getNombre() + " no dispone de " + ofertaProponente.dinero + "€.");
            }
        }

        String id = "trato" + (siguienteIdPropuesta++);//generar un id unico para el trato
         //crear un nuevo objeto Trato con los detalles del trato
         //almacenar el trato en el mapa de propuestas
        Trato trato = new Trato(id, jugadorQuePropone, jugadorDestino,//crear un nuevo objeto Trato con los detalles del trato
                ofertaProponente.propiedades, ofertaProponente.dinero,//almacenar el trato en el mapa de propuestas
                ofertaDestinatario.propiedades, ofertaDestinatario.dinero);//almacenar el trato en el mapa de propuestas
         //almacenar el trato en el mapa de propuestas
         //textualizar las ofertas para mostrar en la pregunta al destinatario
         //imprimir la pregunta al destinatario en la consola
         //preguntaAlDestinatario(): genera el texto de la pregunta para el destinatario
        propuestas.put(id, trato);//almacenar el trato en el mapa de propuestas

        String textoOfrecido = textualizarParaPregunta(ofertaProponente.propiedades, ofertaProponente.dinero);
        //textualizar las ofertas para mostrar en la pregunta al destinatario
        String textoSolicitado = textualizarParaPregunta(ofertaDestinatario.propiedades, ofertaDestinatario.dinero);

        consola.imprimir(trato.preguntaAlDestinatario(textoOfrecido, textoSolicitado));
    }

    // Estructura interna para parsear una mitad del trato
    private static class OfferSide {//
        ArrayList<String> propiedades = new ArrayList<>();
        int dinero = 0;
    }

    // Parsear una mitad como "Solar14 y 300000" / "2500000" / "Solar1"
    private OfferSide parseOfferSide(String raw) {//parsear una mitad del trato
         //crear un nuevo objeto OfferSide para almacenar las propiedades y el dinero
         //si la cadena raw es nula, devolver el objeto vacio
         //trim(): elimina espacios en blanco al inicio y al final de la cadena
         //si la cadena es vacia, devolver el objeto vacio
         //dividir la cadena por " y " (con espacios)
         //recorrer cada parte dividida
        OfferSide salida = new OfferSide();
        if (raw == null) return salida;
        String s = raw.trim();
        if (s.isEmpty()) return salida;

        // Split por " y " (con espacios). Mantener esto porque los ejemplos usan " y ".
        String[] partes = s.split("\\s+y\\s+");
        for (String p : partes) {
            p = p.trim();
            if (p.isEmpty()) continue;//ignorar partes vacias

            // Detectar si el token representa DINERO: debe ser exclusivamente dígitos
            // opcionalmente con símbolo '€' al final o al inicio, y sin letras.
            String pNoSpaces = p.replaceAll("\\s+", "");
            // moneda con símbolo al final o inicio (300000, 300000€ o €300000)
            boolean esNumeroPuro = pNoSpaces.matches("^\\d+$") || pNoSpaces.matches("^\\d+€$") || pNoSpaces.matches("^€\\d+$");
            // si es un número puro, parsear como dinero, pNoSpaces sin espacios
             //extraer solo digitos para parsear

            if (esNumeroPuro) {
                // extraer sólo dígitos para parsear
                String digits = pNoSpaces.replaceAll("[^0-9]", "");//extraer solo digitos para parsear
                 //intentar parsear los digitos como entero
                 //si se puede parsear, sumar el dinero al objeto salida
                 //si no se puede parsear, tratarlo como propiedad
                try {
                    int dinero = Integer.parseInt(digits);
                    salida.dinero += dinero;
                    continue;
                } catch (NumberFormatException ex) {
                    // si no se puede parsear, tratarlo como propiedad (muy improbable)
                }
            }

            // En cualquier otro caso, se trata como nombre de propiedad
            salida.propiedades.add(p);
        }
        return salida;
    }

    private String textualizarParaPregunta(ArrayList<String> propiedades, int dinero) {
        ArrayList<String> partes = new ArrayList<>();//crear una lista para almacenar las partes del texto
         //si hay propiedades, recorrer cada propiedad
         //encontrar la casilla por su nombre
         //si se encuentra la casilla, obtener su tipo y nombre para formar el texto
         //si no se encuentra la casilla, usar el nombre tal cual
        if (propiedades != null) {
            for (String nombreProp : propiedades) {
                Casilla c = tablero.encontrar_casilla(nombreProp);
                if (c != null) {
                    String tipo = c.getTipo() != null ? c.getTipo().toLowerCase() : "";
                    partes.add(tipo.isEmpty() ? c.getNombre() : tipo + " " + c.getNombre());
                } else {
                    partes.add(nombreProp);
                }
            }
        }
        if (dinero > 0) partes.add(dinero + "€");
        return String.join(" y ", partes);
    }

    // Aceptar un trato. Solo el destinatario del trato y en su turno puede aceptar.
    private void aceptarTrato(String id) {
        Trato trato = propuestas.get(id);
        //si no se encuentra el trato, imprimir mensaje de error y salir
         //obtener el jugador actual (jugador en turno)
         //si el jugador actual no es el destinatario del trato, imprimir mensaje de error y salir
        if (trato == null) {
            consola.imprimir("Trato no encontrado: " + id);
            return;
        }
//obtener el jugador actual (jugador en turno)
         //si el jugador actual no es el destinatario del trato, imprimir mensaje de error y salir
        Jugador jugadorActual = jugadores.get(indiceTurno);
        if (!jugadorActual.equals(trato.getJugadorDestinatario())) {
            consola.imprimir("No puedes aceptar un trato que no está dirigido a ti.");
            return;
        }
            // Obtener referencias a los jugadores involucrados en el trato

        Jugador proponente = trato.getJugadorPropone();
        Jugador destinatario = trato.getJugadorDestinatario();

        // Re-validaciones en el momento de aceptar:
        for (String nombreProp : trato.getPropiedadesOfrecidas()) {
            Casilla c = tablero.encontrar_casilla(nombreProp);
            if (c == null || c.getDuenho() == null || !c.getDuenho().equals(proponente)) {
                consola.imprimir("El trato no puede ser aceptado: " + nombreProp + " no pertenece a " + proponente.getNombre() + ".");
                return;
            }
            // Nota: si la propiedad ha cambiado de dueño, el trato no puede ser aceptado
        }
        for (String nombreProp : trato.getPropiedadesSolicitadas()) {
            Casilla c = tablero.encontrar_casilla(nombreProp);
            if (c == null || c.getDuenho() == null || !c.getDuenho().equals(destinatario)) {
                consola.imprimir("El trato no puede ser aceptado: " + nombreProp + " no pertenece a " + destinatario.getNombre() + ".");
                return;
            }
        }
// Nota: si la propiedad ha cambiado de dueño, el trato no puede ser aceptado
        if (trato.getDineroOfrecidoPorProponente() > 0) {
            if (proponente.getFortuna() < trato.getDineroOfrecidoPorProponente()) {
                consola.imprimir("El trato no puede ser aceptado: " + proponente.getNombre() + " no dispone de " + trato.getDineroOfrecidoPorProponente() + "€.");
                return;
            }
        }
        // Validar que el destinatario tiene el dinero solicitado
        if (trato.getDineroSolicitadoAlDestinatario() > 0) {
            if (destinatario.getFortuna() < trato.getDineroSolicitadoAlDestinatario()) {
                consola.imprimir("El trato no puede ser aceptado: " + destinatario.getNombre() + " no dispone de " + trato.getDineroSolicitadoAlDestinatario() + "€.");
                return;
            }
        }

        // Ejecutar transferencia de propiedades: ofertadas por proponente -> destinatario
        for (String nombreProp : trato.getPropiedadesOfrecidas()) {
            Casilla c = tablero.encontrar_casilla(nombreProp);
            if (c != null) {
                if (c.getDuenho() != null) c.getDuenho().eliminarPropiedad(c);
                if (c instanceof Propiedad) {//si la casilla es una propiedad
                     //usar el método comprar para transferir la propiedad al destinatario
                    ((Propiedad) c).comprar(destinatario);
                } else {
                    // En principio todas son Propiedad; si no, se asigna directamente
                    c.setGrupo(null); // no cambiar grupo, pero dejamos por claridad
                    // acceso directo al dueño está permitido en el mismo paquete, sin embargo preferimos métodos
                    destinatario.anhadirPropiedad(c);
                }
            }
        }

        // Transferir propiedades solicitadas por proponente <- destinadas
        for (String nombreProp : trato.getPropiedadesSolicitadas()) {
            Casilla c = tablero.encontrar_casilla(nombreProp);
            if (c != null) {
                if (c.getDuenho() != null) c.getDuenho().eliminarPropiedad(c);
                if (c instanceof Propiedad) {
                    ((Propiedad) c).comprar(proponente);
                } else {
                    proponente.anhadirPropiedad(c);
                }
            }
        }

        // Transferir dinero
        if (trato.getDineroOfrecidoPorProponente() > 0) {
            proponente.sumarFortuna(-trato.getDineroOfrecidoPorProponente());
            proponente.sumarGastos(trato.getDineroOfrecidoPorProponente());
            destinatario.sumarFortuna(trato.getDineroOfrecidoPorProponente());
        }
        if (trato.getDineroSolicitadoAlDestinatario() > 0) {
            destinatario.sumarFortuna(-trato.getDineroSolicitadoAlDestinatario());
            destinatario.sumarGastos(trato.getDineroSolicitadoAlDestinatario());
            proponente.sumarFortuna(trato.getDineroSolicitadoAlDestinatario());
        }

        // Informar del trato aceptado
         //textualizar las ofertas para mostrar en la pregunta al destinatario
         //imprimir el resumen del trato aceptado en la consola
        String textoOfrecido = textualizarParaPregunta(new ArrayList<>(trato.getPropiedadesOfrecidas()), trato.getDineroOfrecidoPorProponente());
        String textoSolicitado = textualizarParaPregunta(new ArrayList<>(trato.getPropiedadesSolicitadas()), trato.getDineroSolicitadoAlDestinatario());

        consola.imprimir(trato.resumenAceptadoDesdeDestinatario(textoOfrecido, textoSolicitado));

        propuestas.remove(trato.getId());
    }

    private void listarTratos() {//listar los tratos dirigidos al jugador actual
         //si no hay jugadores, imprimir mensaje y salir
         //obtener el jugador actual (jugador en turno)
        if (jugadores.isEmpty()) {
            consola.imprimir("No hay jugadores");
            return;
        }
        Jugador actual = jugadores.get(indiceTurno);
//recorrer todas las propuestas
         //si el jugador destinatario de la propuesta es igual al jugador actual, imprimir los detalles del trato
        boolean any = false;
        for (Trato t : propuestas.values()) {
            if (t.getJugadorDestinatario().equals(actual)) {//si el jugador destinatario de la propuesta es igual al jugador actual, imprimir los detalles del trato
                any = true;//indicar que se ha encontrado al menos un trato
                 //imprimir los detalles del trato en la consola
                 //descripcionTrato(): obtiene una descripcion del trato
                 //getId(): obtiene el id del trato
                 //getJugadorPropone(): obtiene el jugador que propone el trato
                 //getNombre(): obtiene el nombre del jugador
                 //imprimir los detalles del trato en la consola
                consola.imprimir("{");
                consola.imprimir("id: " + t.getId());
                consola.imprimir("jugadorPropone: " + t.getJugadorPropone().getNombre() + ",");
                consola.imprimir("trato: " + t.descripcionTrato());
                consola.imprimir("},");
            }
        }
        if (!any) {
            consola.imprimir("(No hay tratos para " + actual.getNombre() + ")");
        }
    }

    private void eliminarTrato(String id) {
        Trato t = propuestas.get(id);//obtener el trato por su id
         //si no se encuentra el trato, imprimir mensaje de error y salir
         //obtener el jugador actual (jugador en turno)
         //si el jugador actual no es el proponente del trato, imprimir mensaje de error y salir
        if (t == null) {
            consola.imprimir("Trato no encontrado: " + id);
            return;
        }
        //obtener el jugador actual (jugador en turno)
         //si el jugador actual no es el proponente del trato, imprimir mensaje de error y salir
        Jugador actual = jugadores.get(indiceTurno);
        if (!actual.equals(t.getJugadorPropone())) {
            consola.imprimir("No puedes eliminar el trato " + id + ".");
            return;
        }
        propuestas.remove(id);
        consola.imprimir("Se ha eliminado el " + id + ".");
    }

    // Mostrar todas las propuestas dirigidas a un jugador específico
    private void mostrarPropuestasParaJugador(Jugador j) {
        boolean any = false;
        for (Trato t : propuestas.values()) {//recorrer todas las propuestas
            //si el jugador destinatario de la propuesta es igual al jugador j
            if (t.getJugadorDestinatario().equals(j)) {
                any = true;
                consola.imprimir("{");
                consola.imprimir("id: " + t.getId());
                consola.imprimir("jugadorPropone: " + t.getJugadorPropone().getNombre() + ",");
                consola.imprimir("trato: " + t.descripcionTrato());
                consola.imprimir("},");
            }
        }
        if (!any) {
            // no mostramos nada si no hay propuestas
        }
    }

    // Buscar un jugador por su nombre (ignora mayúsculas/minúsculas)
    private Jugador buscarJugadorPorNombre(String nombre) {
        for (Jugador j : jugadores) {
            if (j.getNombre().equalsIgnoreCase(nombre)) return j;
        }
        return null;
    }

    // IMPLEMENTACIÓN DE LA INTERFAZ COMANDO, QUE LLAMA A LOS MÉTODOS CORRESPONDIENTES
    // ENCAPSULADOS Y GESTIONA LAS EXCEPCIONES PARA IMPRIMIR MENSAJES DE ERROR
    // ============================================================================
    // IMPLEMENTACIÓN COMPLETA DE LA INTERFAZ COMANDO
    // ============================================================================

    @Override
    public void comandoCrearJugador(String nombre, String tipo) {
        try {
            for (Jugador j : jugadores) {
                if (j.getNombre().equalsIgnoreCase(nombre)) {
                    throw new JugadorExistenteException(nombre);
                }
            }
            Casilla salida = tablero. encontrar_casilla("Salida");
            Jugador nuevo = new Jugador(nombre, tipo, salida, avatares);
            jugadores.add(nuevo);
            consola.imprimir("{");
            consola. imprimir("nombre: " + nuevo.getNombre() + ",");
            consola.imprimir("avatar: " + nuevo.getAvatar().getId());
            consola.imprimir("}");
            consola.imprimir(tablero.toString());
        } catch (Exception e) {
            consola.imprimir(e.getMessage());
        }
    }

    @Override
    public void comandoJugador() {
        if (jugadores. isEmpty()) {
            consola. imprimir("No hay jugadores");
            return;
        }
        Jugador j = jugadores.get(indiceTurno);
        consola.imprimir("{");
        consola.imprimir("nombre: " + j.getNombre() + ",");
        consola.imprimir("avatar: " + j.getAvatar().getId());
        consola.imprimir("}");
    }

    @Override
    public void comandoLanzarDadosForzados(int dado1, int dado2) {
        lanzarDadosForzados(dado1, dado2);
    }

    @Override
    public void comandoSalirCarcel() {
        salirCarcel();
    }

    @Override
    public void comandoDescribirJugador(String nombre) {
        String[] partes = {"describir", "jugador", nombre};
        descJugador(partes);
    }

    @Override
    public void comandoDescribirAvatar(String id) {
        descAvatar(id);
    }

    @Override
    public void comandoDescribirCasilla(String nombre) {
        descCasilla(nombre);
    }

    @Override
    public void comandoEdificarConCantidad(String nombreCasilla, String tipoEdificio, int cantidad) {
        try {
            construirEdificio(nombreCasilla, tipoEdificio, cantidad);
        } catch (Exception e) {
            consola.imprimir(e.getMessage());
        }
    }

    @Override
    public void comandoListarEdificios() {
        listarEdificios();
    }

    @Override
    public void comandoListarEdificiosGrupo(String colorGrupo) {
        listarEdificiosGrupo(colorGrupo);
    }

    @Override
    public void comandoVenderConCantidad(String nombreCasilla, String tipoEdificio, int cantidad) {
        try {
            venderEdificios(nombreCasilla, tipoEdificio, cantidad);
        } catch (Exception e) {
            consola.imprimir(e.getMessage());
        }
    }

    @Override
    public void comandoEstadisticasJugador(String nombre) {
        estadisticasJugador(nombre);
    }

    @Override
    public void comandoProponerTrato(String comando) {
        try {
            proponerTrato(comando);
        } catch (Exception e) {
            consola.imprimir(e.getMessage());
        }
    }

    @Override
    public void comandoAceptarTrato(String id) {
        aceptarTrato(id);
    }

    @Override
    public void comandoListarTratos() {
        listarTratos();
    }

    @Override
    public void comandoEliminarTrato(String id) {
        eliminarTrato(id);
    }

    @Override
    public void comandoComprar(String nombreCasilla) {
        try { comprar(nombreCasilla); }
        catch (Exception e) { consola.imprimir(e.getMessage()); }
    }

    @Override
    public void comandoHipotecar(String nombreCasilla) {
        try { hipotecarPropiedad(nombreCasilla); }
        catch (Exception e) { consola.imprimir(e.getMessage()); }
    }

    @Override
    public void comandoDeshipotecar(String nombreCasilla) {
        try { deshipotecarPropiedad(nombreCasilla); }
        catch (Exception e) { consola.imprimir(e.getMessage()); }
    }

    @Override
    public void comandoEdificar(String tipoEdificio) {
        try {
            Jugador j = jugadores.get(indiceTurno);
            String casilla = j.getAvatar().getLugar().getNombre();
            construirEdificio(casilla, tipoEdificio);
        } catch (Exception e) { consola.imprimir(e.getMessage()); }
    }

    @Override
    public void comandoVender(String tipoEdificio) {
        try {
            Jugador j = jugadores.get(indiceTurno);
            String casilla = j.getAvatar().getLugar().getNombre();
            venderEdificios(casilla, tipoEdificio, 1);
        } catch (Exception e) { consola.imprimir(e.getMessage()); }
    }

    @Override
    public void comandoLanzar() {
        lanzarDados();
    }

    @Override
    public void comandoAcabar() {
        acabarTurno();
    }

    @Override
    public void comandoListar(String parametro) {
        switch (parametro. toLowerCase()) {
            case "jugadores": listarJugadores(); break;
            case "avatares": listarAvatares(); break;
            case "enventa": listarVenta(); break;
            default: consola.imprimir("Parámetro inválido para listar. ");
        }
    }

    @Override
    public void comandoMover(String destino) {
        consola.imprimir("Este juego no soporta mover manualmente a una casilla.");
    }

    @Override
    public void comandoEstadisticas() {
        estadisticasJuego();
    }

    @Override
    public void comandoVerTablero() {
        consola.imprimir(tablero.toString());
    }

    @Override
    public void comandoVerJugador(String nombre) {
        String[] f = {"", "", nombre};
        descJugador(f);
    }
}
