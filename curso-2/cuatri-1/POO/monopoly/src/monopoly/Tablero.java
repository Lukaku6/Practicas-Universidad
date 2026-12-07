package monopoly;

import partida.*;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.regex.Pattern;

//Clase Tablero:40 casillas estructuradas en 4 lados (sur, oeste, norte, este).
 // Disposición de impresión como la del PDF, con hueco central. Colores ANSI por tipo y por grupo de solares.

public class Tablero {
    //Atributos.
    private ArrayList<ArrayList<Casilla>> posiciones; // 0: sur (0..9), 1: oeste (10..19), 2: norte (20..29), 3: este (30..39)
    private HashMap<String, Grupo> grupos; // Grupos de solares
    private Jugador banca; // Banca

    // Utilidades para longitudes visibles (ignorando códigos ANSI)
    // Esto sirve para IGNORAR CÓDIGOS DE COLORES al contar letras
    private static final Pattern PATRON_ANSI = Pattern.compile("\\u001B\\[[;\\d]*m");
    // Crea un "BUSCADOR" que encuentra códigos como [32m (colores)
    // \\u001B = "El código secreto que inicia los colores"
    // \\[[;\\d]*m = "Busca [ luego números/puntos y coma, luego m"
    private static String quitarAnsi(String s) { return PATRON_ANSI.matcher(s).replaceAll(""); }
    // QUITA los códigos de color: "█[32mHola█[0m" → "Hola"
    private static int longitudVisible(String s) { return quitarAnsi(s).length(); }
    // Cuenta SOLO las letras: "█[32mHola█[0m" → 4 (no 13)
    // quitarAnsi() = Quita colores
    // longitudVisible() = Cuenta letras sin colores


    //Constructor: únicamente le pasamos el jugador banca (que se creará desde el menú).
    public Tablero(Jugador banca) {
        this.banca = banca;
        this.posiciones = new ArrayList<>();
        for (int i = 0; i < 4; i++) this.posiciones.add(new ArrayList<>());//this.posiciones tendrá 4 ArrayList de Casilla (1 por lado)
        this.grupos = new HashMap<>();//inicializa el mapa de grupos
        generarCasillas();//genera todas las casillas del tablero

        conectarTableroConCasillas();

        // Registrar referencias globales útiles en Casilla (Parking y Cárcel)
        Parking parking = (Parking) encontrar_casilla("Parking");
        Casilla carcel = encontrar_casilla("Carcel");
        Casilla.setParkingGlobal(parking);
        Casilla.setCarcelGlobal(carcel);
    }

    private void conectarTableroConCasillas() {
        for (ArrayList<Casilla> lado : posiciones) {
            for (Casilla c : lado) {
                c.setTablero(this);
            }
        }
    }

    //Método para crear todas las casillas del tablero. Formado a su vez por cuatro métodos (1/lado).
    private void generarCasillas() {
        this.insertarLadoSur();//inserta las casillas del lado sur (0..9)
        this.insertarLadoOeste();//inserta las casillas del lado oeste (10..19)
        this.insertarLadoNorte();//inserta las casillas del lado norte (20..29)
        this.insertarLadoEste();//inserta las casillas del lado este (30..39)
        definirGrupos();//define los grupos de solares
    }


    //   LADO NORTE (20..29)

