package monopoly;

import partida.Jugador;
import java.util.ArrayList;

public final class Solar extends Propiedad {//clase que representa las casillas de tipo solar del tablero
// Solar:Representa las casillas de tipo "Solar".
    private float alquilerBase;
    private int alquilerCasa;
    private int alquilerHotel;
    private int alquilerPiscina;
    private int alquilerPista;

    private int precioCasa;
    private int precioHotel;
    private int precioPiscina;
    private int precioPista;

    public Solar(String nombre,
                 int posicion,
                 float precioCompra,
                 float hipoteca,
                 float alquilerBase,
                 int alquilerCasa,
                 int alquilerHotel,
                 int alquilerPiscina,
                 int alquilerPista,
                 int precioCasa,
                 int precioHotel,
                 int precioPiscina,
                 int precioPista,
                 Jugador banca) {

        super(nombre, "Solar", posicion, precioCompra, banca);
//constructor de la clase Solar que llama al constructor de la clase base Propiedad
        this.alquilerBase = alquilerBase;
        this.hipoteca = hipoteca;
        this.alquilerCasa = alquilerCasa;
        this.alquilerHotel = alquilerHotel;
        this.alquilerPiscina = alquilerPiscina;
        this.alquilerPista = alquilerPista;
        this.precioCasa = precioCasa;
        this.precioHotel = precioHotel;
        this.precioPiscina = precioPiscina;
        this.precioPista = precioPista;
    }

    // Getters necesarios para Juego

    public int getPrecioCasa() { return precioCasa; }
    public int getPrecioHotel() { return precioHotel; }
    public int getPrecioPiscina() { return precioPiscina; }
    public int getPrecioPista() { return precioPista; }

    public int getAlquilerCasa() { return alquilerCasa; }
    public int getAlquilerHotel() { return alquilerHotel; }
    public int getAlquilerPiscina() { return alquilerPiscina; }
    public int getAlquilerPista() { return alquilerPista; }

    // Métodos de edificaciónccomo anres

    public void edificar(String tipo) {
        if (tipo.equalsIgnoreCase("casa"))
            agregarEdificio(new Casa(precioCasa, alquilerCasa));
        else if (tipo.equalsIgnoreCase("hotel"))
            agregarEdificio(new Hotel(precioHotel, alquilerHotel));
        else if (tipo.equalsIgnoreCase("piscina"))
            agregarEdificio(new Piscina(precioPiscina, alquilerPiscina));
        else if (tipo.equalsIgnoreCase("pista") || tipo.equalsIgnoreCase("pista de deporte"))
            agregarEdificio(new PistaDeporte(precioPista, alquilerPista));
    }

    @Override// Método para calcular el alquiler a pagar
    public float alquiler(int tirada) {
        int aPagar = (int) alquilerBase;

        if (grupo != null && grupo.esDuenhoGrupo(duenho))
            aPagar *= 2;

        if (!edificios.isEmpty()) {
            for (Edificio e : edificios) {
                switch (e.getTipo().toLowerCase()) {
                    case "casa": aPagar += alquilerCasa; break;
                    case "hotel": aPagar += alquilerHotel; break;
                    case "piscina": aPagar += alquilerPiscina; break;
                    case "pista": aPagar += alquilerPista; break;
                }
            }
        }

        return aPagar;
    }

    @Override// Método para obtener el valor total del solar
    public float valor() {
        return valor;
    }

    @Override
    public boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada,
                                  ArrayList<Jugador> todosJugadores) {

        this.incrementarVisita();

        if (duenho != null && !duenho.equals(actual) && !duenho.equals(banca)) {

            if (hipotecada) {
                Juego.getConsola().imprimir("La propiedad está hipotecada, no se paga alquiler.");
                return true;
            }

            int aPagar = (int) alquiler(tirada);

            if (actual.getFortuna() >= aPagar) {
                actual.sumarFortuna(-aPagar);
                actual.sumarGastos(aPagar);
                duenho.sumarFortuna(aPagar);

                actual.sumarPagoAlquiler(aPagar);
                duenho.sumarCobroAlquiler(aPagar);
                this.sumarIngresos(aPagar);

                Juego.getConsola().imprimir(actual.getNombre()
                        + " paga " + aPagar + "€ de alquiler a "
                        + duenho.getNombre() + ".");

                return true;
            } else {
                Juego.getConsola().imprimir(actual.getNombre()
                        + " no puede pagar " + aPagar + "€.");
                return false;
            }
        }

        return true;
    }
    // MÉTODOS  nuevos

    // Alias del método isHipotecada() de Propiedad
    public boolean estaHipotecada() {
        return this.hipotecada;
    }

    // Alias de hipotecar(), aunque ya existe en Propiedad
    public void hipotecar() {
        this.hipotecada = true;
    }

}
