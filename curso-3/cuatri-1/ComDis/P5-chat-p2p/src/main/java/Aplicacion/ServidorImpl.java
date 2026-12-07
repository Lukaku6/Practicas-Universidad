package Aplicacion;

import BD.FachadaBD;

import java.rmi.AlreadyBoundException;
import java.rmi.RemoteException;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.rmi.server.UnicastRemoteObject;
import java.util.List;
import java.util.Map;
import java.util.UUID;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;

public class ServidorImpl extends UnicastRemoteObject implements Servidor {
    private FachadaBD fBD;
    private static final String nombreArchivoBD = "servidor.db";
    private final int port = 1099;
    // token -> nombreUsuario
    private ConcurrentHashMap<String, String> sesiones; //token, nombre
    // nombreUsuario -> callback (para notificaciones)
    private ConcurrentHashMap<String, Cliente> callbacks;

    // Hilo que periódicamente comprueba si los clientes siguen vivos
    private final ScheduledExecutorService comprobadorCallbacks =
            Executors.newSingleThreadScheduledExecutor(r -> {
                Thread t = new Thread(r, "comprobador-callbacks");
                t.setDaemon(true);
                return t;
            });

    //constructor que recibe el nombre del archivo de la BD e inicializa la maquina servidor instanciando los objetos de sus atributos
    public ServidorImpl(String nombreArchivoBD) throws RemoteException {
        super();//pq esta clase extiende a unicastRemoteObject
        try {
           iniciarServidor(); //publicamos Objeto en Registry
           this.fBD = new FachadaBD(nombreArchivoBD);
           fBD.resetearEstadoEnLinea();
           sesiones = new ConcurrentHashMap<>();
           callbacks = new ConcurrentHashMap<>();
           comprobadorCallbacks.scheduleAtFixedRate(this::comprobarClientesActivos, 15, 15, TimeUnit.SECONDS);
           registrarShutdownHook();
        } catch (Exception e) {
           System.err.println("Error al iniciar el servidor: " + e.getMessage());
       }
    }


    //punto de arranque de la maquina servidor. Tras haber ejecutado el constructor, mantenemos el hilo principal del programa vivo con un bucle.
    //
    // JavaRMI será el encargado de crear hilos para atender invocaciones a métodos remotos
    public static void main(String[] args) {
        try {
            ServidorImpl servidor = new ServidorImpl(nombreArchivoBD);
            System.out.println("Servidor listo y esperando conexiones de clientes...");
            while(true) {
                // Mantener el servidor en ejecución
            }
        } catch (RemoteException e) {
            System.err.println("Error fatal al arrancar el servidor RMI: " + e.getMessage());
            e.printStackTrace();
        }
    }

    //publicacion en el Registry
    public void iniciarServidor() throws RemoteException, AlreadyBoundException {
        Registry registry = LocateRegistry.createRegistry(port);
        registry.bind("Servidor", this);
        System.out.println("Servidor RMI iniciado en el puerto " + port);
    }


    //obligamos al cliente a que use su token ÚNICO y PRIVADO para poder realizar cualquier operación de ese tipo. De esta forma, Cliente1, como no puede conocer el token de Cliente2,
    // no puede realizar acciones en su nombre.
    //Partiendo de esto, esta función lo que hace es a partir del token, obtener el nombre de usuario correspondiente ya que esto lo gestionamos mediante HashMap.
    private String obtenerUsuarioPorToken(String token) throws RemoteException {
        String nombreUsuario = (token != null) ? sesiones.get(token) : null;
        if (nombreUsuario == null) {
            throw new RemoteException("Token inválido o sesión no iniciada.");
        }
        return nombreUsuario;
    }

    //delego en la fachada la accion de insertar un nuevo user en la BD
    public boolean registrar(String nombreUsuario, String contrasena) {
        fBD.registrarUsuario(nombreUsuario, contrasena);
        if (!fBD.loginUsuario(nombreUsuario, contrasena)) {
            System.out.println("No se ha podido registrar el usuario.");
            return false;
        }else {
        System.out.println("Usuario '" + nombreUsuario + "' registrado correctamente.");
        return true;
        }
    }

