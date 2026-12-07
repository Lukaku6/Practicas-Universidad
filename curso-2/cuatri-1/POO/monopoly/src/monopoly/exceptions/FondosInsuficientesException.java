package monopoly.exceptions;

//Nivel 3: se lanza cuando el jugador no tiene suficiente dinero para realizar
 //una acción (comprar, deshipotecar, construir, pagar multa...).
public class FondosInsuficientesException extends UsuarioException {
    public FondosInsuficientesException(String detalle) {
        super("Fondos insuficientes: " + detalle);
    }
}// Constructor que recibe un detalle del error y pasa un mensaje descriptivo al constructor de la clase base UsuarioException.
// El mensaje indica que los fondos son insuficientes, incluyendo el detalle proporcionado.
// Esta excepción se utiliza para manejar errores específicos relacionados con la falta de fondos en el juego.
//Excepcion: significa que es una clase que representa un error o una condición excepcional que puede