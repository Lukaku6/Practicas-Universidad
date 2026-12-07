package GUI;

import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.control.ListCell;
import javafx.scene.control.ListView;
import javafx.scene.control.TextArea;
import javafx.scene.control.TextField;
import javafx.scene.layout.BorderPane;
import javafx.scene.layout.HBox;
import javafx.scene.layout.Priority;
import javafx.scene.layout.VBox;
import javafx.stage.Stage;
import javafx.stage.Window;

import java.util.List;
import java.util.Set;
import java.util.TreeSet;

/**
 * Lista de amigos en línea (izquierda) y chat P2P con el amigo seleccionado (derecha).
 * Arriba, el botón para buscar amigos nuevos (abre VBusqueda y oculta esta ventana).
 */
public class VAmigos {

    private static final int MAX_LONGITUD_MENSAJE = 500;

    private final FachadaUsuario fachada;
    private final Stage stage = new Stage();
    private final ListView<String> listaAmigos = new ListView<>();
    private final Label lblChat = new Label();
    private final TextArea areaChat = new TextArea();
    private final TextField txtMensaje = new TextField();
    private final Button btnEnviar = new Button("Enviar");
    private final Set<String> noLeidos = new TreeSet<>(String.CASE_INSENSITIVE_ORDER);

    //Ventana de chats, donde aparecen los amigos en línea y se puede chatear con ellos.
    //Esta ventana permite abrir VBusqueda para buscar amigos nuevos y enviarles solicitudes de amistad.
    public VAmigos(FachadaUsuario fachada, Window propietario) {
        this.fachada = fachada;

        Button btnBuscar = new Button("Buscar amigos nuevos");
        btnBuscar.setMaxWidth(Double.MAX_VALUE);
        btnBuscar.setOnAction(e -> fachada.abrirVBusqueda());

        // Lista de amigos: se marca con ● a quien tiene mensajes sin leer
        listaAmigos.setCellFactory(lv -> new ListCell<>() {
            @Override
            protected void updateItem(String amigo, boolean vacio) {
                super.updateItem(amigo, vacio);
                setText(vacio || amigo == null ? null : amigo + (noLeidos.contains(amigo) ? "  ●" : ""));
            }
        });
        listaAmigos.getSelectionModel().selectedItemProperty()
                .addListener((obs, anterior, actual) -> mostrarChat(actual));
        VBox panelAmigos = new VBox(5, new Label("Amigos en línea"), listaAmigos);
        VBox.setVgrow(listaAmigos, Priority.ALWAYS);
        panelAmigos.setPrefWidth(170);

        // Chat
        areaChat.setEditable(false);
        areaChat.setWrapText(true);
        txtMensaje.setPromptText("Escribe un mensaje...");
        txtMensaje.setOnAction(e -> enviarMensaje());
        btnEnviar.setOnAction(e -> enviarMensaje());
        HBox.setHgrow(txtMensaje, Priority.ALWAYS);
        HBox barraEnvio = new HBox(5, txtMensaje, btnEnviar);
        barraEnvio.setAlignment(Pos.CENTER);
        VBox panelChat = new VBox(5, lblChat, areaChat, barraEnvio);
        VBox.setVgrow(areaChat, Priority.ALWAYS);

        BorderPane raiz = new BorderPane();
        raiz.setTop(btnBuscar);
        raiz.setLeft(panelAmigos);
        raiz.setCenter(panelChat);
        BorderPane.setMargin(btnBuscar, new Insets(0, 0, 10, 0));
        BorderPane.setMargin(panelAmigos, new Insets(0, 10, 0, 0));
        raiz.setPadding(new Insets(10));

        stage.initOwner(propietario);
        stage.setTitle("Amigos - " + fachada.getNombreUsuario());
        stage.setScene(new Scene(raiz, 650, 420));
        refrescarAmigos();
    }

    public Stage getStage() {
        return stage;
    }

    public void mostrar() {
        stage.show();
        stage.toFront();
    }

    public void ocultar() {
        stage.hide();
    }

    public void cerrar() {
        stage.close();
    }

    /**
     * Repinta la lista de amigos en línea manteniendo la selección.
     * Por defecto se muestra el chat del primer amigo de la lista.
     */
    public void refrescarAmigos() {
        String seleccionado = listaAmigos.getSelectionModel().getSelectedItem();
        List<String> amigos = fachada.getAmigosOnline();
        noLeidos.retainAll(amigos);
        listaAmigos.getItems().setAll(amigos);

        if (amigos.isEmpty()) {
            mostrarChat(null);
            return;
        }
        String aSeleccionar = amigos.get(0);
        if (seleccionado != null) {
            for (String a : amigos) {
                if (a.equalsIgnoreCase(seleccionado)) {
                    aSeleccionar = a;
                    break;
                }
            }
        }
        listaAmigos.getSelectionModel().select(aSeleccionar);
        mostrarChat(aSeleccionar);
    }

    //Llega un mensaje P2P: si es del chat abierto se repinta, si no se marca como no leído.
    public void mensajeRecibido(String emisor) {
        String seleccionado = listaAmigos.getSelectionModel().getSelectedItem();
        if (seleccionado != null && seleccionado.equalsIgnoreCase(emisor)) {
            mostrarChat(seleccionado);
        } else {
            noLeidos.add(emisor);
            listaAmigos.refresh();
        }
    }

    //Muestra el chat con el amigo seleccionado, o un mensaje de aviso si no hay amigo seleccionado.
    private void mostrarChat(String amigo) {
        boolean hayAmigo = amigo != null;
        // Si no hay amigo seleccionado, se deshabilita el área de chat y se muestra un mensaje de aviso.
        txtMensaje.setDisable(!hayAmigo);
        btnEnviar.setDisable(!hayAmigo);
        if (!hayAmigo) {
            lblChat.setText(listaAmigos.getItems().isEmpty() ? "No hay amigos en línea" : "Selecciona un amigo");
            areaChat.clear();
            return;
        }
        noLeidos.remove(amigo);
        listaAmigos.refresh();
        lblChat.setText("Chat con " + amigo);
        areaChat.setText(String.join("\n", fachada.getHistorialChat(amigo)));
        areaChat.positionCaret(areaChat.getLength());
    }

    //Envía el mensaje escrito al amigo seleccionado, si hay alguno. Si se envía correctamente, se limpia el campo de texto y se repinta el chat.
    private void enviarMensaje() {
        String amigo = listaAmigos.getSelectionModel().getSelectedItem();
        String texto = txtMensaje.getText().trim();
        if (amigo == null || texto.isEmpty()) {
            return;
        }
        if (texto.length() > MAX_LONGITUD_MENSAJE) {
            fachada.mostrarError("El mensaje no puede superar los " + MAX_LONGITUD_MENSAJE + " caracteres.");
            return;
        }
        if (fachada.enviarMensaje(amigo, texto)) {
            txtMensaje.clear();
            mostrarChat(amigo);
        }
    }
}
