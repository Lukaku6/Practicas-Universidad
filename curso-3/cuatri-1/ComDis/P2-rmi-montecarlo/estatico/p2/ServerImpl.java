/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package p2;

import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.util.Random;
/**
 *
 * @author lukas
 */
public class ServerImpl extends UnicastRemoteObject implements InterfazServer{
    
     public ServerImpl() throws RemoteException {
        super(); // el constructor de UnicastRemoteObject EXPORTA el objeto automáticamente
    }
    
    
    @Override
    public long calcularIntegral(long puntos) throws RemoteException {
        
        
        long semilla_random = 12345L;
        Random rnd = new Random(semilla_random);
        
        long resultado = 0;

        for (long i = 0; i < puntos; i++) {
            double x = rnd.nextDouble(); // [0, 1)
            double y = rnd.nextDouble(); // [0, 1)

            double curva = Math.exp(-x * x);

            if (y <= curva) {
                resultado++;
            }
        }

        return resultado;
    }

    
}
