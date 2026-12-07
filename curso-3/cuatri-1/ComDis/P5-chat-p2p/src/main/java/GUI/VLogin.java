package GUI;

import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.control.PasswordField;
import javafx.scene.control.TextField;
import javafx.scene.layout.GridPane;
import javafx.scene.layout.HBox;
import javafx.scene.layout.VBox;
import javafx.scene.text.Font;
import javafx.scene.text.FontWeight;
import javafx.stage.Stage;

import java.util.Locale;

/**
 * Ventana de inicio de sesión / creación de cuenta.
 */
public class VLogin {

    private static final String PATRON_NOMBRE = "[A-Za-z0-9_]{4,20}";
    private static final int MIN_CONTRASENA = 4;

    private final FachadaUsuario fachada;
    private final Stage stage = new Stage();
    private final TextField txtUsuario = new TextField();
    private final PasswordField txtContrasena = new PasswordField();
    private final Label lblEstado = new Label();

    //Ventana de inicio de sesión / creación de cuenta.
    //Se abre al iniciar la aplicación y se cierra al iniciar sesión correctamente.
    public VLogin(FachadaUsuario fachada) {
        this.fachada = fachada;

        Label titulo = new Label("Chat P2P");
        titulo.setFont(Font.font("System", FontWeight.BOLD, 22));

        txtUsuario.setPromptText("Nombre de usuario");
        txtContrasena.setPromptText("Contraseña");

        GridPane formulario = new GridPane();
        formulario.setHgap(10);
        formulario.setVgap(10);
        formulario.addRow(0, new Label("Usuario:"), txtUsuario);
        formulario.addRow(1, new Label("Contraseña:"), txtContrasena);
        formulario.setAlignment(Pos.CENTER);

        Button btnLogin = new Button("Iniciar sesión");
        btnLogin.setDefaultButton(true);
        btnLogin.setOnAction(e -> iniciarSesion());

        Button btnRegistro = new Button("Crear cuenta");
        btnRegistro.setOnAction(e -> registrarse());

        HBox botones = new HBox(10, btnLogin, btnRegistro);
        botones.setAlignment(Pos.CENTER);

        lblEstado.setStyle("-fx-text-fill: #c0392b;");
        lblEstado.setWrapText(true);

        VBox raiz = new VBox(15, titulo, formulario, botones, lblEstado);
        raiz.setAlignment(Pos.CENTER);
        raiz.setPadding(new Insets(25));

        stage.setTitle("Chat P2P - Login");
        stage.setScene(new Scene(raiz, 360, 260));
        stage.setResizable(false);
        stage.setOnCloseRequest(e -> fachada.salir());
    }

    public void mostrar() {
        txtContrasena.clear();
        lblEstado.setText("");
        stage.show();
        txtUsuario.requestFocus();
    }

    public void ocultar() {
        stage.hide();
    }

    //Inicio de sesión
    private void iniciarSesion() {
        String nombre = txtUsuario.getText().trim().toLowerCase();
        String contrasena = txtContrasena.getText();
        if (nombre.isEmpty() || contrasena.isEmpty()) {
            lblEstado.setText("Introduce usuario y contraseña.");
            return;
        }
        if (!fachada.iniciarSesion(nombre, contrasena)) {
            lblEstado.setText("Credenciales incorrectas o el usuario ya tiene una sesión abierta.");
        }
    }

    //Registro de nuevo usuario
    private void registrarse() {
        String nombre = txtUsuario.getText().trim().toLowerCase();
        String contrasena = txtContrasena.getText();
        if (!nombre.matches(PATRON_NOMBRE)) {
            lblEstado.setText("El nombre debe tener entre 3 y 20 caracteres (letras, números o _).");
            return;
        }
        if (contrasena.length() < MIN_CONTRASENA) {
            lblEstado.setText("La contraseña debe tener al menos " + MIN_CONTRASENA + " caracteres.");
            return;
        }
        if (!fachada.registrarse(nombre, contrasena)) {
            lblEstado.setText("No se pudo crear la cuenta (¿nombre de usuario ya en uso?).");
        }
    }
}
