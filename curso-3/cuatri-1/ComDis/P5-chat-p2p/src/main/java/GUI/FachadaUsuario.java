package GUI;

import Aplicacion.ClienteImpl;
import javafx.application.Platform;
import javafx.scene.control.Alert;
import javafx.scene.control.ButtonType;

import java.rmi.RemoteException;
import java.util.List;
import java.util.Optional;

//Clase intermedia entre la GUI y el cliente RMI.
public class FachadaUsuario {
    //Cliente RMI que se comunica con el servidor y con otros clientes
    private final ClienteImpl cliente;

    //Ventanas de la GUI
    private VLogin vLogin;
    private VMain vMain;
    private VAmigos vAmigos;
    private VBusqueda vBusqueda;
    private VNotificaciones vNotificaciones;
    private VPassword vPassword;

    public FachadaUsuario(ClienteImpl cliente) {
        this.cliente = cliente;
    }

    public void iniciarGUI() {
        //como se inicia JavaFX. No hay mas
        Platform.startup(this::mostrarVLogin);
    }

    //LLAMADAS DESDE ClienteImpl (callbacks del servidor y mensajes P2P)

    //Metodo para refrescar las ventanas de la GUI cuando un amigo se conecta o desconecta.
    public void notificarCambioEstadoAmigo(String nombreAmigo, boolean enLinea) {
        Platform.runLater(() -> {
            if (vAmigos != null) vAmigos.refrescarAmigos();
            if (vNotificaciones != null) vNotificaciones.refrescar();
            if (vMain != null) vMain.refrescar();
        });
    }

    //Metodo para refrescar las ventanas de la GUI cuando aparece o desaparece una solicitud pendiente.
    public void actualizarSolicitudesPendientes(String nombreEmisor) {
        Platform.runLater(() -> {
            if (vNotificaciones != null) vNotificaciones.refrescar();
            if (vMain != null) vMain.refrescar();
        });
    }

    //Metodo para avisar a la GUI de que ha llegado un mensaje nuevo de un amigo.
    public void recibirMensaje(String emisor, String mensaje) {
        Platform.runLater(() -> {
            if (vAmigos != null) {
                vAmigos.mensajeRecibido(emisor);
            } else if (vMain != null) {
                vMain.avisarMensajeNuevo(emisor);
            }
        });
    }

    //NAVEGACIÓN ENTRE VENTANAS (siempre desde el hilo de JavaFX)

    public void mostrarVLogin() {
        if (vLogin == null) {
            vLogin = new VLogin(this);
        }
        vLogin.mostrar();
    }

    private void mostrarVMain() {
        vMain = new VMain(this);
        vMain.mostrar();
        if (vLogin != null) vLogin.ocultar();
    }

    public void abrirVAmigos() {
        if (vAmigos == null) {
            vAmigos = new VAmigos(this, vMain.getStage());
            vAmigos.getStage().setOnHidden(e -> {
                // Si se oculta para abrir la búsqueda, la ventana sigue viva
                if (vBusqueda == null) vAmigos = null;
            });
        }
        vAmigos.mostrar();
        vMain.limpiarAvisoMensajes();
    }

    public void abrirVBusqueda() {
        if (vBusqueda != null) {
            vBusqueda.mostrar();
            return;
        }
        vBusqueda = new VBusqueda(this, vMain.getStage());
        vBusqueda.getStage().setOnHidden(e -> {
            vBusqueda = null;
            // Al cerrar la búsqueda se vuelve a mostrar VAmigos
            if (vAmigos != null) vAmigos.mostrar();
        });
        vBusqueda.mostrar();
        if (vAmigos != null) vAmigos.ocultar();
    }

    public void abrirVNotificaciones() {
        if (vNotificaciones == null) {
            vNotificaciones = new VNotificaciones(this, vMain.getStage());
            vNotificaciones.getStage().setOnHidden(e -> vNotificaciones = null);
        }
        vNotificaciones.mostrar();
    }

    public void abrirVPassword() {
        if (vPassword == null) {
            vPassword = new VPassword(this, vMain.getStage());
            vPassword.getStage().setOnHidden(e -> vPassword = null);
        }
        vPassword.mostrar();
    }

    private void cerrarVentanasSesion() {
        // Se anulan primero los campos para que los onHidden no reabran ninguna ventana
        VBusqueda b = vBusqueda;
        VAmigos a = vAmigos;
        VNotificaciones n = vNotificaciones;
        VPassword p = vPassword;
        VMain m = vMain;
        vBusqueda = null;
        vAmigos = null;
        vNotificaciones = null;
        vPassword = null;
        vMain = null;
        if (b != null) b.cerrar();
        if (a != null) a.cerrar();
        if (n != null) n.cerrar();
        if (p != null) p.cerrar();
        if (m != null) m.cerrar();
    }

    //ACCIONES DEL USUARIO (desde las ventanas hacia ClienteImpl)

    //Metodo para que un cliente inicie sesión mediante la GUI
    public boolean iniciarSesion(String nombre, String contrasena) {
        try {
            if (cliente.iniciarSesion(nombre, contrasena)) {
                mostrarVMain();
                return true;
            }
        } catch (RemoteException e) {
            mostrarError("Error de conexión con el servidor:\n" + e.getMessage());
        }
        return false;
    }

    //Metodo para que un cliente se registre mediante la GUI
    public boolean registrarse(String nombre, String contrasena) {
        try {
            if (cliente.registrarse(nombre, contrasena)) {
                mostrarVMain();
                return true;
            }
        } catch (RemoteException e) {
            mostrarError("Error de conexión con el servidor:\n" + e.getMessage());
        }
        return false;
    }

