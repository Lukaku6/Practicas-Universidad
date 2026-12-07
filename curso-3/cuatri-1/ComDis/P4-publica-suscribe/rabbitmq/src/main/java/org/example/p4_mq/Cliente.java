package org.example.p4_mq;

import com.rabbitmq.client.Channel;
import com.rabbitmq.client.Connection;
import com.rabbitmq.client.ConnectionFactory;
import com.rabbitmq.client.DeliverCallback;
import javafx.application.Platform;

import java.nio.charset.StandardCharsets;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.ScheduledFuture;
import java.util.concurrent.TimeUnit;

/**
 * Suscriptor: recibe los datos RR durante un tiempo y los dibuja.
 *
 * Cada cliente tiene SU PROPIA cola (temporal, exclusiva y autoborrable) para que
 * el fanout le entregue una copia de cada dato, independientemente de los demás.
 *
 * Suscribir = la cola se enlaza (bind) al exchange durante el tiempo indicado por
 *             línea de comandos. Solo se puede hacer cuando NO se está suscrito
 *             (al arrancar o después de que la suscripción haya caducado).
 * Renovar   = estando suscrito, el tiempo restante pasa a ser EXACTAMENTE el valor
 *             elegido en la ventana (puede ser menor o mayor que lo que quedaba).
 *             Renovar a 0 s equivale a que se agote el tiempo: se termina la suscripción.
 * Caducidad = al agotarse el tiempo se desenlaza (unbind) y dejan de llegar datos.
 */
public class Cliente {

    // Mismo nombre y tipo que usa el servidor. exchangeDeclare es idempotente:
    // si el exchange ya existe con estos datos no pasa nada, y si no existe lo crea
    // el propio cliente. Así el cliente no depende de la clase Servidor.
    private static final String EXCHANGE = "rr_fanout";
    private static final String TIPO_EXCHANGE = "fanout";

    private final int segundosSuscripcion; // duración de cada suscripción (línea de comandos)
    private final Connection conexion;
    private final Channel canal;
    private final String cola;
    private VentanaGrafica ventana;

    // Un único hilo para todas las operaciones de suscripción (bind/unbind):
    // así se ejecutan en orden, nunca a la vez, y no bloquean la ventana.
    private final ScheduledExecutorService temporizador = Executors.newSingleThreadScheduledExecutor();
    private ScheduledFuture<?> caducidad; // la caducidad programada (solo se usa desde 'temporizador')

    // Se escriben desde 'temporizador' y se leen desde la ventana -> volatile
    private volatile boolean suscrito = false;
    private volatile long finSuscripcionMs = 0; // instante (System.currentTimeMillis) en que caduca

    public Cliente(int segundosSuscripcion) throws Exception {
        this.segundosSuscripcion = segundosSuscripcion;

        ConnectionFactory factory = new ConnectionFactory();
        factory.setHost("localhost");
        conexion = factory.newConnection();
        canal = conexion.createChannel();

        canal.exchangeDeclare(EXCHANGE, TIPO_EXCHANGE); // lo crea si no existe (idempotente)

        cola = canal.queueDeclare().getQueue();
    }

    public static void main(String[] args) throws Exception {
        int segundos;
        try {
            segundos = Integer.parseInt(args[0]);
            if (segundos <= 0) throw new NumberFormatException();
        } catch (ArrayIndexOutOfBoundsException | NumberFormatException e) {
            System.err.println("Uso: Cliente <segundos_de_suscripcion>   (entero positivo, p. ej. 45)");
            return;
        }
        System.out.println("Se ha iniciado el programa de monitoreo de frecuencia cardíaca como cliente.");
        System.out.println("Duración de la suscripción: " + segundos + " s");

        Cliente cliente = new Cliente(segundos);
        cliente.ventana = new VentanaGrafica(cliente);

        // Llega en un hilo de la librería fRabbitMQ; anadirPunto usa Platform.runLater
        DeliverCallback alRecibir = (consumerTag, entrega) -> {
            String mensaje = new String(entrega.getBody(), StandardCharsets.UTF_8);
            System.out.println("Recibido: " + mensaje);
            cliente.representarGrafico(Double.parseDouble(mensaje));
        };
        cliente.canal.basicConsume(cliente.cola, true, alRecibir, consumerTag -> { });

        cliente.suscribir(); // primera suscripción
    }

