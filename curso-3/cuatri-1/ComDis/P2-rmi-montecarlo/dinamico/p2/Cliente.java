package p2;

//para lanzar este programa : java -cp P2.jar p2.Cliente 4   (el argumento es OBLIGATORIO: número de peticiones = número de hilos)

import java.util.Scanner;

public class Cliente {

    public static void main(String[] args) {

        if (args.length == 0) {
            System.out.println("Uso: java -cp P2.jar p2.Cliente <numPeticiones>");
            return;
        }

        int numPeticiones;
        try {
            numPeticiones = Integer.parseInt(args[0]);
        } catch (NumberFormatException e) {
            System.err.println("Error: el argumento debe ser un número entero.");
            return;
        }
        if (numPeticiones <= 0) {
            System.err.println("Error: el número de peticiones debe ser mayor que 0.");
            return;
        }

        final int PUERTO = 1099;
        final String NOMBRE = "ServerImpl"; // único objeto remoto publicado por el servidor

        Scanner scanner = new Scanner(System.in);

        System.out.println("Se ha iniciado el simulador de Montecarlo como cliente.");

        // Se guardan TODAS las IP introducidas en un array y, para cada una, su URL RMI correspondiente en otro array (misma posición)
        String[] ips = new String[numPeticiones];
        String[] urls = new String[numPeticiones];
        for (int i = 0; i < numPeticiones; i++){
            System.out.println("Introduce la IP del servidor " + i );
                 
            ips[i] = scanner.nextLine().trim();
            urls[i] = "rmi://" + ips[i] + ":" + PUERTO + "/" + NOMBRE;
        }

        System.out.print("Introduce el número de puntos que quieres generar para esta simulación de Montecarlo: ");
        long numPuntos = Long.parseLong(scanner.nextLine().trim());
        scanner.close();

       // Array compartido donde cada hilo escribe únicamente en su posición asignada.
        long[] resultados = new long[numPeticiones];
        
        // Tamaño de cada bloque para el reparto dinámico de la carga.
        // Un tamaño menor aumenta el equilibrio entre servidores de distinta velocidad,
        // pero también aumenta el número de llamadas RMI.
         System.out.print("Introduce el tamaño de bloque dinámico: ");
        long tamBloque = Long.parseLong(scanner.nextLine().trim());
        scanner.close();
        
        // Gestor compartido del reparto dinámico de bloques.
        GestorBloques gestor = new GestorBloques(numPuntos, tamBloque);
        
        HiloCliente[] hilos = new HiloCliente[numPeticiones];
        
        // 4. Un hilo por servidor descubierto (cada hilo recibe la URL de su servidor).
        for (int i = 0; i < numPeticiones; i++) {
            hilos[i] = new HiloCliente(resultados, i, urls[i], gestor);
        }
        
        // Cronometración: desde que se lanzan los hilos hasta que todos han finalizado.
        long tiempoInicio = System.nanoTime();
        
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
        double tiempoTotalSegundos = (tiempoFin - tiempoInicio) / 1_000_000_000.0;
        
        long resultadoFinal = 0;
        
        for (int i = 0; i < numPeticiones; i++) {
            resultadoFinal = resultadoFinal + resultados[i];
        }
        
        double integral = (double) resultadoFinal / numPuntos;
        
        System.out.println("El resultado de esta simulación de Montecarlo es de " + integral + " tras haber utilizado " + numPuntos + " puntos");
        System.out.println("Tiempo total de cálculo: " + tiempoTotalSegundos + " segundos");
        System.out.println("Servidores utilizados: " + numPeticiones);
        System.out.println("Tamaño de bloque dinámico: " + tamBloque + " puntos");
    }
    
}