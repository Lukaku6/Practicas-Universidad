package Aplicacion;

import GUI.FachadaUsuario;

import java.rmi.NoSuchObjectException;
import java.rmi.NotBoundException;
import java.rmi.RemoteException;
import java.rmi.registry.LocateRegistry;
import java.rmi.registry.Registry;
import java.rmi.server.UnicastRemoteObject;
import java.time.LocalTime;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.concurrent.ConcurrentSkipListMap;
import java.util.concurrent.ConcurrentSkipListSet;
import java.util.concurrent.CopyOnWriteArrayList;


public class ClienteImpl extends UnicastRemoteObject implements Cliente {
    //Constantes para la conexión con el servidor RMI
    private static final int PUERTO_SERVIDOR = 1099;
    private static final String NOMBRE_SERVIDOR = "Servidor";
    private static final DateTimeFormatter FORMATO_HORA = DateTimeFormatter.ofPattern("HH:mm:ss"); //para poder poner la hora cuando hay notificaciones

    //Referencias a los objetos de los cuales invocaremos múltiples veces sus funciones.
    private final Servidor servidor;
    private final FachadaUsuario fachada;

    //Token de sesión para identificar la sesión del usuario en el servidor de forma segura.
    //Los nombres de usuario no distinguen mayúsculas (COLLATE NOCASE en la BD)
    private final Set<String> amigosOnline = new ConcurrentSkipListSet<>(String.CASE_INSENSITIVE_ORDER);
    private volatile String token;
    private volatile String nombreUsuario;

    //nombre -> referencia del cliente remoto
    private final Map<String, Cliente> referenciasAmigos = new ConcurrentSkipListMap<>(String.CASE_INSENSITIVE_ORDER);
    private final Set<String> solicitudesPendientes = new ConcurrentSkipListSet<>(String.CASE_INSENSITIVE_ORDER);
    private final List<String> notificaciones = new CopyOnWriteArrayList<>();
    //nombre del amigo -> chat con ese amigo
    private final Map<String, List<String>> chats = new ConcurrentSkipListMap<>(String.CASE_INSENSITIVE_ORDER);

    /*
    * amigosOnline: set pq no puede tener valores repetidos. Concurrent pq necesita ser segura para hilos.
    * A mayores, mantiene los elementos en orden alfabetico directamente. Con el Case, si intentamos meter juan pero ya hay Juan, no permite añadirlo.
    * Al definirlo asi, lo manipulamos como un Set pero en memoria se comporta de la forma que acabamos de explicar
    *
    * referenciasAmigos: exactamente lo mismo que antes pero con un map
    *
    * solicitudesPendientes: lo mismo
    *
    * notificaciones:Es una variante especial de lista diseñada para entornos multihilo (Thread-Safe). Cada vez que agregas, modificas o eliminas una notificación, con
    * las operaciones de la propia lista, esta crea internamente una copia nueva de todo el arreglo con el cambio aplicado (consume btt memoria y cpu pero funciona bn para
    * este programa)
    *
    * chats es lo mismo pero con cadenas, siguiendo esta forma: Es un mapa del tipo nombre del amigo → lista de mensajes de la conversación con ese amigo.
    * Por ejemplo, si eres lukas:

    *"imanol" → ["[imanol]: hola", "[lukas]: qué tal", "[imanol]: bien"]
    *"ana"    → ["[lukas]: oye ana"]
    */

    public ClienteImpl(String hostServidor) throws RemoteException, NotBoundException {
        super();
        //Conexión con el servidor RMI en el puerto 1099 en el host del servidor
        Registry registry = LocateRegistry.getRegistry(hostServidor, PUERTO_SERVIDOR);
        //Obtención de la referencia remota al objeto Servidor
        this.servidor = (Servidor) registry.lookup(NOMBRE_SERVIDOR);
        this.fachada = new FachadaUsuario(this);
    }

    // Argumento opcional: host del servidor (por defecto localhost)
    public static void main(String[] args) {
        String hostServidor = args.length > 0 ? args[0] : "localhost";
        try {
            ClienteImpl cliente = new ClienteImpl(hostServidor);
            cliente.fachada.iniciarGUI();
        } catch (RemoteException | NotBoundException e) {
            System.err.println("No se pudo conectar con el servidor en '" + hostServidor + "': " + e.getMessage());
            System.exit(1);
        }
    }

