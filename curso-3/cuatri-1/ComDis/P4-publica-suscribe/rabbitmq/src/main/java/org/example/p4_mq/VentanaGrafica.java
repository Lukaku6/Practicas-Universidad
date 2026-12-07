package org.example.p4_mq;

import javafx.animation.KeyFrame;
import javafx.animation.Timeline;
import javafx.application.Platform;
import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.chart.LineChart;
import javafx.scene.chart.NumberAxis;
import javafx.scene.chart.XYChart;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.control.Spinner;
import javafx.scene.control.SpinnerValueFactory;
import javafx.scene.layout.BorderPane;
import javafx.scene.layout.HBox;
import javafx.scene.layout.VBox;
import javafx.stage.Stage;
import javafx.util.Duration;

/**
 * Ventana de JavaFX que dibuja el último minuto de señal RR recibida.
 *
 * Usamos Platform.startup(...) en lugar de "extends Application" + launch():
 *  - launch() BLOQUEA el hilo que lo llama hasta que se cierra la ventana.
 *  - Platform.startup() arranca el hilo de JavaFX en segundo plano y vuelve enseguida.
 *
 * REGLA DE ORO DE JavaFX: solo el hilo de JavaFX puede tocar la interfaz.
 * Los mensajes de RabbitMQ (y la caducidad) llegan en otros hilos, así que los
 * cambios en la ventana se le mandan al hilo de JavaFX con Platform.runLater(...).
 */
public class VentanaGrafica {

    private static final int VENTANA_SEGUNDOS = 60; // 1 dato por segundo -> 60 puntos = 1 minuto

    private static final int MAX_RENOVACION = 3600; // tope del selector (se permite renovar a más de 60 s)

    private final Cliente cliente; // para suscribir, renovar y cerrar desde la ventana

    private final XYChart.Series<Number, Number> serie = new XYChart.Series<>();
    private NumberAxis ejeX;
    private Label etiquetaUltimo;
    private Label etiquetaEstado;
    private Label etiquetaRestante;
    private Button botonSuscribir;
    private Button botonRenovar;
    private Spinner<Integer> selectorRenovacion;
    private long numMuestra = 0; // contador de datos recibidos (eje X)

    public VentanaGrafica(Cliente cliente) {
        this.cliente = cliente;
        // Arranca el hilo de JavaFX y, dentro de él, construye la ventana.
        // Los runLater posteriores se ejecutan después, así que la ventana ya existirá.
        Platform.startup(this::crearVentana);
    }

