package p2;

import java.rmi.RemoteException;
import java.rmi.server.UnicastRemoteObject;
import java.security.SecureRandom;

public class ServerImpl extends UnicastRemoteObject implements InterfazServer {

    public ServerImpl() throws RemoteException {
        super(); 
    }

    
    @Override
    public long calcularIntegral(long puntos) throws RemoteException {


        SecureRandom rnd = new SecureRandom(); 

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
