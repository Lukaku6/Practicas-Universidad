package org.example.p4;

import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.rmi.server.ExportException;
import java.util.Scanner;
import java.rmi.Remote;

public interface InterfazServidor extends Remote{

    //definimos las funciones del servidor y que pueden ser invocadas por el cliente
    public void suscribirse(InterfazCliente cliente, int segundos) throws RemoteException;


}