    //IMPLEMENTACIÓN DE LOS MÉTODOS DE LA INTERFAZ REMOTA

    @Override
    //Callback invocado por el servidor cuando un amigo se conecta o desconecta. Sirve para mantener actualizada la lista de amigos en línea.
    public void notificarCambioEstadoAmigo(String nombreAmigo, boolean enLinea) throws RemoteException {
        if (enLinea) {
            amigosOnline.add(nombreAmigo);
        } else {
            amigosOnline.remove(nombreAmigo);
            referenciasAmigos.remove(nombreAmigo); //para evitar poder invocar métodos a ese amigo que ahora está desconectado
        }
        anadirNotificacion(nombreAmigo + (enLinea ? " se ha conectado." : " se ha desconectado."));
        fachada.notificarCambioEstadoAmigo(nombreAmigo, enLinea);
        //refrescar ventanas para que se cargue la nueva información en las ventanas y así la información grafica de
        //amigos en linea se corresponda con la informacion que tiene el propio cliente localmente.
    }

    @Override
    public void actualizarSolicitudesPendientes(String nombreEmisor) throws RemoteException { //esta funcion se ejecuta una vez por cada iteracion del bucle de la maquina servidor
        //Es decir, no recibo toda la lista de notificaciones de una sola vez, sino de uno en uno.
        if (solicitudesPendientes.add(nombreEmisor)) { //pq no hemos limitado que alguien que ya es amigo pueda mandarte otra solicitud.
            anadirNotificacion(nombreEmisor + " te ha enviado una solicitud de amistad.");
            fachada.actualizarSolicitudesPendientes(nombreEmisor);
        }
    }

    @Override
    //Callback invocado por otro cliente P2P cuando nos envía un mensaje.
    public void recibirMensaje(String emisor, String mensaje) throws RemoteException {
        // Solo se aceptan mensajes de amigos que el servidor nos ha notificado como en línea
        if (emisor == null || mensaje == null || !amigosOnline.contains(emisor)) {
            throw new RemoteException("Mensaje rechazado: '" + emisor + "' no es un amigo en línea.");
        }
        // Se añade al historial y se notifica a la fachada para que actualice la ventana de chat
        historial(emisor).add(mensaje);
        fachada.recibirMensaje(emisor, mensaje);
    }

    @Override
    //Invocado por un amigo que se acaba de reconectar para recuperar el historial que este cliente conserva con él.
    public List<String> solicitarHistorial(String solicitante) throws RemoteException {
        // Solo se entrega el historial a amigos que el servidor nos ha notificado como en línea
        if (solicitante == null || !amigosOnline.contains(solicitante)) {
            throw new RemoteException("Petición rechazada: '" + solicitante + "' no es un amigo en línea.");
        }
        // Se usa get (y no historial()) para no crear chats vacíos por una simple consulta
        List<String> chat = chats.get(solicitante);
        return chat == null ? new ArrayList<>() : new ArrayList<>(chat); // copia serializable
    }

    @Override
    //Callback invocado por el servidor para comprobar si el cliente sigue vivo
    public void comprobarVivo() throws RemoteException {
        // Vacío a propósito: solo sirve para comprobar que RMI responde
    }

    //OPERACIONES CONTRA EL SERVIDOR (las pide la fachada)

    //Metodo para iniciar sesión en el servidor. Devuelve true si se ha iniciado sesión correctamente, false si el nombre o la contraseña son incorrectos.
    public boolean iniciarSesion(String nombre, String contrasena) throws RemoteException {
        //Se limpia el estado local del cliente antes de iniciar sesión, para evitar que queden datos de una sesión anterior
        limpiarEstado();

        //Se pide al servidor que inicie sesión y se obtiene un token de sesión si es correcto. Si no, se devuelve false.
        nombreUsuario = nombre;
        String nuevoToken = servidor.login(nombre, contrasena, this);
        if (nuevoToken == null) {
            nombreUsuario = null;
            return false;
        }
        token = nuevoToken;

        //Se actualizan las listas de amigos en línea y solicitudes pendientes desde el servidor
        for (String amigo : servidor.actualizarAmigosOnline(token)) {
            amigosOnline.add(amigo);
        }
        for (String solicitud : servidor.obtenerSolicitudesPendientes(token)) {
            solicitudesPendientes.add(solicitud);
        }

        //Se recupera el historial de chat que conservan los amigos en línea
        recuperarHistoriales();
        return true;
    }

