package Aplicacion;

import java.rmi.Remote;
import java.rmi.RemoteException;
import java.util.List;

public interface Servidor extends Remote {
    // MÉTODOS SIN TOKEN

    //Funcion para modificar la BD insertando un usuario en la tabla de usuarios
    boolean registrar(String nombreUsuario, String contrasena) throws RemoteException;
    //Funcion para modificar la BD modificando la  linea de un usuario ya existente poniendo su estado enLinea = 1
    String login(String nombreUsuario, String contrasena, Cliente callback) throws RemoteException;

    // MÉTODOS CON TOKEN

    //Funcion para modificar la BD modificando la linea de un usuario ya existente poniendo su estado enLinea = 0
    void logout(String token) throws RemoteException;

    //Función para modificar la base de datos de un usuario en el campo contraseña
    boolean cambiarContrasena(String token, String contrasenaActual, String nuevaContrasena) throws RemoteException;

    //Función para realizar una consulta en la BD que devuelva aquellos usuarios que puedan ser potenciales amigos.
    List<String> buscarUsuarios(String token, String patronNombre) throws RemoteException;

    //Función que inserta en la BD una fila de solicitud pendiente entre emisor y receptor de dicha solicitud
    void enviarSolicitudAmistad(String token, String receptorId) throws RemoteException;

    //Función que modifica la linea de la BD para que una solicitud pendiente pase a ser una amistad
    void aceptarSolicitudAmistad(String token, String emisorId) throws RemoteException;

    //Funcion que elimina la linea de la BD de solicitud pendiente porque el receptor no está interesado en dicha amistad
    void rechazarSolicitudAmistad(String token, String emisorId) throws RemoteException;

    //Funcion que consulta y devuelve el conjunto de solicitudes pendientes que tiene el receptor (el propio cliente que invoca la funcion)
    List<String> obtenerSolicitudesPendientes(String token) throws RemoteException;

    //Función que consulta la base de datos para devolver la lista de amigos que tiene un cliente, y de entre esos amigos, los que cumplen la condicion enLinea=1
    List<String> actualizarAmigosOnline(String token) throws RemoteException;
    // Devuelve la referencia remota de un amigo en línea para poder chatear P2P con él
    Cliente obtenerReferenciaAmigo(String token, String nombreAmigo) throws RemoteException;
}