    private void insertarLadoNorte() {
        posiciones.get(2).add(new Parking(20, banca)); // Parking

        posiciones.get(2).add(solar("Solar12", 21, banca,
                2200000, 1100000, 180000, 2200000, 10500000, 2100000, 2100000,
                1500000, 1500000, 300000, 600000));

        posiciones.get(2).add(suerte(22)); // Suerte

        posiciones.get(2).add(solar("Solar13", 23, banca,
                2200000, 1100000, 180000, 2200000, 10500000, 2100000, 2100000,
                1500000, 1500000, 300000, 600000));

        posiciones.get(2).add(solar("Solar14", 24, banca,
                2400000, 1200000, 200000, 2325000, 11000000, 2200000, 2200000,
                1500000, 1500000, 300000, 600000));

        posiciones.get(2).add(transporte("Trans3", 25)); // según el PDF

        posiciones.get(2).add(solar("Solar15", 26, banca,
                2600000, 1300000, 220000, 2450000, 11500000, 2300000, 2300000,
                1500000, 1500000, 300000, 600000));

        posiciones.get(2).add(solar("Solar16", 27, banca,
                2600000, 1300000, 220000, 2450000, 11500000, 2300000, 2300000,
                1500000, 1500000, 300000, 600000));

        posiciones.get(2).add(servicio("Serv2", 28));

        posiciones.get(2).add(solar("Solar17", 29, banca,
                2800000, 1400000, 240000, 2600000, 12000000, 2400000, 2400000,
                1500000, 1500000, 300000, 600000));
    }


    //   LADO SUR (0..9)
    private void insertarLadoSur() {
        posiciones.get(0).add(especial("Salida", 0)); // Salida

        posiciones.get(0).add(solar("Solar1", 1, banca,
                600000, 300000, 20000, 400000, 2500000, 500000, 500000,
                500000, 500000, 100000, 200000));

        posiciones.get(0).add(caja(2)); // Comunidad

        posiciones.get(0).add(solar("Solar2", 3, banca,
                600000, 300000, 40000, 800000, 4500000, 900000, 900000,
                500000, 500000, 100000, 200000));

        posiciones.get(0).add(impuesto("Imp1", 4)); // Impuesto

        posiciones.get(0).add(transporte("Trans1", 5));

        posiciones.get(0).add(solar("Solar3", 6, banca,
                1000000, 500000, 60000, 1000000, 5500000, 1100000, 1100000,
                500000, 500000, 100000, 200000));

        posiciones.get(0).add(suerte(7));

        posiciones.get(0).add(solar("Solar4", 8, banca,
                1000000, 500000, 60000, 1000000, 5500000, 1100000, 1100000,
                500000, 500000, 100000, 200000));

        posiciones.get(0).add(solar("Solar5", 9, banca,
                1200000, 600000, 80000, 1250000, 6000000, 1200000, 1200000,
                500000, 500000, 100000, 200000));
    }


    //   LADO OESTE (10..19)

    private void insertarLadoOeste() {
        posiciones.get(1).add(especial("Carcel", 10)); // Cárcel

        posiciones.get(1).add(solar("Solar6", 11, banca,
                1400000, 700000, 100000, 1500000, 7500000, 1500000, 1500000,
                1000000, 1000000, 200000, 400000));

        posiciones.get(1).add(servicio("Serv1", 12));

        posiciones.get(1).add(solar("Solar7", 13, banca,
                1400000, 700000, 100000, 1500000, 7500000, 1500000, 1500000,
                1000000, 1000000, 200000, 400000));

        posiciones.get(1).add(solar("Solar8", 14, banca,
                1600000, 800000, 120000, 1750000, 9000000, 1800000, 1800000,
                1000000, 1000000, 200000, 400000));

        posiciones.get(1).add(transporte("Trans2", 15));

        posiciones.get(1).add(solar("Solar9", 16, banca,
                1800000, 900000, 140000, 1850000, 9500000, 1900000, 1900000,
                1000000, 1000000, 200000, 400000));

        posiciones.get(1).add(caja(17));

        posiciones.get(1).add(solar("Solar10", 18, banca,
                1800000, 900000, 140000, 1850000, 9500000, 1900000, 1900000,
                1000000, 1000000, 200000, 400000));

        posiciones.get(1).add(solar("Solar11", 19, banca,
                2200000, 1000000, 160000, 2000000, 10000000, 2000000, 2000000,
                1000000, 1000000, 200000, 400000));
    }


    //   LADO ESTE (30..39)