    //Metodo para pedir a cada amigo en línea el historial que conserva con este cliente.
    //Los mensajes ya incluyen el autor ("[nombre]: texto"), así que se guardan tal cual.
    private void recuperarHistoriales() {
        for (String amigo : amigosOnline) {
            try {
                List<String> recibido = obtenerReferenciaAmigo(amigo).solicitarHistorial(nombreUsuario);
                if (!recibido.isEmpty()) {
                    historial(amigo).addAll(recibido);
                    anadirNotificacion("Historial con " + amigo + " recuperado (" + recibido.size() + " mensajes).");
                }
            } catch (RemoteException e) {
                // Si un amigo no responde, se sigue con los demás
                referenciasAmigos.remove(amigo);
            }
        }
    }

    //Metodo para registrarse en el servidor.
    public boolean registrarse(String nombre, String contrasena) throws RemoteException {
        //Si el registro es correcto, se inicia sesión automáticamente. Si no, se devuelve false.
        if (!servidor.registrar(nombre, contrasena)) {
            return false;
        }
        return iniciarSesion(nombre, contrasena);
    }

    //Metodo para cerrar sesión en el servidor. Se limpia el estado local del cliente y se notifica al servidor que cierre la sesión.
    public void cerrarSesion() throws RemoteException {
        String tokenActual = token;
        token = null;
        try {
            if (tokenActual != null) {
                servidor.logout(tokenActual);
            }
        } finally {
            limpiarEstado();
            nombreUsuario = null;
        }
    }



    //Metodo para finalizar la ejecución del cliente. Cierra la sesión y libera los recursos.
    public void finalizar() {
        try {
            cerrarSesion();
        } catch (RemoteException e) {
            System.err.println("No se pudo cerrar la sesión en el servidor: " + e.getMessage());
        }
        try {
            UnicastRemoteObject.unexportObject(this, true);
        } catch (NoSuchObjectException ignored) {
        }
    }

    //Metodo para cambiar la contraseña del usuario.
    public boolean cambiarContrasena(String contrasenaActual, String nuevaContrasena) throws RemoteException {
        return servidor.cambiarContrasena(token, contrasenaActual, nuevaContrasena);
    }

    //Metodo para buscar usuarios en el servidor que coincidan con un patrón.
    public List<String> buscarUsuarios(String patron) throws RemoteException {
        List<String> resultado = new ArrayList<>();
        for (String usuario : servidor.buscarUsuarios(token, patron)) {
            if (!usuario.equalsIgnoreCase(nombreUsuario)) {
                resultado.add(usuario);
            }
        }
        //Lista de nombres de usuario que coinciden, excluyendo el propio usuario.
        return resultado;
    }

    //Metodo para enviar una solicitud de amistad a otro usuario.
    public void enviarSolicitudAmistad(String nombreReceptor) throws RemoteException {
        servidor.enviarSolicitudAmistad(token, nombreReceptor);
    }

    //Metodo para aceptar una solicitud de amistad de otro usuario.
    public void aceptarSolicitudAmistad(String nombreEmisor) throws RemoteException {
        servidor.aceptarSolicitudAmistad(token, nombreEmisor);
        solicitudesPendientes.remove(nombreEmisor);
        // Hay un amigo nuevo: se actualiza la "foto fija" de amigos en línea
        actualizarAmigosOnline();
    }

    //Metodo para rechazar una solicitud de amistad de otro usuario.
    public void rechazarSolicitudAmistad(String nombreEmisor) throws RemoteException {
        servidor.rechazarSolicitudAmistad(token, nombreEmisor);
        solicitudesPendientes.remove(nombreEmisor);
    }

