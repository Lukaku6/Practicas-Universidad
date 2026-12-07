package monopoly.exceptions;

//Nivel 3: se lanza cuando se intenta crear un jugador cuyo nombre ya existe./
public class JugadorExistenteException extends UsuarioException {
    public JugadorExistenteException(String nombre) {
        super("Ya existe un jugador con el nombre: " + nombre);
    }
}
// Constructor que recibe el nombre del jugador existente y pasa un mensaje descriptivo al constructor de la clase base UsuarioException.
// El mensaje indica que ya existe un jugador con el nombre proporcionado.
// Esta excepción se utiliza para manejar errores específicos relacionados con la creación de jugadores en el juego.
//Excepcion: significa que es una clase que representa un error o una condición excepcional que puede
// ocurrir durante la ejecución de un programa.
// Todas las excepciones personalizadas del juego deben extender de esta clase para mantener una jerarquía clara y organizada.

