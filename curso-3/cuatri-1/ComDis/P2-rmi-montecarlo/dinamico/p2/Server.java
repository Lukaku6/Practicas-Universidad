package p2;

import java.rmi.RemoteException;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.rmi.server.ExportException;

public class Server {

    public static void main(String[] args) {

        System.out.print("Se ha iniciado el simulador de Montecarlo como servidor. ");

        if (args.length == 0) {
            System.out.println("No se ha introducido ningún argumento (puerto).");
            return;
        }

        try {
            int puerto = Integer.parseInt(args[0]);

            // Un único objeto remoto para todos los clientes/peticiones.
            // RMI atenderá cada llamada concurrente en un hilo distinto del servidor.
            ServerImpl s = new ServerImpl();

            Registry registry;
            
            registry = LocateRegistry.createRegistry(puerto);
            

            registry.rebind("ServerImpl", s);
            System.out.println("Publicado como ServerImpl en el puerto " + puerto);

        } catch (NumberFormatException e) {
            System.err.println("Error: El puerto debe ser un número entero válido.");
        } catch (RemoteException e) {
            System.err.println("Error de RMI en el servidor: " + e.getMessage());
        }
    }
}
