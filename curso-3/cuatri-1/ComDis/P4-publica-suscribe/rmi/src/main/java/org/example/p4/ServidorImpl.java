package org.example.p4;

import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.rmi.server.ExportException;
import java.util.Scanner;
import java.rmi.Remote;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.io.BufferedReader;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;

import java.util.Map;
import java.util.concurrent.ConcurrentHashMap;

//un objeto remoto como este, al recibir varias peticiones, es capaz de generar hilos por su cuenta para poder manejarlas.
//por tanto, no tenemos q adaptar el codigo a que uno o varios clientes se suscriban a las notificaciones

public class ServidorImpl extends UnicastRemoteObject implements InterfazServidor{

    private final Map<InterfazCliente, Long> suscriptores = new ConcurrentHashMap<>();

    public ServidorImpl() throws RemoteException {
        super();
    }


    //implementamos las funciones que se definen en la interfaz
    //no es necesario que leamos el archivo paralelamente a que recibamos las peticiones de suscripcion pq la gestion de hilos del objeto remoto ya lo hace por nosotros.
    // por eso no extendemos a thread ni cosas así:


    @Override
    public void suscribirse(InterfazCliente cliente, int segundos) throws RemoteException {
        if (cliente == null || segundos <= 0) {
            throw new RemoteException("Suscripción no válida: el tiempo debe ser mayor que 0.");
        }

        long caducidad = System.currentTimeMillis() + segundos * 1000L;
        Long anterior = suscriptores.put(cliente, caducidad); //para verificar si es nuevo suscriptor o ya existente renovado

        if (anterior == null) {
            System.out.println("Nuevo suscriptor durante " + segundos + " s. Suscriptores: " + suscriptores.size());
        } else {
            System.out.println("Suscripción renovada a " + segundos + " s. Suscriptores: " + suscriptores.size());
        }
    }




    //funcion para leer el archivo de texto linea por linea, una linea x segundo. Lo leo en el hilo principal.
    public void leerArchivo(Path ruta) throws IOException {

        try (BufferedReader lector = Files.newBufferedReader(ruta, StandardCharsets.UTF_8)) {

            String linea;

            while ((linea = lector.readLine()) != null) {

                Double rr = parsearLinea(linea);

                if (rr != null) {
                    notificarCliente(rr);

                    try {
                        Thread.sleep(1000);
                    } catch (InterruptedException e) {
                        Thread.currentThread().interrupt();
                        return;
                    }
                }
            }
        }

        System.out.println("Fin del archivo.");
    }




    private Double parsearLinea(String linea) {
        linea = linea.trim();
        if (linea.isEmpty()) {
            return null;
        }
        String[] partes = linea.split("\\s+");
        try {
            return Double.parseDouble(partes[partes.length - 1]);
        } catch (NumberFormatException e) {
            return null;
        }
    }




    private void notificarCliente(double rr) {
        long ahora = System.currentTimeMillis(); //esta funcion la invocamos una vez por segundo asi que cada segundo verificamos si los clientes caducaron o no para eliminarlos del map o notificarlos

        for (Map.Entry<InterfazCliente, Long> entrada : suscriptores.entrySet()) {
            InterfazCliente cliente = entrada.getKey();
            long caducidad = entrada.getValue();

            if (ahora > caducidad) { //recordemos que el metodo que hemos utilizado al escribir en el hash es guardar la hora en la que entró la notificacion de suscripcion + 60 segundos y compararlo con la hora actual

                if (suscriptores.remove(cliente, caducidad)) {
                    System.out.println("Suscripción caducada. Suscriptores: " + suscriptores.size());
                }
                continue;
            }

            try {
                cliente.notificar(rr); // aquí el servidor invoca la función del cliente a través del stub que es lo que guardamos en el hashmap
            } catch (RemoteException e) {
                // el cliente se ha cerrado o no es accesible: lo damos de baja
                suscriptores.remove(cliente);
                System.out.println("Cliente inaccesible eliminado. Suscriptores: " + suscriptores.size());
            }
        }
    }
}
