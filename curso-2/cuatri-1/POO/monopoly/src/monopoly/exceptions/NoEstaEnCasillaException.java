package monopoly.exceptions;

//Nivel 3: se lanza cuando el usuario intenta realizar una acción sobre una casilla en la que su avatar no se encuentra.

public class NoEstaEnCasillaException extends UsuarioException {
    public NoEstaEnCasillaException(String accion, String casilla) {
        super("No puedes " + accion + " porque no estás en la casilla " + casilla + ".");
    }
}
// Constructor que recibe la acción que el usuario intentó realizar y la casilla en cuestión,
// y pasa un mensaje descriptivo al constructor de la clase base UsuarioException.
// El mensaje indica que el usuario no puede realizar la acción porque no está en la casilla especificada.
// Esta excepción se utiliza para manejar errores específicos relacionados con la ubicación del avatar del usuario en el juego.
// Excepcion: significa que es una clase que representa un error o una condición excepcional que puede ocurrir durante la ejecución de un programa.