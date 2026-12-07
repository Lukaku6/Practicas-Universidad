package gui;

import aplicacion.FachadaAplicacion;

/**
 * Fachada de GUI que gestiona la presentación
 */
public class FachadaGui {
    private FachadaAplicacion fachadaAplicacion;
    private VAutenticacion vAutenticacion;
    private VMain vMain;

    public FachadaGui(FachadaAplicacion fachadaAplicacion) {
        this.fachadaAplicacion = fachadaAplicacion;
    }

    /**
     * Muestra la ventana de autenticación
     */
    public void mostrarAutenticacion() {
        vAutenticacion = new VAutenticacion(this);
        vAutenticacion.setVisible(true);
    }

    /**
     * Muestra la ventana principal
     */
    public void mostrarVentanaPrincipal() {
        if (vAutenticacion != null) {
            vAutenticacion.dispose();
        }
        vMain = new VMain(this);
        vMain.setVisible(true);
    }

    /**
     * Valida las credenciales del usuario
     */
    public boolean validarCredenciales(String correo, String contraseña) {
        return fachadaAplicacion.validarUsuario(correo, contraseña);
    }

    /**
     * Retorna la fachada de aplicación
     */
    public FachadaAplicacion getFachadaAplicacion() {
        return fachadaAplicacion;
    }

    /**
     * Muestra la ventana de gestión de soldados
     */
    public void mostrarVentanaSoldados() {
        VGestionMisiones vgm = new VGestionMisiones(fachadaAplicacion);
        vgm.setLocationRelativeTo(null);
        vgm.setVisible(true);
    }

    /**
     * Muestra la ventana de gestión de misiones
     */
    public void mostrarVentanaMisiones() {
        VCreacionMision vcm = new VCreacionMision(fachadaAplicacion);
        vcm.setLocationRelativeTo(null);
        vcm.setVisible(true);
    }

    /**
     * Muestra la ventana de gestión de informes
     */
    public void mostrarVentanaInformes() {
        VInformes vi = new VInformes(fachadaAplicacion);
        vi.setLocationRelativeTo(null);
        vi.setVisible(true);
    }

    /**
     * Muestra la ventana de gestión de médicos/soldados
     */
    public void mostrarVentanaMedicoSoldado() {
        VMedicoSoldado vms = new VMedicoSoldado(fachadaAplicacion);
        vms.setLocationRelativeTo(null);
        vms.setVisible(true);
    }

    /**
     * Muestra la ventana de gestión de cuarteles
     */
    public void mostrarVentanaCuarteles() {
        // TODO: Crear y mostrar ventana de cuarteles
    }

    /**
     * Muestra un mensaje de error
     */
    public void mostrarError(String mensaje) {
        javax.swing.JOptionPane.showMessageDialog(null, mensaje, "Error", javax.swing.JOptionPane.ERROR_MESSAGE);
    }

    /**
     * Muestra un mensaje de información
     */
    public void mostrarInformacion(String mensaje) {
        javax.swing.JOptionPane.showMessageDialog(null, mensaje, "Información", javax.swing.JOptionPane.INFORMATION_MESSAGE);
    }

    /**
     * Cierra la aplicación
     */
    public void cerrarAplicacion() {
        System.exit(0);
    }
}
