/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Main.java to edit this template
 */
package p2;

/**
 *
 * @author lukas
 */

import java.util.HashMap;
import java.util.Map;
import java.util.Scanner;


//para lanzar este programa : java -cp P2.jar p2.Cliente 2   (el 2 solo si usamos 2 servers, si usamos mas, cambiamos el arg)


public class Cliente {
    
    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        
        if (args.length == 0) {
            System.out.println("No se ha introducido ningún argumento.");
            return;
        }
        
        int numServers = Integer.parseInt(args[0]);
        
        // Puerto del registry RMI, común a todos los servidores
        final int PUERTO = 1099;
        
        Scanner scanner = new Scanner(System.in);
        
        System.out.println("Se ha iniciado el simulador de Montecarlo como cliente.");
        
        // Se pregunta la IP de cada servidor. El nombre con el que se busca cada objeto
        // (ServerImpl0, ServerImpl1...) depende del orden en que arrancó cada servidor
        // en SU máquina, así que se cuenta cuántas veces se ha repetido cada IP:
        // la primera vez usa ServerImpl0, la segunda ServerImpl1, etc.
        String[] urlsServidores = new String[numServers];
        Map<String, Integer> usosPorIp = new HashMap<>();
        
        for (int i = 0; i < numServers; i++) {
            System.out.print("Introduce la IP del servidor " + (i + 1) + " (ej: localhost): ");
            String ip = scanner.nextLine().trim();
            
            int n = usosPorIp.merge(ip, 1, Integer::sum) - 1; // 0 la primera vez que aparece esa IP
            urlsServidores[i] = "rmi://" + ip + ":" + PUERTO + "/ServerImpl" + n;
        }

        System.out.print("Introduce el número de puntos que quieres generar para esta simulación de Montecarlo: ");

        long numPuntos = Long.parseLong(scanner.nextLine());
        scanner.close();
        
        // Array compartido donde cada hilo escribe únicamente en su posición asignada.
        long[] resultados = new long[numServers];
        
        // Reparto ESTÁTICO: se calcula de antemano cuántos puntos le tocan a cada servidor.
        // Se reparte a partes iguales (numPuntos / numServers), y el resto de la división
        // (numPuntos % numServers) se reparte uno a uno entre los primeros servidores,
        // de forma que la suma de todos los bloques sea EXACTAMENTE numPuntos.
        long[] puntosPorServidor = new long[numServers];
        long base = numPuntos / numServers;
        long resto = numPuntos % numServers;
        
        for (int i = 0; i < numServers; i++) {
            puntosPorServidor[i] = base + (i < resto ? 1 : 0);
        }
        
        HiloCliente[] hilos = new HiloCliente[numServers];
        
        // Cronometración: se mide el tiempo transcurrido desde que se lanzan los hilos
        // hasta que todos han finalizado (tiempo de cálculo concurrente).
        long tiempoInicio = System.nanoTime();
        
        for (int i = 0; i < numServers; i++) {
            hilos[i] = new HiloCliente(resultados, i, urlsServidores[i], puntosPorServidor[i]);
        }
        
        for (HiloCliente h : hilos) {
            h.start();
        }
        
        for (HiloCliente h : hilos) {
            try {
                h.join();
            } catch (InterruptedException e) {
                System.err.println("El hilo fue interrumpido: " + e.getMessage());
            }
        }
        
        long tiempoFin = System.nanoTime();
        double tiempoTotalSegundos = (tiempoFin - tiempoInicio) / 1_000_000_000.0; //para q aparezca en segundos, ya q nos lo da en Nanosegundos
        
        long resultadoFinal = 0;
        
        for (int i = 0; i < numServers; i++) {
            resultadoFinal = resultadoFinal + resultados[i];
        }
        
        double integral = (double) resultadoFinal / numPuntos;
        
        System.out.println("El resultado de esta simulación de Montecarlo es de " + integral + " tras haber utilizado " + numPuntos + " puntos");
        System.out.println("Tiempo total de cálculo: " + tiempoTotalSegundos + " segundos");
        System.out.println("Servidores utilizados: " + numServers);
    }
    
}