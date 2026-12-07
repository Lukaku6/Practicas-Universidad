package monopoly.exceptions;

//Nivel 3: se lanza cuando el jugador intenta operar sobre una propiedadque no le pertenece.

public class NoEsDuenhoException extends UsuarioException {
    public NoEsDuenhoException(String jugador, String casilla) {
        super(jugador + " no es el dueño de " + casilla + ".");
    }
}
// Constructor que recibe el nombre del jugador y la casilla, y pasa un mensaje descriptivo al constructor de la clase base UsuarioException.
// El mensaje indica que el jugador no es el dueño de la casilla especificada.
// Esta excepción se utiliza para manejar errores específicos relacionados con la propiedad de las casillas en el juego.
//Excepcion: significa que es una clase que representa un error o una condición excepcional que puede