    private void insertarLadoEste() {
        posiciones.get(3).add(especial("IrCarcel", 30));

        posiciones.get(3).add(solar("Solar18", 31, banca,
                3000000, 1500000, 260000, 2750000, 12750000, 2550000, 2550000,
                2000000, 2000000, 400000, 800000));

        posiciones.get(3).add(solar("Solar19", 32, banca,
                3000000, 1500000, 260000, 2750000, 12750000, 2550000, 2550000,
                2000000, 2000000, 400000, 800000));

        posiciones.get(3).add(caja(33));

        posiciones.get(3).add(solar("Solar20", 34, banca,
                3200000, 1600000, 280000, 3000000, 14000000, 2800000, 2800000,
                2000000, 2000000, 400000, 800000));

        posiciones.get(3).add(transporte("Trans4", 35));

        posiciones.get(3).add(suerte(36));

        posiciones.get(3).add(solar("Solar21", 37, banca,
                3500000, 1750000, 350000, 3250000, 17000000, 3400000, 3400000,
                2000000, 2000000, 400000, 800000));

        posiciones.get(3).add(impuesto("Imp2", 38));

        posiciones.get(3).add(solar("Solar22", 39, banca,
                4000000, 2000000, 500000, 4250000, 20000000, 4000000, 4000000,
                2000000, 2000000, 400000, 800000));
    }


    //   HELPERS PARA CREAR CASILLAS (en vez de Casilla.crearX)

    private Solar solar(String nombre, int posicion, Jugador banca,
                        int precioCompra, int hipoteca,
                        int alquilerBase,
                        int alquilerCasa, int alquilerHotel,
                        int alquilerPiscina, int alquilerPista,
                        int precioCasa, int precioHotel,
                        int precioPiscina, int precioPista) {

        return new Solar(nombre, posicion,
                precioCompra, hipoteca, alquilerBase,
                alquilerCasa, alquilerHotel,
                alquilerPiscina, alquilerPista,
                precioCasa, precioHotel,
                precioPiscina, precioPista,
                banca);
    }

    private Servicios servicio(String nombre, int posicion) {
        // Valores de ejemplo razonables para servicios (antes estaban en Casilla.crearServicio)
        // Si en tu Casilla antigua eran otros, puedes ajustarlos aquí.
        int precio = 1500000;
        int hipoteca = 750000;
        return new Servicios(nombre, posicion, precio, hipoteca, banca);
    }

    private Transporte transporte(String nombre, int posicion) {
        // Valores de ejemplo razonables para transportes (antes en Casilla.crearTransporte)
        int precio = 2000000;
        int hipoteca = 1000000;
        return new Transporte(nombre, posicion, precio, hipoteca, banca);
    }
// Impuestos con nombres e impuestos fijos (ajusta si quieres otros valores)
    private Impuesto impuesto(String nombre, int posicion) {
        return new Impuesto(nombre, posicion, banca);
    }
    // Suerte y Caja (Comunidad) con nombres fijos

    private AccionSuerte suerte(int posicion) {
        return new AccionSuerte(posicion, banca);
    }


    private AccionCaja caja(int posicion) {
        return new AccionCaja(posicion, banca);
    }
// Especiales con nombres fijos
    private Especial especial(String nombre, int posicion) {
        return new Especial(nombre, posicion, banca);
    }

    // Buscar una casilla por su número de posición absoluta (0-39)
    public Casilla encontrar_posicion(int posicion) {
        for (ArrayList<Casilla> lado : posiciones) {
            for (Casilla c : lado) {
                if (c.getPosicion() == posicion) {
                    return c;
                }
            }
        }
        return null;
    }


    //   DEFINICIÓN DE GRUPOS

