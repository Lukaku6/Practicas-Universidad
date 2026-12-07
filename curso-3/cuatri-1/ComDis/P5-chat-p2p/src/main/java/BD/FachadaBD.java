package BD;

import java.util.List;

public class FachadaBD {

    private final GestorBD gestorBD;
    private final UsuarioDAO usuarioDAO;
    private final AmistadDAO amistadDAO;

    /**
     * Constructor que inicializa el gestor de base de datos, crea las tablas/triggers
     * si no existen y prepara los DAOs internos.
     *
     * @param nombreArchivoBD Nombre o ruta del archivo SQLite (ej. "servidor.db")
     */

    //Todos los metodos son delegaciones pq una fachada lo que hace es unificar, no implementar


    public FachadaBD(String nombreArchivoBD) {
        this.gestorBD = new GestorBD(nombreArchivoBD);
        this.gestorBD.inicializarBD();
        this.usuarioDAO = new UsuarioDAO(gestorBD);
        this.amistadDAO = new AmistadDAO(gestorBD);
    }
    
    // =========================================================================
    // MÉTODOS DE usuario (usuarioDAO)
    // =========================================================================

    //todos los metodos son delegaciones en  UsuarioDAO

    public void registrarUsuario(String nombreUsuario, String contrasena) {
        usuarioDAO.registrar(nombreUsuario, contrasena);
    }

    public boolean loginUsuario(String nombreUsuario, String contrasena) {
        return usuarioDAO.login(nombreUsuario, contrasena);
    }

    public void cambiarEstadoEnLinea(String nombreUsuario, boolean enLinea) {
        usuarioDAO.cambiarEstadoEnLinea(nombreUsuario, enLinea);
    }

    public boolean cambiarContrasena(String nombreUsuario, String contrasenaActual, String nuevaContrasena) {
        return usuarioDAO.cambiarContrasena(nombreUsuario, contrasenaActual, nuevaContrasena);
    }

    public List<String> buscarUsuariosPorNombre(String patronNombre) {
        return usuarioDAO.obtenerUsuariosPorNombre(patronNombre);
    }

    public void resetearEstadoEnLinea() {
        usuarioDAO.resetearEstadosEnLinea();
    }

    // =========================================================================
    // MÉTODOS DE AMISTAD (AmistadDAO)
    // =========================================================================

    //todos los metodos son delegaciones en AmistadDAO

    public void enviarSolicitudAmistad(String emisorId, String receptorId) {
        amistadDAO.enviarSolicitud(emisorId, receptorId);
    }

    public void aceptarSolicitudAmistad(String emisorId, String receptorId) {
        amistadDAO.aceptarSolicitud(emisorId, receptorId);
    }

    public void rechazarSolicitudAmistad(String emisorId, String receptorId) {
        amistadDAO.rechazarSolicitud(emisorId, receptorId);
    }

    public List<String> obtenerSolicitudesPendientes(String receptorId) {
        return amistadDAO.mostrarSolicitudesPendientes(receptorId);
    }

    public List<String> obtenerAmigosOnline(String nombreUsuario) {
        return amistadDAO.obtenerListaAmigosOnline(nombreUsuario);
    }
}