package org.example.p4;

import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.rmi.server.ExportException;
import java.util.Scanner;
import java.rmi.Remote;

public interface InterfazCliente extends Remote {

    //definimos las funciones del cliente que pueden ser invocadas por el servidor
    void notificar(double rr) throws RemoteException;



}