    // Se ejecuta en el hilo de JavaFX
    private void crearVentana() {
        ejeX = new NumberAxis(0, VENTANA_SEGUNDOS, 10);
        ejeX.setLabel("Muestra (s)");
        ejeX.setAutoRanging(false); // el rango lo movemos nosotros para que "deslice"

        NumberAxis ejeY = new NumberAxis();
        ejeY.setLabel("Intervalo RR (s)");
        ejeY.setForceZeroInRange(false); // que no empiece siempre en 0 y se vea mejor la variación

        LineChart<Number, Number> grafica = new LineChart<>(ejeX, ejeY);
        grafica.setTitle("Frecuencia cardíaca – último minuto");
        grafica.setAnimated(false);      // sin animaciones: se actualiza cada segundo
        grafica.setCreateSymbols(false); // solo la línea, sin un círculo por punto
        grafica.setLegendVisible(false);
        grafica.getData().add(serie);

        etiquetaUltimo = new Label("Esperando datos...");
        etiquetaEstado = new Label();

        etiquetaRestante = new Label("Tiempo restante: -");

        // Suscribirse: vuelve a fijar el tiempo de la línea de comandos (solo si ha caducado)
        botonSuscribir = new Button("Suscribirse (" + cliente.getSegundosSuscripcion() + " s)");
        botonSuscribir.setOnAction(e -> cliente.suscribir());

        // Tiempo de renovación: se puede cambiar en cualquier momento (0 = finalizar)
        selectorRenovacion = new Spinner<>(new SpinnerValueFactory.IntegerSpinnerValueFactory(
                0, MAX_RENOVACION, cliente.getSegundosSuscripcion(), 5));
        selectorRenovacion.setEditable(true);
        selectorRenovacion.setPrefWidth(90);

        botonRenovar = new Button("Renovar");
        // renovar() solo encarga el trabajo a otro hilo y vuelve: la ventana no se congela
        botonRenovar.setOnAction(e -> {
            Integer segundos = leerSelector();
            if (segundos != null) cliente.renovar(segundos);
        });

        HBox barraControles = new HBox(10, botonSuscribir, new Label("Renovar a (s):"),
                selectorRenovacion, botonRenovar, etiquetaRestante);
        barraControles.setAlignment(Pos.CENTER_LEFT);

        HBox barraInfo = new HBox(15, etiquetaUltimo, etiquetaEstado);
        barraInfo.setAlignment(Pos.CENTER_LEFT);

        VBox barraInferior = new VBox(8, barraControles, barraInfo);
        barraInferior.setPadding(new Insets(10));

        BorderPane raiz = new BorderPane();
        raiz.setCenter(grafica);
        raiz.setBottom(barraInferior);

        actualizarBotones(cliente.isSuscrito());

        // Cuenta atrás: cada 200 ms se consulta al cliente cuánto tiempo queda
        Timeline cuentaAtras = new Timeline(new KeyFrame(Duration.millis(200), e ->
                etiquetaRestante.setText(cliente.isSuscrito()
                        ? "Tiempo restante: " + cliente.getSegundosRestantes() + " s"
                        : "No suscrito")));
        cuentaAtras.setCycleCount(Timeline.INDEFINITE);
        cuentaAtras.play();

        Stage ventana = new Stage();
        ventana.setTitle("Monitor RR");
        ventana.setScene(new Scene(raiz, 800, 450));

        // Cerrar la ventana cierra la conexión con RabbitMQ y termina el programa
        ventana.setOnCloseRequest(e -> cliente.cerrar());

        ventana.show();
    }

    /** Añade un punto a la gráfica. Se puede llamar desde CUALQUIER hilo. */
    public void anadirPunto(double rr) {
        Platform.runLater(() -> {
            numMuestra++;
            serie.getData().add(new XYChart.Data<>(numMuestra, rr));

            // Nos quedamos solo con los últimos 60 puntos (el último minuto recibido)
            if (serie.getData().size() > VENTANA_SEGUNDOS) {
                serie.getData().remove(0);
            }

            // Desplazamos el eje X para que siempre muestre ese último minuto
            ejeX.setLowerBound(Math.max(0, numMuestra - VENTANA_SEGUNDOS));
            ejeX.setUpperBound(Math.max(VENTANA_SEGUNDOS, numMuestra));

            etiquetaUltimo.setText(String.format("Último RR: %.3f s", rr));
        });
    }

    /**
     * Lee el valor del selector, incluido lo que se haya tecleado sin pulsar Enter.
     * Devuelve null (y avisa) si no es un entero válido entre 0 y MAX_RENOVACION.
     */
    private Integer leerSelector() {
        String texto = selectorRenovacion.getEditor().getText().trim();
        try {
            int valor = Integer.parseInt(texto);
            if (valor < 0 || valor > MAX_RENOVACION) throw new NumberFormatException();
            selectorRenovacion.getValueFactory().setValue(valor);
            return valor;
        } catch (NumberFormatException ex) {
            etiquetaEstado.setText("Tiempo de renovación no válido (0-" + MAX_RENOVACION + ")");
            selectorRenovacion.getEditor().setText(String.valueOf(selectorRenovacion.getValue()));
            return null;
        }
    }

    // Suscrito -> se puede renovar; no suscrito -> solo se puede volver a suscribir
    private void actualizarBotones(boolean suscrito) {
        botonSuscribir.setDisable(suscrito);
        botonRenovar.setDisable(!suscrito);
    }

    /** Habilita/deshabilita los botones según el estado (desde cualquier hilo). */
    public void actualizarEstado(boolean suscrito) {
        Platform.runLater(() -> actualizarBotones(suscrito));
    }

    /** Muestra el estado de la suscripción (desde cualquier hilo). */
    public void mostrarMensaje(String texto) {
        Platform.runLater(() -> etiquetaEstado.setText(texto));
    }
}