    //Metodo para cerrar la sesión de un cliente
    public void cerrarSesion() {
        try {
            cliente.cerrarSesion();
        } catch (RemoteException e) {
            mostrarError("No se pudo cerrar la sesión en el servidor:\n" + e.getMessage());
        }
        mostrarVLogin();
        cerrarVentanasSesion();
    }

    //Cierra la sesión, deja de publicar el objeto remoto y termina la aplicación.
    public void salir() {
        if (cliente != null) cliente.finalizar();
        Platform.exit();
        System.exit(0);
    }

    //Metodo para cambiar la contraseña del usuario mediante la GUI.
    public boolean cambiarContrasena(String actual, String nueva) {
        try {
            return cliente.cambiarContrasena(actual, nueva);
        } catch (RemoteException e) {
            mostrarError("Error al cambiar la contraseña:\n" + e.getMessage());
            return false;
        }
    }

    //Metodo para buscar usuarios en el servidor mediante la GUI.
    public List<String> buscarUsuarios(String patron) {
        try {
            return cliente.buscarUsuarios(patron);
        } catch (RemoteException e) {
            mostrarError("Error al buscar usuarios:\n" + e.getMessage());
            return List.of();
        }
    }

    //Metodo para enviar una solicitud de amistad a otro usuario mediante la GUI.
    public boolean enviarSolicitudAmistad(String nombreReceptor) {
        try {
            cliente.enviarSolicitudAmistad(nombreReceptor);
            return true;
        } catch (RemoteException e) {
            mostrarError("Error al enviar la solicitud:\n" + e.getMessage());
            return false;
        }
    }

    //Metodo para aceptar una solicitud de amistad mediante la GUI.
    public void aceptarSolicitudAmistad(String nombreEmisor) {
        try {
            cliente.aceptarSolicitudAmistad(nombreEmisor);
        } catch (RemoteException e) {
            mostrarError("Error al aceptar la solicitud:\n" + e.getMessage());
        }
        refrescarTodo();
    }

    //Metodo para rechazar una solicitud de amistad mediante la GUI.
    public void rechazarSolicitudAmistad(String nombreEmisor) {
        try {
            cliente.rechazarSolicitudAmistad(nombreEmisor);
        } catch (RemoteException e) {
            mostrarError("Error al rechazar la solicitud:\n" + e.getMessage());
        }
        refrescarTodo();
    }

    //Metodo para enviar un mensaje a un amigo mediante la GUI. Devuelve true si se ha enviado correctamente, false si ha habido un error.
    public boolean enviarMensaje(String amigo, String texto) {
        try {
            cliente.enviarMensaje(amigo, texto);
            return true;
        } catch (RemoteException e) {
            mostrarError("No se pudo enviar el mensaje a " + amigo + ":\n" + e.getMessage());
            return false;
        }
    }

    //CONSULTAS DEL ESTADO LOCAL (para pintar las ventanas)

    public String getNombreUsuario() {
        return cliente.getNombreUsuario();
    }

    public List<String> getAmigosOnline() {
        return cliente.getAmigosOnline();
    }

    public List<String> getSolicitudesPendientes() {
        return cliente.getSolicitudesPendientes();
    }

    public List<String> getNotificaciones() {
        return cliente.getNotificaciones();
    }

    public List<String> getHistorialChat(String amigo) {
        return cliente.getHistorialChat(amigo);
    }

    //DIÁLOGOS COMUNES

    public void mostrarError(String mensaje) {
        mostrarAlerta(Alert.AlertType.ERROR, "Error", mensaje);
    }

    public void mostrarInfo(String mensaje) {
        mostrarAlerta(Alert.AlertType.INFORMATION, "Información", mensaje);
    }

    //Metodo para mostrar un cuadro de confirmación con un mensaje y devolver true si el usuario pulsa "Sí" y false si pulsa "No".
    public boolean confirmar(String mensaje) {
        Alert alerta = new Alert(Alert.AlertType.CONFIRMATION, mensaje, ButtonType.YES, ButtonType.NO);
        alerta.setTitle("Confirmación");
        alerta.setHeaderText(null);
        Optional<ButtonType> respuesta = alerta.showAndWait();
        return respuesta.isPresent() && respuesta.get() == ButtonType.YES;
    }

    //Metodo para mostrar un cuadro de alerta con un mensaje y un título. Se ejecuta en el hilo de JavaFX.
    private void mostrarAlerta(Alert.AlertType tipo, String titulo, String mensaje) {

        /* OJO:Solo el hilo de JavaFX puede crear o modificar ventanas. si otro hilo lo intenta, salta error. Esta parte del codigo se encarga de abrir ventanas emergentes de avisos
        esta gestion de alerta y errores es unicamente para que quede bonito cuando ocurre un RemoteException e. Por eso esta funcion y la de mostrarError se invocan en los catch
        la funcion mostrarError, de hecho, es usar esta pero cambiar el tipo de alarma. */
        Runnable r = () -> {
            Alert alerta = new Alert(tipo, mensaje, ButtonType.OK);
            alerta.setTitle(titulo);
            alerta.setHeaderText(null);
            alerta.showAndWait();
        };
        if (Platform.isFxApplicationThread()) r.run();
        else Platform.runLater(r);
    }

    //Metodo para refrescar todas las ventanas de la GUI cuando hay cambios.
    private void refrescarTodo() {
        if (vAmigos != null) vAmigos.refrescarAmigos();
        if (vNotificaciones != null) vNotificaciones.refrescar();
        if (vMain != null) vMain.refrescar();
    }
}
