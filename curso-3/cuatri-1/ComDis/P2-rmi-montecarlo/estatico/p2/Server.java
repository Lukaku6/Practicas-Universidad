/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package p2;



import java.rmi.RemoteException;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;

/**
 *
 * @author lukas
 */



// para lanzar este programa: java -cp P2.jar p2.Server 1099  (si queremos abrir mas servers, abrimos los puertos contiguos mayores a 1099)



public class Server {
    
    
    public static void main(String[] args) {
     
    System.out.print("Se ha iniciado al simulador de Montecarlo como servidor. ");
    
    
    if (args.length == 0) {
            System.out.println("No se ha introducido ningún argumento.");
            return;
        }
        
       try {
            int puerto = Integer.parseInt(args[0]);

            System.out.println("Iniciando el servidor de Montecarlo en el puerto " + puerto);

            // 1. Instanciar el objeto remoto
            ServerImpl s = new ServerImpl();

            // 2. Crear el registro RMI en el puerto indicado
            Registry registry = LocateRegistry.createRegistry(puerto);

            // 3. Publicar el objeto remoto en el registro RMI (usando la variable 's')
            registry.rebind("ServerImpl", s);

            System.out.println("Servidor publicado y listo para recibir peticiones.");

        } catch (NumberFormatException e) {
            System.err.println("Error: El puerto debe ser un número entero válido.");
        } catch (RemoteException e) {
            System.err.println("Error de RMI en el servidor: " + e.getMessage());
        }
    }
    }
    
    

