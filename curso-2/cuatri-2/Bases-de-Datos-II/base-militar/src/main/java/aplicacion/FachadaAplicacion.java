package aplicacion;

import baseDatos.FachadaBaseDatos;
import baseDatos.UsuarioAutenticado;
import gui.FachadaGui;
import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.SQLException;

/**
 * Fachada de aplicación que orquesta la lógica de negocio
 */
public class FachadaAplicacion {
    private FachadaGui fgui;
    private FachadaBaseDatos fbd;
    private UsuarioAutenticado usuarioActual;
    private GestionSoldadoMision gestionSoldadoMision;
    private GestionMedicoSoldado gestionMedicoSoldado;
    private GestionInformeMision gestionInformeMision;


    public FachadaAplicacion() {
        // IMPORTANTE: Inicializar GUI primero para poder mostrar errores si la DB falla
        this.fgui = new FachadaGui(this);
        this.fbd = new FachadaBaseDatos(this);
        this.gestionSoldadoMision  = new GestionSoldadoMision(this.fbd);
        this.gestionMedicoSoldado  = new GestionMedicoSoldado(this.fbd);
        this.gestionInformeMision  = new GestionInformeMision(this.fbd);
    }

    public void muestraExcepcion(String mensaje) {
        fgui.mostrarError(mensaje);
    }

    public void mostrarInformacion(String mensaje) {
        fgui.mostrarInformacion(mensaje);
    }
    /**
     * Obtiene la conexión a la base de datos
     */


    public static void main(String args[]) {
        FachadaAplicacion fa = new FachadaAplicacion();
        fa.iniciaInterfazUsuario();
    }

    /**
     * Inicia la interfaz de usuario mostrando la ventana de autenticación
     */
    public void iniciaInterfazUsuario() {
        fgui.mostrarAutenticacion();
    }

    /**
     * Valida las credenciales del usuario
     * 
     * @param correo El correo del usuario
     * @param contraseña La contraseña del usuario
     * @return true si las credenciales son válidas, false en caso contrario
     */
    public boolean validarUsuario(String correo, String contraseña) {
        UsuarioAutenticado usuario = fbd.getDAOAutenticacion().validar(correo, contraseña);
        
        if (usuario != null) {
            this.usuarioActual = usuario;
            return true;
        }
        
        return false;
    }

    /**
     * Obtiene el usuario actualmente autenticado
     */
    public UsuarioAutenticado getUsuarioActual() {
        return usuarioActual;
    }

    /**
     * Cierra la sesión del usuario actual
     */
    public void cerrarSesion() {
        this.usuarioActual = null;
    }

    /**
     * Retorna la fachada de GUI
     */
    public FachadaGui getFachadaGui() {
        return fgui;
    }

    /**
     * Retorna la fachada de base de datos
     */
    public FachadaBaseDatos getFachadaBaseDatos() {
        return fbd;
    }
    // El método que se usa como puente para la GUI
    public GestionSoldadoMision getGestionSoldadoMision() {
        return this.gestionSoldadoMision;
    }

    public GestionMedicoSoldado getGestionMedicoSoldado() {
        return this.gestionMedicoSoldado;
    }

    public GestionInformeMision getGestionInformeMision() {
        return this.gestionInformeMision;
    }

    /**
     * Busca trabajadores por ID y/o nombre (Soldados, Médicos, Mecánicos, Cocineros).
     * Realiza la búsqueda a nivel SQL para eficiencia.
     * 
     * @param id ID a buscar (puede ser null)
     * @param nombre Nombre a buscar (puede ser null)
     * @return Lista de TrabajadorBusqueda encontrados
     */
    public java.util.List<TrabajadorBusqueda> buscarTrabajadores(Integer id, String nombre) {
        try {
            return fbd.getDAOBusquedaTrabajadores().buscarTrabajadores(id, nombre);
        } catch (java.sql.SQLException e) {
            muestraExcepcion("Error al buscar trabajadores: " + e.getMessage());
            return new java.util.ArrayList<>();
        }
    }
}
