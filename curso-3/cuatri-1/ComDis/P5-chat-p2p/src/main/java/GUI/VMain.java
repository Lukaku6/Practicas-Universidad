package GUI;

import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.layout.VBox;
import javafx.scene.text.Font;
import javafx.scene.text.FontWeight;
import javafx.stage.Stage;

/**
 * Ventana principal tras iniciar sesión. Desde aquí se abren
 * VAmigos, VNotificaciones y VPassword.
 */
public class VMain {

    private final FachadaUsuario fachada;
    private final Stage stage = new Stage();
    private final Button btnAmigos = new Button();
    private final Button btnNotificaciones = new Button();
    private final Label lblAviso = new Label();

    //Ventana principal tras iniciar sesión. Desde aquí se abren VAmigos, VNotificaciones y VPassword.
    public VMain(FachadaUsuario fachada) {
        this.fachada = fachada;

        Label bienvenida = new Label("Hola, " + fachada.getNombreUsuario());
        bienvenida.setFont(Font.font("System", FontWeight.BOLD, 20));

        Button btnPassword = new Button("Cambiar contraseña");
        Button btnLogout = new Button("Cerrar sesión");

        for (Button b : new Button[]{btnAmigos, btnNotificaciones, btnPassword, btnLogout}) {
            b.setMaxWidth(Double.MAX_VALUE);
        }

        btnAmigos.setOnAction(e -> fachada.abrirVAmigos());
        btnNotificaciones.setOnAction(e -> fachada.abrirVNotificaciones());
        btnPassword.setOnAction(e -> fachada.abrirVPassword());
        btnLogout.setOnAction(e -> fachada.cerrarSesion());

        lblAviso.setStyle("-fx-text-fill: #2471a3;");
        lblAviso.setWrapText(true);

        VBox raiz = new VBox(12, bienvenida, btnAmigos, btnNotificaciones, btnPassword, btnLogout, lblAviso);
        raiz.setAlignment(Pos.TOP_CENTER);
        raiz.setPadding(new Insets(25));

        stage.setTitle("Chat P2P - " + fachada.getNombreUsuario());
        stage.setScene(new Scene(raiz, 320, 300));
        stage.setOnCloseRequest(e -> fachada.salir());
        refrescar();
    }

    public Stage getStage() {
        return stage;
    }

    public void mostrar() {
        stage.show();
    }

    public void cerrar() {
        stage.close();
    }

    /** Actualiza los contadores de amigos en línea y de solicitudes pendientes. */
    public void refrescar() {
        btnAmigos.setText("Amigos en línea (" + fachada.getAmigosOnline().size() + ")");
        int solicitudes = fachada.getSolicitudesPendientes().size();
        btnNotificaciones.setText("Notificaciones" + (solicitudes > 0 ? " (" + solicitudes + " solicitudes)" : ""));
    }

    public void avisarMensajeNuevo(String emisor) {
        lblAviso.setText("Tienes mensajes nuevos de " + emisor + ".");
    }

    public void limpiarAvisoMensajes() {
        lblAviso.setText("");
    }
}
