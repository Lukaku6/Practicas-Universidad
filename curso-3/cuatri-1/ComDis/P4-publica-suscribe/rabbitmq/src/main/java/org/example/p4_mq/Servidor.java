package org.example.p4_mq;

import com.rabbitmq.client.Channel;
import com.rabbitmq.client.Connection;
import com.rabbitmq.client.ConnectionFactory;

import java.io.BufferedReader;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;

/**
 * Publicador: lee el archivo de intervalos RR y publica un dato por segundo.
 *
 * Usa un exchange FANOUT: el exchange entrega una copia de cada mensaje a TODAS
 * las colas enlazadas a él. Así el servidor no sabe cuántos clientes hay ni
 * quiénes son; solo publica en el exchange.
 */
public class Servidor {

    public static final String EXCHANGE = "rr_fanout";

    private final Channel canal;

    public Servidor(Channel canal) throws IOException {
        this.canal = canal;
        // Declarar es idempotente: si el cliente ya lo creó, no pasa nada
        canal.exchangeDeclare(EXCHANGE, "fanout");
    }

    public static void main(String[] args) throws Exception {
        // Si no se indica archivo, se usa rr1.txt de la carpeta actual
        Path ruta = Path.of(args.length > 0 ? args[0] : "/home/lukas/Escritorio/P4_MQ/P4_MQ/rr1.txt");
        if (!Files.isReadable(ruta)) {
            System.err.println("No se puede leer el archivo: " + ruta.toAbsolutePath());
            return;
        }



        ConnectionFactory factory = new ConnectionFactory();
        factory.setHost("localhost"); // usuario guest/guest por defecto

        try (Connection conexion = factory.newConnection(); Channel canal = conexion.createChannel()) {
            new Servidor(canal).publicarArchivo(ruta);
        }
    }

    /** Lee el archivo línea a línea y publica cada dato, uno por segundo. */
    public void publicarArchivo(Path ruta) throws IOException, InterruptedException {
        System.out.println("Publicando " + ruta + " en el exchange '" + EXCHANGE + "'...");
        try (BufferedReader lector = Files.newBufferedReader(ruta, StandardCharsets.UTF_8)) {
            String linea;
            while ((linea = lector.readLine()) != null) {
                Double rr = parsearLinea(linea);
                if (rr == null) continue; // línea vacía o no numérica: se salta

                // Routing key vacía: en un fanout se ignora
                canal.basicPublish(EXCHANGE, "", null, rr.toString().getBytes(StandardCharsets.UTF_8));
                System.out.println("Publicado: " + rr);
                Thread.sleep(1000);
            }
        }
        System.out.println("Fin del archivo. El servidor termina.");
    }

    private static Double parsearLinea(String linea) {
        try {
            return Double.parseDouble(linea.trim());
        } catch (NumberFormatException e) {
            return null;
        }
    }
}
