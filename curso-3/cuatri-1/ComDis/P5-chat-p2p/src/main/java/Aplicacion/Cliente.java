package Aplicacion;

import java.rmi.Remote;
import java.rmi.RemoteException;
import java.util.List;

public interface Cliente extends Remote {

    //CALLBACKS INVOCADOS POR EL SERVIDOR

    //El servidor avisa de que un amigo se ha conectado (enLinea = true) o desconectado (enLinea = false). Sirve para mantener actualizado al cliente
    void notificarCambioEstadoAmigo(String nombreAmigo, boolean enLinea) throws RemoteException;

    //El servidor avisa de que el usuario indicado tiene una solicitud de amistad pendiente dirigida a este cliente.
    void actualizarSolicitudesPendientes(String nombreEmisor) throws RemoteException;

    //Metodo para que el servidor compruebe si el cliente sigue vivo y así mantener consistencia en la base de datos si este se cae.   void comprobarVivo() throws RemoteException;
    void comprobarVivo() throws RemoteException;

    //MÉTODOS P2P INVOCADOS POR OTROS CLIENTES

    //Otro cliente (amigo en línea) envía un mensaje directamente a este cliente.
    void recibirMensaje(String emisor, String mensaje) throws RemoteException;

    //Un amigo que se acaba de reconectar pide el historial que este cliente conserva con él.
    List<String> solicitarHistorial(String solicitante) throws RemoteException;

}
