package monopoly;

import partida.Jugador;
import java.util.ArrayList;


 //Accion:Clase abstracta que representa casillas que disparan acciones de cartas (Suerte,Caja (Comunidad), Parking)

 //No tiene lógica propia, porque toda la lógica real está en las subclases.
//Cada subclase implementa su propia acción.
//Hereda de Casilla. que es la clase base de todas las casillas del tablero.
//se abstracta significa que no se puede instanciar directamente, sino que sirve como plantilla para otras clases.



public abstract class Accion extends Casilla {//clase abstracta que representa casillas

    public Accion(String nombre, int posicion, Jugador banca) {//constructor de la clase Accion
        super(nombre, "Accion", posicion, 0, banca);
        //llama al constructor de la clase base Casilla con los parametros nombre,tipo,posicion,precio,banca
        //tipo es "Accion" y precio es 0 porque las casillas de accion no tienen precio de compra
        //banca es el jugador que representa al banco en el juego
        //susper es para llamar al constructor de la clase base Casilla
    }

    // Cada subclase implementa su propia acción:
    @Override//sobrescribe el metodo evaluarCasilla de la clase Casilla
    public abstract boolean evaluarCasilla(Jugador actual, Jugador banca, int tirada, ArrayList<Jugador> todosJugadores);
    //el metodo evaluarCasilla toma como parametros el jugador actual, el banco, la tirada de dados y la lista de todos los jugadores
    //devuelve un booleano que indica si el jugador puede continuar su turno o no despues

    @Override//sobrescribe el metodo infoCasilla de la clase Casilla
    public String infoCasilla() {
        return "{ tipo: accion, nombre: " + nombre + " }";//devuelve una cadena con la informacion de la casilla de accion
    }
}