    //Metodo para actualizar la lista de amigos en línea desde el servidor.
    //Se mantiene la selección de amigos y se eliminan las referencias a amigos desconectados.
    public void actualizarAmigosOnline() throws RemoteException {
        List<String> nuevos = new ArrayList<>();
        for (String amigo : servidor.actualizarAmigosOnline(token)) {
            nuevos.add(amigo);
        }

        //OJO:
        amigosOnline.retainAll(nuevos); //Compara tu conjunto amigosOnline con nuevos y borra automáticamente cualquier nombre que ya no esté en la lista recibida del servidor
        amigosOnline.addAll(nuevos); //Inserta en amigosOnline todos los nombres de nuevos los amigos que ya estaban conectados se ignoran (no se duplican)
        referenciasAmigos.keySet().retainAll(amigosOnline); //Eliminas del mapa las instancias de Cliente de aquellos amigos que se acaban de desconectar, pero conservas intactas las referencias de los amigos que siguen conectados
    }

    //CHAT P2P

    //Metodo para enviar un mensaje a un amigo en línea.
    public String enviarMensaje(String amigo, String texto) throws RemoteException {
        //Se comprueba que el amigo está en línea antes de enviar el mensaje. Si no, se lanza una excepción.
        if (!amigosOnline.contains(amigo)) {
            throw new RemoteException(amigo + " no está en línea.");
        }

        //Se envía el mensaje al amigo y se añade al historial local
        String mensaje = "[" + nombreUsuario + "]: " + texto;
        try {
            obtenerReferenciaAmigo(amigo).recibirMensaje(nombreUsuario, mensaje);
        } catch (RemoteException e) {
            // La referencia puede haber caducado (el amigo se cayó o reconectó)
            referenciasAmigos.remove(amigo);
            throw e;
        }
        historial(amigo).add(mensaje);
        return mensaje;
    }

    //Metodo para obtener la referencia remota de un amigo en línea.
    private Cliente obtenerReferenciaAmigo(String amigo) throws RemoteException {
        //Si la tiene el cliente en su mapa de referencias, la devuelve.
        Cliente referencia = referenciasAmigos.get(amigo);

        //Si no, la pide al servidor y la guarda en el mapa de referencias.
        if (referencia == null) {
            referencia = servidor.obtenerReferenciaAmigo(token, amigo);

            //Si el amigo no está en línea, lanza una excepción.
            if (referencia == null) {
                throw new RemoteException("El servidor no ha proporcionado la referencia de " + amigo + ".");
            }
            referenciasAmigos.put(amigo, referencia);
        }
        return referencia;
    }


    //CONSULTA DEL ESTADO LOCAL (para la fachada)

    public String getNombreUsuario() {
        return nombreUsuario;
    }

    public List<String> getAmigosOnline() {
        return new ArrayList<>(amigosOnline);
    }

    public List<String> getSolicitudesPendientes() {
        return new ArrayList<>(solicitudesPendientes);
    }

    public List<String> getNotificaciones() {
        return new ArrayList<>(notificaciones);
    }

    public List<String> getHistorialChat(String amigo) {
        return new ArrayList<>(historial(amigo));
    }

    // AUXILIARES

    //Metodo para obtener el historial de chat con un amigo. Si no existe, lo crea vacío.
    private List<String> historial(String amigo) {

        //OJO --> teniendo en cuenta que chats es un mapa del tipo nombre del amigo → lista de mensajes de la conversación con ese amigo. Por ejemplo, si eres lukas:
        //
        //"imanol" → ["[imanol]: hola", "[lukas]: qué tal", "[imanol]: bien"]
        //"ana"    → ["[lukas]: oye ana"]

        /*

        historial(amigo)

        Devuelve la lista de mensajes del chat con ese amigo, y si todavía no existe la crea vacía. Toddo eso esta en computeIfAbsent, que significa calcula si no esta:
        - Si el mapa ya tiene una lista para amigo, la devuelve tal cual.
        - Si no la tiene, ejecuta la lambda k -> new CopyOnWriteArrayList<>(), que crea una lista vacía. La guarda en el mapa con esa clave y la devuelve.

        */

        return chats.computeIfAbsent(amigo, k -> new CopyOnWriteArrayList<>());
    }

    //Metodo para añadir una notificación con la hora actual
    private void anadirNotificacion(String texto) {
        notificaciones.add(LocalTime.now().format(FORMATO_HORA) + " - " + texto);
    }

    //Metodo para limpiar el estado local del cliente.
    private void limpiarEstado() {
        amigosOnline.clear();
        referenciasAmigos.clear();
        solicitudesPendientes.clear();
        notificaciones.clear();
        chats.clear();
    }
}
