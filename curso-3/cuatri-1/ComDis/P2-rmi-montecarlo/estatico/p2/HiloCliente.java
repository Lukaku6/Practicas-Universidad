/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package p2;


import java.rmi.Naming;


/**
 *
 * @author lukas
 */
public class HiloCliente extends Thread {
    
    private final long[] resultados;      // array compartido donde se escribe el resultado de ESTE hilo
    private final int indice;             // posición que le toca escribir a ESTE hilo
    private final String url;             // URL RMI del servidor asignado
    private final long puntosAsignados;   // bloque fijo de puntos calculado de antemano (reparto estático)
    
    
  
    public HiloCliente(long[] resultados, int indice, String url, long puntosAsignados) {
        this.resultados = resultados;
        this.indice = indice;
        this.url = url;
        this.puntosAsignados = puntosAsignados;
    }

    @Override
    public void run() {
        try {
            // importante castear a la interfaz remota y no a la clase implementacion
            InterfazServer stub = (InterfazServer) Naming.lookup(url);

            // Reparto estático: una única llamada con el bloque fijo que le tocó a este servidor.
            long m = stub.calcularIntegral(puntosAsignados);

            resultados[indice] = m; // cada hilo escribe SOLO en su propia posición
        } catch (Exception e) {
            System.err.println("Error con " + url + ": " + e.getMessage());
            resultados[indice] = 0; // marcador de error para este servidor
        }
    }
}