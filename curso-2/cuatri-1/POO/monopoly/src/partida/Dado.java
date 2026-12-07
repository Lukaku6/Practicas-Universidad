package partida;

import java.util.Random;

//Dado: simula un lanzamiento aleatorio entre 1 y 6.
public class Dado {
    //El dado solo tiene un atributo en nuestro caso: su valor.
    private int valor;

    private static final Random RNG = new Random();
    //static es compartido por TODOS los objetos de la MISMA CLASE, es decir, es compartido para todas las instancias de Dado
    //final para que no cambie

    // Metodo para simular lanzamiento de un dado: devuelve un valor aleatorio entre 1 y 6.
    public int hacerTirada() {
        this.valor = RNG.nextInt(6) + 1;//genera un número aleatorio entre 0 y 5, y le suma 1 para que esté entre 1 y 6
        return this.valor;//devuelve el valor generado
    }

    // Getter opcional
    public int getValor() {
        return valor;
    }
}