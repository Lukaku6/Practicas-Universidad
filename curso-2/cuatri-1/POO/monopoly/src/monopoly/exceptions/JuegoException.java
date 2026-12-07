package monopoly.exceptions;

//Nivel 1 (raíz) de la jerarquía de excepciones del juego.Todas las excepciones de la aplicación extienden de aquí.
public class JuegoException extends Exception {
    public JuegoException() { super(); }
    public JuegoException(String message) { super(message); }
    public JuegoException(String message, Throwable cause) { super(message, cause); }
} // Clase base para todas las excepciones relacionadas con el juego.
// // Proporciona constructores para crear excepciones con mensajes y causas.
// // Esta excepción se utiliza para manejar errores generales relacionados con el juego.
// //Excepcion: significa que es una clase que representa un error o una condición excepcional que puede ocurrir durante la ejecución de un programa.
// //Todas las excepciones personalizadas del juego deben extender de esta clase para mantener una jerarquía clara y organizada.
