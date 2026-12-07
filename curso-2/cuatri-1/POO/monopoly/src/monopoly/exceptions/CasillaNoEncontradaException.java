package monopoly.exceptions;

// Nivel 3: se lanza cuando no se encuentra la casilla indicada por el usuario.
 // Extiende de UsuarioException para indicar que es un error causado por la acción del usuario.
public class CasillaNoEncontradaException extends UsuarioException {
    public CasillaNoEncontradaException(String nombre) {
        super("Casilla no encontrada: " + nombre);
    }
}
// Constructor que recibe el nombre de la casilla no encontrada y pasa un mensaje descriptivo al constructor de la clase base UsuarioException.
// El mensaje indica que la casilla no fue encontrada, incluyendo el nombre proporcionado por el usuario.
// Esta excepción se utiliza para manejar errores específicos relacionados con la búsqueda de casillas en el juego.
//Excepcion: significa que es una clase que representa un error o una condición excepcional que puede ocurrir durante la ejecución de un programa.