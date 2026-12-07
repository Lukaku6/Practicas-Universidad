package org.example.p4;

import java.io.IOException;
import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.rmi.server.ExportException;
import java.util.Scanner;
import java.rmi.Remote;
import java.rmi.Naming;


public class Cliente implements InterfazCliente{

    private VentanaGrafica ventana;

    public static void main(String[] args) {

        final int PUERTO = 1099;
        final String NOMBRE = "ServidorImpl"; // único objeto remoto publicado por el servidor

        Scanner scanner = new Scanner(System.in);

        System.out.println("Se ha iniciado el programa de monitoreo de frecuencia cardíaca como cliente:");

        String ip = new String();
        String url = new String();


        System.out.println("Introduce la IP del servidor " );

        ip = scanner.nextLine().trim();
        url = "rmi://" + ip + ":" + PUERTO + "/" + NOMBRE;

        Cliente cliente = new Cliente();//para exportar el objeto


        //Preparo el stub para poder invocar funciones del objeto remoto

        try {
            // importante castear a la interfaz remota y no a la clase implementacion
            InterfazServidor stub = (InterfazServidor) Naming.lookup(url);
            InterfazCliente stubCliente = (InterfazCliente) UnicastRemoteObject.exportObject(cliente, 0); //para exportar el cliente


            cliente.ventana = new VentanaGrafica(stub, stubCliente, 60);

            stub.suscribirse(stubCliente, 60); //le mandamos la referencia del stub del cliente para que solo pueda invocar las funciones de la interfaz del cliente


            System.out.println("Suscrito durante 60s");


        } catch (Exception e) {
            System.err.println("Error con " + url + ": " + e.getMessage());
        }


        scanner.close();
        System.out.println("Cliente finalizado.");


    }

    @Override
    public void notificar(double rr) throws RemoteException {
        System.out.println("RR recibido: " + rr + " s");

        representarGrafico(rr);

    }

    public void representarGrafico(double vpunto){
        if (ventana != null) {
            ventana.anadirPunto(vpunto); // internamente usa Platform.runLater
        }

    }

}