    //Funcion empleada en el login y logout para notificar a los amigos de un cambio de estado. Lo hace recorriendo la lista de amigos de un usuario del cual conocemos el nombre e invocamos a su función de
    //notificarCambioEstadoAmigo.
    private void notificarEstadoAmigos(String nombreUsuario, boolean enLinea) throws RemoteException {
        fBD.cambiarEstadoEnLinea(nombreUsuario, enLinea);
        List<String> amigosOnline = fBD.obtenerAmigosOnline(nombreUsuario);  // ← cambio pq antes recibia nombre de usuario en lugar de token
        for (String amigo : amigosOnline) {
            Cliente cbAmigo = callbacks.get(amigo);
            if (cbAmigo != null) {
                try {
                    cbAmigo.notificarCambioEstadoAmigo(nombreUsuario, enLinea);
                } catch (RemoteException e) {
                    System.err.println("No se pudo notificar a " + amigo);
                }
            }
        }
    }

    //Función empleada en el login (propio nombre del cliente que invoca la funcion) y en enviarSolicitudAmistad (con el nombre del receptor de la solicitud) para que dichos usuarios
    //reciban todas las solicitudes pendientes. Es decir, se delega en la fachada la obtencion de estas solicitudes consultando la BD pero tras obtenerlas, invocamos por cada notificación, la función
    // actualizarSolicitudesPendientes.

    //Usamos notificación como termino para solicitud de amistad. La conexion y desconexion no las llamamos notificacion

    private void notificarSolicitudesPendientes(String receptorId) throws RemoteException {
        List<String> solicitudesPendientes = fBD.obtenerSolicitudesPendientes(receptorId);  // ← cambiado
        for (String solicitud : solicitudesPendientes) {
            Cliente cbReceptor = callbacks.get(receptorId);
            if (cbReceptor != null) {
                try {
                    cbReceptor.actualizarSolicitudesPendientes(solicitud);
                } catch (RemoteException e) {
                    System.err.println("No se pudo notificar a " + receptorId);
                }
            }
        }
    }

    //Delegamos en la fachada la modificacion de la BD, generamos el token volatil unico y privado y registramos al usuario en el
    //hashmap de callbacks.
    //finalmente ejecuto las funciones que notifican a mis amigos de mi conexion y que me notifican a mi mismo de las solicitudes pendientes
    //recibidas durante mi ausencia
    public String login(String nombreUsuario, String contrasena, Cliente callback) throws RemoteException {

        if (!fBD.loginUsuario(nombreUsuario, contrasena)) {
            return null;
        }

        // Evita doble sesión simultánea
        if (sesiones.containsValue(nombreUsuario)) {
            return null;
        }

        String token = UUID.randomUUID().toString();
        sesiones.put(token, nombreUsuario);
        if (callback != null) {
            callbacks.put(nombreUsuario, callback);
        }

        notificarEstadoAmigos(nombreUsuario, true);
        notificarSolicitudesPendientes(nombreUsuario);
        return token;
    }

    //deshacemos el login, es decir, fin del token, fin de la entrada en los hashmaps del servidor y notificacion de desconexion a los amigos
    public void logout(String token) throws RemoteException {
        String nombreUsuario = sesiones.get(token);
        if (nombreUsuario == null) {
            return;
        }
        sesiones.remove(token);
        callbacks.remove(nombreUsuario);
        notificarEstadoAmigos(nombreUsuario, false);
    }

    //validamos tokens y delegamos en la fachada el cambio de la BD
    public boolean cambiarContrasena(String token, String contrasenaActual, String nuevaContrasena) throws RemoteException {
        String nombreUsuario = obtenerUsuarioPorToken(token);
        return fBD.cambiarContrasena(nombreUsuario, contrasenaActual, nuevaContrasena);
    }

    //validamos token y delegamos en la fachada la consulta a la BD
    public List<String> buscarUsuarios(String token,String patronNombre) throws RemoteException {
        obtenerUsuarioPorToken(token);
        return fBD.buscarUsuariosPorNombre(patronNombre);
    }