    public void representarGrafico(double vpunto) {
        ventana.anadirPunto(vpunto);
    }

    public int getSegundosSuscripcion() {
        return segundosSuscripcion;
    }

    public boolean isSuscrito() {
        return suscrito;
    }

    /** Segundos que le quedan a la suscripción actual (0 si no se está suscrito). */
    public long getSegundosRestantes() {
        if (!suscrito) return 0;
        long ms = finSuscripcionMs - System.currentTimeMillis();
        return Math.max(0, (ms + 999) / 1000); // redondeo hacia arriba
    }

    /** Suscribe durante el tiempo de la línea de comandos. Solo si NO se está suscrito. */
    public void suscribir() {
        temporizador.execute(() -> {
            if (suscrito) {
                ventana.mostrarMensaje("Ya estás suscrito: usa Renovar para cambiar el tiempo.");
                return;
            }
            if (programarCaducidad(segundosSuscripcion)) {
                System.out.println("Suscripción iniciada: " + segundosSuscripcion + " s");
            }
        });
    }

    /**
     * Renueva la suscripción: el tiempo restante pasa a ser 'segundos' (no se suma
     * a lo que quedaba). Con 0 se termina la suscripción. Solo si se está suscrito.
     */
    public void renovar(int segundos) {
        temporizador.execute(() -> { //para ordenes inmediatas
            if (!suscrito) {
                ventana.mostrarMensaje("La suscripción ha caducado: pulsa Suscribirse.");
                return;
            }
            if (segundos <= 0) {
                System.out.println("Renovación a 0 s: se finaliza la suscripción.");
                caducar();
                return;
            }
            if (programarCaducidad(segundos)) {
                System.out.println("Suscripción renovada: quedan " + segundos + " s");
            }
        });
    }

    /** Enlaza la cola y programa la caducidad dentro de 'segundos'. Se ejecuta en 'temporizador'. */
    private boolean programarCaducidad(int segundos) {
        try {
            if (caducidad != null) caducidad.cancel(false); // cancela la tarea programada porque el tiempo de q ocurra dicha tarea queremos modificarlo
            canal.queueBind(cola, EXCHANGE, "");  // si ya estaba enlazada, no pasa nada
            finSuscripcionMs = System.currentTimeMillis() + segundos * 1000L;
            caducidad = temporizador.schedule(this::caducar, segundos, TimeUnit.SECONDS); //para programar ordenes y guardarlas
            suscrito = true;
            ventana.actualizarEstado(true);
            ventana.mostrarMensaje("Suscrito: tiempo fijado a " + segundos + " s");
            return true;
        } catch (Exception e) {
            ventana.mostrarMensaje("Error al suscribir: " + e.getMessage());
            return false;
        }
    }

    /** Fin del tiempo: se quita el enlace y el exchange deja de mandar datos a esta cola. */
    private void caducar() {
        try {
            if (caducidad != null) caducidad.cancel(false); // por si se llega aquí renovando a 0
            caducidad = null;
            canal.queueUnbind(cola, EXCHANGE, "");
            suscrito = false;
            ventana.actualizarEstado(false);
            ventana.mostrarMensaje("Suscripción finalizada. Pulsa Suscribirse.");
            System.out.println("Suscripción finalizada.");
        } catch (Exception e) {
            ventana.mostrarMensaje("Error al caducar: " + e.getMessage());
        }
    }

    /** Al cerrar la ventana: se cierra la conexión (y con ella se borra la cola) y se sale. */
    public void cerrar() {
        temporizador.shutdownNow();
        try {
            conexion.close();
        } catch (Exception e) {
            // ya estaba cerrada: nada que hacer
        }
        Platform.exit();
        System.out.println("Cliente finalizado.");
        System.exit(0);
    }
}
