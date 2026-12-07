package GUI;

import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.control.ListView;
import javafx.scene.control.TextField;
import javafx.scene.control.TextFormatter;
import javafx.scene.layout.HBox;
import javafx.scene.layout.Priority;
import javafx.scene.layout.VBox;
import javafx.stage.Stage;
import javafx.stage.Window;

import java.util.List;

/**
 * Búsqueda de usuarios por nombre (LIKE enimport javafx.geometry.Insets;
 * import javafx.geometry.Pos;
 * import javafx.scene.Scene;
 * import javafx.scene.control.Button;
 * import javafx.scene.control.Label;
 * import javafx.scene.control.ListView;
 * import javafx.scene.control.TextField;
 * import javafx.scene.control.TextFormatter;
 * import javafx.scene.layout.HBox;
 * import javafx.scene.layout.Priority;
 * import javafx.scene.layout.VBox;
 * import javafx.stage.Stage;
 * import javafx.stage.Window; el servidor) y envío de solicitudes de amistad.
 * Al cerrarse, la fachada vuelve a mostrar VAmigos.
 */
public class VBusqueda {

    private static final int MIN_LONGITUD = 4; // longitud > 4
    private static final int MAX_LONGITUD = 20;

    private final FachadaUsuario fachada;
    private final Stage stage = new Stage();
    private final TextField txtPatron = new TextField();
    private final ListView<String> listaResultados = new ListView<>();
    private final Label lblEstado = new Label();

    //Ventana de búsqueda de usuarios por nombre y envío de solicitudes de amistad.
    //Se obtiene la lista de resultados del servidor y se muestra en listaResultados.
    public VBusqueda(FachadaUsuario fachada, Window propietario) {
        this.fachada = fachada;

        txtPatron.setPromptText("Nombre de usuario (mín. " + MIN_LONGITUD + " caracteres)");
        // Limita la longitud de lo que se puede escribir
        txtPatron.setTextFormatter(new TextFormatter<String>(cambio ->
                cambio.getControlNewText().length() <= MAX_LONGITUD ? cambio : null));
        txtPatron.setOnAction(e -> buscar());

        Button btnBuscar = new Button("Buscar");
        btnBuscar.disableProperty().bind(txtPatron.textProperty().length().lessThan(MIN_LONGITUD));
        btnBuscar.setOnAction(e -> buscar());

        HBox.setHgrow(txtPatron, Priority.ALWAYS);
        HBox barraBusqueda = new HBox(5, txtPatron, btnBuscar);

        Button btnSolicitar = new Button("Enviar solicitud de amistad");
        btnSolicitar.disableProperty().bind(listaResultados.getSelectionModel().selectedItemProperty().isNull());
        btnSolicitar.setOnAction(e -> enviarSolicitud());

        Button btnVolver = new Button("Volver");
        btnVolver.setOnAction(e -> cerrar());

        HBox barraAcciones = new HBox(10, btnSolicitar, btnVolver);
        barraAcciones.setAlignment(Pos.CENTER_RIGHT);

        lblEstado.setWrapText(true);

        VBox raiz = new VBox(10, barraBusqueda, listaResultados, lblEstado, barraAcciones);
        VBox.setVgrow(listaResultados, Priority.ALWAYS);
        raiz.setPadding(new Insets(15));

        stage.initOwner(propietario);
        stage.setTitle("Buscar amigos nuevos");
        stage.setScene(new Scene(raiz, 380, 400));
    }

    public Stage getStage() {
        return stage;
    }

    public void mostrar() {
        stage.show();
        stage.toFront();
        txtPatron.requestFocus();
    }

    public void cerrar() {
        stage.close();
    }

    private void buscar() {
        String patron = txtPatron.getText().trim();
        if (patron.length() < MIN_LONGITUD) {
            lblEstado.setText("Escribe al menos " + MIN_LONGITUD + " caracteres.");
            return;
        }
        List<String> resultados = fachada.buscarUsuarios(patron);
        listaResultados.getItems().setAll(resultados);
        lblEstado.setText(resultados.isEmpty()
                ? "No se ha encontrado ningún usuario."
                : resultados.size() + " usuario(s) encontrado(s). Selecciona uno para enviarle solicitud.");
    }

    private void enviarSolicitud() {
        String receptor = listaResultados.getSelectionModel().getSelectedItem();
        if (receptor != null && fachada.enviarSolicitudAmistad(receptor)) {
            lblEstado.setText("Solicitud de amistad enviada a " + receptor + ".");
        }
    }
}
