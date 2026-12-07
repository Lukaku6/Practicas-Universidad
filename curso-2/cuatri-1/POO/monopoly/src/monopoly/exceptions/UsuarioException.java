package monopoly.exceptions;

//Nivel 2: excepciones originadas por acciones del usuario (validaciones, reglas, etc.).
 //Este es el nivel intermedio: las excepciones concretas del usuario extienden de aquí.

public class UsuarioException extends JuegoException {
    public UsuarioException() { super(); }
    public UsuarioException(String message) { super(message); }
    public UsuarioException(String message, Throwable cause) { super(message, cause); }
}
// Clase base para todas las excepciones relacionadas con acciones del usuario.
// Proporciona constructores para crear excepciones con mensajes y causas.
// Esta excepción se utiliza para manejar errores específicos relacionados con las acciones del usuario en el juego.
// Excepcion: significa que es una clase que representa un error o una condición excepcional que puede
// ocurrir durante la ejecución de un programa.