    // Asociar grupos (nombres de color para mostrar en "describir" y colorear)
    private void definirGrupos() {
        grupos.put("Negro", new Grupo());
        grupos.get("Negro").setColorGrupo("Negro");
        grupos.get("Negro").anadirPropiedad((Propiedad) encontrar_casilla("Solar1"));
        grupos.get("Negro").anadirPropiedad((Propiedad) encontrar_casilla("Solar2"));

        grupos.put("Celeste", new Grupo());
        grupos.get("Celeste").setColorGrupo("Celeste");
        grupos.get("Celeste").anadirPropiedad((Propiedad) encontrar_casilla("Solar3"));
        grupos.get("Celeste").anadirPropiedad((Propiedad) encontrar_casilla("Solar4"));
        grupos.get("Celeste").anadirPropiedad((Propiedad) encontrar_casilla("Solar5"));

        grupos.put("Rosa", new Grupo());
        grupos.get("Rosa").setColorGrupo("Rosa");
        grupos.get("Rosa").anadirPropiedad((Propiedad) encontrar_casilla("Solar6"));
        grupos.get("Rosa").anadirPropiedad((Propiedad) encontrar_casilla("Solar7"));
        grupos.get("Rosa").anadirPropiedad((Propiedad) encontrar_casilla("Solar8"));

        grupos.put("Amarillo", new Grupo());
        grupos.get("Amarillo").setColorGrupo("Amarillo");
        grupos.get("Amarillo").anadirPropiedad((Propiedad) encontrar_casilla("Solar9"));
        grupos.get("Amarillo").anadirPropiedad((Propiedad) encontrar_casilla("Solar10"));
        grupos.get("Amarillo").anadirPropiedad((Propiedad) encontrar_casilla("Solar11"));

        grupos.put("Rojo", new Grupo());
        grupos.get("Rojo").setColorGrupo("Rojo");
        grupos.get("Rojo").anadirPropiedad((Propiedad) encontrar_casilla("Solar12"));
        grupos.get("Rojo").anadirPropiedad((Propiedad) encontrar_casilla("Solar13"));
        grupos.get("Rojo").anadirPropiedad((Propiedad) encontrar_casilla("Solar14"));

        grupos.put("Marron", new Grupo());
        grupos.get("Marron").setColorGrupo("Marron");
        grupos.get("Marron").anadirPropiedad((Propiedad) encontrar_casilla("Solar15"));
        grupos.get("Marron").anadirPropiedad((Propiedad) encontrar_casilla("Solar16"));
        grupos.get("Marron").anadirPropiedad((Propiedad) encontrar_casilla("Solar17"));

        grupos.put("Verde", new Grupo());
        grupos.get("Verde").setColorGrupo("Verde");
        grupos.get("Verde").anadirPropiedad((Propiedad) encontrar_casilla("Solar18"));
        grupos.get("Verde").anadirPropiedad((Propiedad) encontrar_casilla("Solar19"));
        grupos.get("Verde").anadirPropiedad((Propiedad) encontrar_casilla("Solar20"));

        grupos.put("Azul", new Grupo());
        grupos.get("Azul").setColorGrupo("Azul");
        grupos.get("Azul").anadirPropiedad((Propiedad) encontrar_casilla("Solar21"));
        grupos.get("Azul").anadirPropiedad((Propiedad) encontrar_casilla("Solar22"));
    }

    // Construye el texto coloreado de la casilla + ids de avatares
    private String textoCasilla(Casilla c) {
        String color = colorPorTipo(c);//  Obtiene color según tipo
        String nombreColoreado = color + c.getNombre() + Valor.RESET;//Pone color al nombre pero valor.RESET quita el color al final.
        //funciona así: color = pone un color. c.getNombre() = "unnombre" lo pinta del color dicho. Valor.RESET = deja de pintar.
        //si no, todo lo que se imprima después de la casilla tendría ese color y queremos que solo tenga color el nombre de la casilla y no los avatares y demas
        String avs = avataresStr(c);//Obtiene fichas en la casilla
        return nombreColoreado + avs;// Junta nombre + fichas
    }

