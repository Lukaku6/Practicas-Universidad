package monopoly;

//Interfaz Consola:Define la funcionalidad para imprimir mensajes y pedir datos al usuario.
 //  permite abstraer la entrada y salida del programa,
 //facilitando posibles cambios futuros en la interfaz de usuario.
//lo uqe hace es definir los metodos que deben implementar las clases que usen esta interfaz
public interface Consola {
    
    //Imprime un mensaje al usuario. mensaje:El mensaje que se desea mostrar al usuario

    void imprimir(String mensaje);
    
//Solicita datos al usuario mostrando una descripción. descripcion: El mensaje que se muestra al usuario antes de leer
// devuelve Los datos introducidos por el usuario como String

    String leer(String descripcion);//metodo que lee datos del usuario
}