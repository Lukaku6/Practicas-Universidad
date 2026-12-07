package GUI;

import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.control.ListCell;
import javafx.scene.control.ListView;
import javafx.scene.layout.HBox;
import javafx.scene.layout.Priority;
import javafx.scene.layout.Region;
import javafx.scene.layout.VBox;
import javafx.scene.text.Font;
import javafx.scene.text.FontWeight;
import javafx.stage.Stage;
import javafx.stage.Window;

import java.util.List;

/**
 * Muestra las notificaciones de conexión/desconexión de los amigos y
 * las solicitudes de amistad pendientes con sus botones Aceptar / Rechazar.
 */
public class VNotificaciones {

    private final FachadaUsuario fachada;
    private final Stage stage = new Stage();
    private final ListView<String> listaNotificaciones = new ListView<>();
    private final ListView<String> listaSolicitudes = new ListView<>();

    //Ventana de notificaciones de conexión/desconexión de los amigos y solicitudes de amistad pendientes.
    public VNotificaciones(FachadaUsuario fachada, Window propietario) {
        this.fachada = fachada;

        Label lblActividad = new Label("Actividad de tus amigos");
        lblActividad.setFont(Font.font("System", FontWeight.BOLD, 14));
        Label lblSolicitudes = new Label("Solicitudes de amistad");
        lblSolicitudes.setFont(Font.font("System", FontWeight.BOLD, 14));

        listaNotificaciones.setPlaceholder(new Label("Sin notificaciones"));
        listaSolicitudes.setPlaceholder(new Label("No tienes solicitudes pendientes"));
        listaSolicitudes.setCellFactory(lv -> new CeldaSolicitud());

        VBox raiz = new VBox(8, lblActividad, listaNotificaciones, lblSolicitudes, listaSolicitudes);
        VBox.setVgrow(listaNotificaciones, Priority.ALWAYS);
        VBox.setVgrow(listaSolicitudes, Priority.ALWAYS);
        raiz.setPadding(new Insets(15));

        stage.initOwner(propietario);
        stage.setTitle("Notificaciones - " + fachada.getNombreUsuario());
        stage.setScene(new Scene(raiz, 420, 480));
        refrescar();
    }

    public Stage getStage() {
        return stage;
    }

    public void mostrar() {
        stage.show();
        stage.toFront();
    }

    public void cerrar() {
        stage.close();
    }

    public void refrescar() {
        List<String> notificaciones = fachada.getNotificaciones();
        listaNotificaciones.getItems().setAll(notificaciones.reversed()); // más recientes arriba
        listaSolicitudes.getItems().setAll(fachada.getSolicitudesPendientes());
    }

    /** Celda con el nombre del solicitante y los botones Aceptar / Rechazar. */
    private class CeldaSolicitud extends ListCell<String> {
        private final Label lblNombre = new Label();
        private final Button btnAceptar = new Button("Aceptar");
        private final Button btnRechazar = new Button("Rechazar");
        private final HBox contenido;

        CeldaSolicitud() {
            Region hueco = new Region();
            HBox.setHgrow(hueco, Priority.ALWAYS);
            contenido = new HBox(8, lblNombre, hueco, btnAceptar, btnRechazar);
            contenido.setAlignment(Pos.CENTER_LEFT);
            btnAceptar.setOnAction(e -> fachada.aceptarSolicitudAmistad(getItem()));
            btnRechazar.setOnAction(e -> fachada.rechazarSolicitudAmistad(getItem()));
        }

        @Override
        protected void updateItem(String emisor, boolean vacio) {
            super.updateItem(emisor, vacio);
            if (vacio || emisor == null) {
                setGraphic(null);
            } else {
                lblNombre.setText(emisor);
                setGraphic(contenido);
            }
            setText(null);
        }
    }
}