    @Override//sobrescribe el metodo toString de la clase Object
    public String toString() {//metodo que convierte el tablero en una cadena de texto para imprimirlo
        StringBuilder sb = new StringBuilder();//para añadir texto

        ArrayList<Casilla> sur = posiciones.get(0);   // 0-9: Salida, Solar1...Solar5
        ArrayList<Casilla> oeste = posiciones.get(1); // 10-19: Carcel, Solar6...Solar11
        ArrayList<Casilla> norte = posiciones.get(2); // 20-29: Parking, Solar12...Solar17
        ArrayList<Casilla> este = posiciones.get(3);  // 30-39: IrCarcel, Solar18...Solar22

        int cw = Math.max(10, calcularAnchoCelda(8));

        // FILA SUPERIOR: NORTE (20-29) + IRCARCEL (30)
        sb.append(" ");
        for (int i = 0; i < norte.size() + 1; i++) {
            sb.append("_".repeat(cw)).append(" ");
        }
        sb.append("\n");

        sb.append("|");
        for (Casilla c : norte) {
            sb.append(formatearCeldaSuperior(textoCasilla(c), cw)).append("|");
        }
        sb.append(formatearCeldaSuperior(textoCasilla(este.get(0)), cw)).append("|\n"); // IrCarcel

        // FILAS INTERMEDIAS (9 filas)
        for (int fila = 0; fila < 9; fila++) {
            // Lado OESTE (de abajo a arriba: Solar11, Solar10...Solar6)
            Casilla casillaOeste = oeste.get(9 - fila); // Solar11, Solar10...Solar6

            // Lado ESTE (de arriba a abajo: Solar18, Solar19...Solar22)
            Casilla casillaEste = este.get(fila + 1); // Solar18, Solar19...Solar22

            sb.append("|")
                    .append(formatearCeldaLateral(textoCasilla(casillaOeste), cw))
                    .append("|")
                    .append(" ".repeat(98))// Espacio central fijo
                    .append("|")
                    .append(formatearCeldaLateral(textoCasilla(casillaEste), cw))
                    .append("|\n");
        }

        // FILA INFERIOR: CARCEL (10) + SUR (9-1) + SALIDA (0)
        sb.append("|")
                .append(formatearCeldaInferior(textoCasilla(oeste.get(0)), cw)) // Carcel
                .append("|");

        // Dibujar lado SUR de derecha a izquierda (Solar5, Solar4...Solar1)
        for (int i = 9; i >= 1; i--) {
            sb.append(formatearCeldaInferior(textoCasilla(sur.get(i)), cw)).append("|");
        }

        // Salida al final
        sb.append(formatearCeldaInferior(textoCasilla(sur.get(0)), cw)).append("|\n");

        return sb.toString();
    }

    // Mapea tipo/grupo a color ANSI
    private String colorPorTipo(Casilla c) {
        String tipo = c.getTipo();//Obtiene el tipo de casilla
        if ("Solar".equalsIgnoreCase(tipo)) {//si es solar
            return colorSolar(c);//coge el color del solar
        } else if ("Servicios".equalsIgnoreCase(tipo)) {//si es servicio
            return Valor.BLACK;//servicios son negro
        } else if ("Transporte".equalsIgnoreCase(tipo)) {//si es transporte
            return Valor.BLACK;//transporte es negro
        } else if ("Impuesto".equalsIgnoreCase(tipo)) {
            return Valor.BLACK;// Impuestos son Negro
        } else if ("Especial".equalsIgnoreCase(tipo)) {//si es especial
            return Valor.BLACK; // Salida, Carcel, Parking, IrCarcel
        } else if ("Suerte".equalsIgnoreCase(tipo)) {//si es suerte
            return Valor.BLACK;//suerte es negra
        } else if ("Accion".equalsIgnoreCase(tipo)) {
            return Valor.BLACK;
        } else if ("Comunidad".equalsIgnoreCase(tipo)) {//si es comunidad
            return Valor.BLACK;//comunidad es negra
        }
        return Valor.WHITE;//por defecto blanco
    }

