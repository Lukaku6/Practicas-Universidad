package GUI;

import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.control.PasswordField;
import javafx.scene.layout.GridPane;
import javafx.scene.layout.HBox;
import javafx.scene.layout.VBox;
import javafx.stage.Modality;
import javafx.stage.Stage;
import javafx.stage.Window;

/**
 * Cambio de contraseña del usuario con sesión iniciada. No se pide el nombre de usuario:
 * el servidor lo obtiene a partir del token de la sesión.
 */
public class VPassword {

    private static final int MIN_CONTRASENA = 4;

    private final FachadaUsuario fachada;
    private final Stage stage = new Stage();
    private final PasswordField txtActual = new PasswordField();
    private final PasswordField txtNueva = new PasswordField();
    private final PasswordField txtConfirmar = new PasswordField();
    private final Label lblEstado = new Label();

    //Ventana de cambio de contraseña del usuario con sesión iniciada.
    public VPassword(FachadaUsuario fachada, Window propietario) {
        this.fachada = fachada;

        GridPane formulario = new GridPane();
        formulario.setHgap(10);
        formulario.setVgap(10);
        formulario.addRow(0, new Label("Contraseña actual:"), txtActual);
        formulario.addRow(1, new Label("Nueva contraseña:"), txtNueva);
        formulario.addRow(2, new Label("Repite la nueva:"), txtConfirmar);

        Button btnCambiar = new Button("Cambiar");
        btnCambiar.setDefaultButton(true);
        btnCambiar.setOnAction(e -> cambiar());
        Button btnCancelar = new Button("Cancelar");
        btnCancelar.setCancelButton(true);
        btnCancelar.setOnAction(e -> cerrar());

        HBox botones = new HBox(10, btnCambiar, btnCancelar);
        botones.setAlignment(Pos.CENTER_RIGHT);

        lblEstado.setStyle("-fx-text-fill: #c0392b;");
        lblEstado.setWrapText(true);

        VBox raiz = new VBox(15, formulario, lblEstado, botones);
        raiz.setPadding(new Insets(20));

        stage.initOwner(propietario);
        stage.initModality(Modality.WINDOW_MODAL);
        stage.setTitle("Cambiar contraseña");
        stage.setScene(new Scene(raiz, 380, 220));
        stage.setResizable(false);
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

    //Cambio de contraseña
    private void cambiar() {
        String actual = txtActual.getText();
        String nueva = txtNueva.getText();
        if (actual.isEmpty() || nueva.isEmpty()) {
            lblEstado.setText("Rellena todos los campos.");
            return;
        }
        if (nueva.length() < MIN_CONTRASENA) {
            lblEstado.setText("La nueva contraseña debe tener al menos " + MIN_CONTRASENA + " caracteres.");
            return;
        }
        if (nueva.equals(actual)) {
            lblEstado.setText("La nueva contraseña no puede ser igual a la actual.");
            return;
        }
        if (!nueva.equals(txtConfirmar.getText())) {
            lblEstado.setText("Las contraseñas nuevas no coinciden.");
            return;
        }
        if (!fachada.confirmar("¿Seguro que quieres cambiar tu contraseña?")) {
            return;
        }
        if (fachada.cambiarContrasena(actual, nueva)) {
            fachada.mostrarInfo("Contraseña cambiada correctamente.");
            cerrar();
        } else {
            lblEstado.setText("La contraseña actual no es correcta.");
        }
    }
}
