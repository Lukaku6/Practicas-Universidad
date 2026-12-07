/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package p2;
import java.rmi.Remote;
import java.rmi.RemoteException;
/**
 *
 * @author lukas
 */
public interface InterfazServer extends Remote {
    
    
    public long calcularIntegral(long puntos) throws RemoteException;
    
}
