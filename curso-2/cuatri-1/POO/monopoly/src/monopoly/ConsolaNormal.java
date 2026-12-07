package monopoly;

import java.util.Scanner;

//ConsolaNormal:Implementación estándar de la interfaz Consola que utiliza
 //System.out para imprimir y Scanner para leer datos del usuario.

public class ConsolaNormal implements Consola {//clase que implementa la interfaz Consola
    //el objetivo es separar la logica de entrada y salida del programa de la logica del juego
    //Atributo Scanner para leer la entrada del usuario
    private Scanner scanner;
    public ConsolaNormal() {
        this.scanner = new Scanner(System.in);
    }//constructor que inicializa el scanner para leer desde la entrada estandar
    
    //Imprime un mensaje al usuario usando System.out.println.
     //Este es el ÚNICO lugar en todo el programa donde se puede usar System.out.println.
    //pq asi se separa la logica de salida del programa de la logica del juego, luego se usa getConsola() en la clase Juego para obtener la instancia de Consola y llamar a este metodo.
    @Override//sobrescribe el metodo imprimir de la interfaz Consola
    public void imprimir(String mensaje) {
        System.out.println(mensaje);
    }
    
    //Solicita datos al usuario mostrando una descripción y lee la respuesta. descripcion: El mensaje que se muestra antes de leer
     //devuleve Los datos introducidos por el usuario

    @Override//sobrescribe el metodo leer de la interfaz Consola
    public String leer(String descripcion) {
        System.out.print(descripcion);
        if (scanner.hasNextLine()) {
            return scanner.nextLine().trim();
        }
        return "";//devuelve una cadena vacia si no hay mas lineas
    }
    
    //Cierra el Scanner cuando sea necesario.
    public void cerrar() {
        if (scanner != null) {
            scanner.close();
        }
    }
}