    //validamos token y delegamos la modificacion de la BD a la fachada. Finalmente notifico el cambio al afectado
    public void enviarSolicitudAmistad(String token, String receptorId) throws RemoteException {
        String emisorId = obtenerUsuarioPorToken(token);
        fBD.enviarSolicitudAmistad(emisorId, receptorId);
        notificarSolicitudesPendientes(receptorId);
    }

    //Delego en la fachada la modificacion de la BD y notifico al que me envió la solicitud de que ahora soy su amigo y por ende, estoy conectado
    public void aceptarSolicitudAmistad(String token, String emisorId) throws RemoteException {
        String receptorId = obtenerUsuarioPorToken(token);
        fBD.aceptarSolicitudAmistad(emisorId, receptorId);
        Cliente cbEmisor = callbacks.get(emisorId); //para avisar al nuevo amigo de que le hemos aceptado la solicitud
        if (cbEmisor != null) {
            try {
                cbEmisor.notificarCambioEstadoAmigo(receptorId, true);
            } catch (RemoteException e) {
                System.err.println("No se pudo notificar a " + emisorId);
            }
        }
    }

    //delego en la fachada la modificacion de la BD
    public void rechazarSolicitudAmistad(String token, String emisorId) throws RemoteException {
        String receptorId = obtenerUsuarioPorToken(token); //es el propio receptor el que manda su token para aceptar o rechazar
        fBD.rechazarSolicitudAmistad(emisorId, receptorId);
    }

    //delego en la fachada la consulta a la BD
    public List<String> obtenerSolicitudesPendientes(String token) throws RemoteException {
        String receptorId = obtenerUsuarioPorToken(token);
        return fBD.obtenerSolicitudesPendientes(receptorId);
    }

    //delego en la fachada la consulta en la BD
    public List<String> actualizarAmigosOnline(String token) throws RemoteException {
        String nombreUsuario = obtenerUsuarioPorToken(token);
        return fBD.obtenerAmigosOnline(nombreUsuario);
    }

    //devuelvo al cliente la referencia de su amigo, que tengo guardada en mi hashmap, pero antes tengo que obtener la lista de usuarios del
    //que solicita la referencia para validar que realmente sea su amigo la persona de la que quiere la referencia
    public Cliente obtenerReferenciaAmigo(String token, String nombreAmigo) throws RemoteException {
        String nombreUsuario = obtenerUsuarioPorToken(token);
        // Solo se entrega la referencia si son amigos y el amigo está en línea
        for (String amigo : fBD.obtenerAmigosOnline(nombreUsuario)) {
            if (amigo.equalsIgnoreCase(nombreAmigo)) {
                return callbacks.get(amigo);
            }
        }
        return null;
    }

    //funcion del scheduler para conocer si algun cliente se ha caido sin hacer logout. Si no responde, significa que se ha caido
    //en ese caso, lo elimino de los haspmaps correspondientes y modifico la BD para ponerlo en inactivo.
    private void comprobarClientesActivos() {
        //System.out.println("[Comprobador] Revisando callbacks (" + callbacks.size() + ")...");
        for (Map.Entry<String, Cliente> entry : callbacks.entrySet()) {
            String usuario = entry.getKey();
            Cliente cb = entry.getValue();

            try {
                cb.comprobarVivo();
            } catch (RemoteException e) {
                System.out.println("Cliente sin respuesta, limpiando sesión de: " + usuario);
                callbacks.remove(usuario, cb);
                sesiones.entrySet().removeIf(s -> s.getValue().equals(usuario));
                fBD.cambiarEstadoEnLinea(usuario, false);
            }
        }
    }

    // Cierra el servidor y limpia los recursos
    private void registrarShutdownHook() {
        Runtime.getRuntime().addShutdownHook(new Thread(() -> {
            comprobadorCallbacks.shutdownNow();
            try {
                fBD.resetearEstadoEnLinea();
            } catch (Exception ignored) {
            }
        }, "cierre-servidor"));
    }
}