    // Colores para grupos de solares (ajústalos a tu gusto)
    private String colorSolar(Casilla c) {
        Grupo grupo = null;
        if (c instanceof Propiedad) {
            grupo = ((Propiedad) c).getGrupo();
        }
        String g = (grupo != null && grupo.getColorGrupo() != null)
                ? grupo.getColorGrupo().toLowerCase()
                : "";
        switch (g) {
            case "negro":   return Valor.BLACK;
            case "celeste": return Valor.CYAN;
            case "rosa":    return Valor.PURPLE;
            case "rojo":    return Valor.RED;
            case "amarillo":return Valor.YELLOW;
            case "verde":   return Valor.GREEN;
            case "marron":  return Valor.WHITE;   // no hay marrón ANSI; usa blanco
            case "azul":    return Valor.BLUE;
            default:        return Valor.WHITE;
        }
    }

    // Sufijo con ids de avatares en la casilla
    private String avataresStr(Casilla c) {
        if (c.getAvatares().isEmpty()) return "";//si no hay avatares, devuelve cadena vacía
        StringBuilder sb = new StringBuilder();//crea un StringBuilder para construir la cadena
        sb.append(" &");
        for (Avatar a : c.getAvatares()) sb.append(a.getId());//recoore avatares en la casilla y añade su id
        return sb.toString();//devuelve la cadena con los ids de los avatares
    }

    // Calcula ancho de celda mínimo según texto visible más largo
    private int calcularAnchoCelda(int min) {
        int max = 0;
        for (ArrayList<Casilla> lado : posiciones) {//recorre cada lado del tablero
            for (Casilla c : lado) {//recorre cada casilla del lado
                int len = longitudVisible(c.getNombre());//obtiene la longitud visible del nombre de la casilla
                if (len > max) max = len;//si la longitud es mayor que el máximo actual, actualiza el máximo
            }
        }
        return Math.max(min, max);//devuelve el máximo entre el mínimo pasado como parámetro y el máximo encontrado
    }

    // Celdas superior/inferior/lateral con cálculo de ancho por longitud visible
    private String formatearCeldaSuperior(String text, int cw) {
        int v = longitudVisible(text);//obtiene la longitud visible del texto
        if (v >= cw) return text;//si la longitud es mayor o igual que el ancho de celda, devuelve el texto tal cual
        return text + "_".repeat(cw - v);//si no, añade guiones bajos al final para completar el ancho de celda
    }

    private String formatearCeldaInferior(String text, int cw) {
        int v = longitudVisible(text);//obtiene la longitud visible del texto
        if (v >= cw) return text; // CORRECCIÓN: si ya cabe, devolvemos el texto tal cual
        return "_".repeat(cw - v) + text;//si no, añade guiones bajos al principio para completar el ancho de celda
    }

    private String formatearCeldaLateral(String text, int cw) {
        int v = longitudVisible(text);//obtiene la longitud visible del texto
        if (v >= cw) return text;//si la longitud es mayor o igual que el ancho de celda, devuelve el texto tal cual
        return text + " ".repeat(cw - v);//si no, añade espacios al final para completar el ancho de celda
    }

    //Método usado para buscar la casilla con el nombre pasado como argumento:
    public Casilla encontrar_casilla(String nombre){
        for (ArrayList<Casilla> lado : posiciones) {//recorre los lados del tablero
            for (Casilla c : lado) {//recorre las casillas de cada lado
                if (c.getNombre().equalsIgnoreCase(nombre)) return c;//si el nombre coincide, devuelve la casilla
            }
        }
        return null;//si no encuentra la casilla, devuelve null
    }

    // Exponer posiciones para movimiento de avatares
    // Devuelve la estructura de casillas del tablero
    public ArrayList<ArrayList<Casilla>> getPosiciones() {
        return posiciones;
    }
}