package org.example.p4;

import java.rmi.RemoteException;

/**
 * Hilo que renueva la suscripción del cliente en el servidor.
 * Se crea uno NUEVO cada vez que se pulsa el botón "Renovar", porque un Thread
 * solo se puede arrancar (start) una vez.
 *
 * La llamada se hace en este hilo, y no en el de JavaFX, para que la ventana no
 * se congele mientras espera la respuesta del servidor.
 */
public class HiloRenovacion extends Thread {

    private final InterfazServidor servidor;
    private final InterfazCliente stubCliente;
    private final int segundos;
    private final VentanaGrafica ventana;

    public HiloRenovacion(InterfazServidor servidor, InterfazCliente stubCliente,
                          int segundos, VentanaGrafica ventana) {
        this.servidor = servidor;
        this.stubCliente = stubCliente;
        this.segundos = segundos;
        this.ventana = ventana;
    }

    @Override
    public void run() {
        try {
            servidor.suscribirse(stubCliente, segundos);
            System.out.println("Suscripción renovada: " + segundos + " s");
            ventana.mostrarMensaje("Suscripción renovada: " + segundos + " s");
        } catch (RemoteException e) {
            System.err.println("No se pudo renovar: " + e.getMessage());
            ventana.mostrarMensaje("No se pudo renovar: " + e.getMessage());
        }
    }
}
