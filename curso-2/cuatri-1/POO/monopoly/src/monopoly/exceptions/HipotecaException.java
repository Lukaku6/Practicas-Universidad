package monopoly.exceptions;

//Nivel 3: errores relacionados con hipotecas (por ejemplo, hipotecar ya hipotecada).

public class HipotecaException extends UsuarioException {
    public HipotecaException(String message) {
        super(message);
    }
}
// Constructor que recibe un mensaje descriptivo del error y lo pasa al constructor de la clase base UsuarioException.
// Esta excepción se utiliza para manejar errores específicos relacionados con las hipotecas en el juego.
//Excepcion: significa que es una clase que representa un error o una condición excepcional que puede
