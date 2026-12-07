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
    
    private final long[] resultados;   // array compartido donde se escribe el resultado de ESTE hilo
    private final int indice;          // posición que le toca escribir a ESTE hilo
    private final String url;          // URL RMI del servidor asignado
    private final GestorBloques gestor; // gestor compartido del reparto dinámico de bloques
    
    
  
    public HiloCliente(long[] resultados, int indice, String url, GestorBloques gestor) {
        this.resultados = resultados;
        this.indice = indice;
        this.url = url;
        this.gestor = gestor;
    }

    @Override
    public void run() {
        long acumulado = 0; // puntos bajo la curva acumulados por este hilo a lo largo de todos sus bloques

        try {
            // importante castear a la interfaz remota y no a la clase implementacion
            InterfazServer stub = (InterfazServer) Naming.lookup(url);

            // Reparto dinámico: el hilo pide bloques al gestor hasta que no queden puntos.
            // Así si el servidor asociado es rápido procesará más bloques.
            long bloque;
            while ((bloque = gestor.siguienteBloque()) > 0) {
                long m = stub.calcularIntegral(bloque);
                acumulado += m;
            }

            resultados[indice] = acumulado; // cada hilo escribe SOLO en su propia posición
        } catch (Exception e) {
            System.err.println("Error con " + url + ": " + e.getMessage());
            resultados[indice] = 0; // marcador de error para este servidor
        }
    }
}
