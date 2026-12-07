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


public class Servidor {


    public static void main(String[] args) {

        if (args.length < 2) {
            System.out.println("No se ha introducido ningún argumento (puerto).");
            System.out.println("Uso: Servidor <puerto> [ruta_archivo]");
            return;
        }

        Path ruta = Path.of(args[1]);
        if (!Files.isReadable(ruta)) {
            System.err.println("No se puede leer el archivo: " + ruta.toAbsolutePath());
            return;
        }

        System.out.print("Se ha iniciado el programa de monitoreo de frecuencia cardíaca en el Servidor. ");



        try {
            int puerto = Integer.parseInt(args[0]);

            // Un único objeto remoto para todos los clientes/peticiones.

            ServidorImpl s = new ServidorImpl();

            Registry registry;

            registry = LocateRegistry.createRegistry(puerto);


            registry.rebind("ServidorImpl", s);
            System.out.println("Publicado como ServidorImpl en el puerto " + puerto);


            try {
                s.leerArchivo(ruta);
            } catch (IOException e) {
                System.out.println("Error al leer el archivo");
                return;
            }

        } catch (NumberFormatException e) {
            System.err.println("Error: El puerto debe ser un número entero válido.");
        } catch (RemoteException e) {
            System.err.println("Error de RMI en el servidor: " + e.getMessage());
        }

    }


}
