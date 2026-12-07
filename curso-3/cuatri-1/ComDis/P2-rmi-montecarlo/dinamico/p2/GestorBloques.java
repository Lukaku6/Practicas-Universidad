/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package p2;

/**
 *
 * @author lukas
 */

/**
 * Gestor encargado del reparto dinámico de bloques de puntos entre los hilos cliente.
 * 
 * El trabajo total se divide en bloques de un tamaño configurable. Cada hilo cliente
 * solicita repetidamente un nuevo bloque a esta clase compartida hasta que se agotan
 * los puntos pendientes. De esta forma, los servidores más rápidos procesan más bloques,
 * logrando un equilibrio de carga dinámico.
 */
public class GestorBloques {
    
    private long puntosRestantes; // puntos que aún no se han asignado a ningún hilo
    private final long tamBloque; // tamaño de cada bloque que se reparte dinámicamente
    
    public GestorBloques(long puntosTotales, long tamBloque) {
        this.puntosRestantes = puntosTotales;
        this.tamBloque = tamBloque;
    }
    
    /**
     * Devuelve el tamaño del siguiente bloque disponible.
     * 
     * Este método es synchronized para garantizar que dos hilos no obtengan
     * el mismo bloque de puntos.
     * 
     * @return número de puntos del siguiente bloque, o 0 si no quedan puntos
     */
    public synchronized long siguienteBloque() {
        if (puntosRestantes <= 0) {
            return 0;
        }
        
        long bloqueActual = Math.min(tamBloque, puntosRestantes);
        puntosRestantes -= bloqueActual;
        return bloqueActual;
    }
    

}
