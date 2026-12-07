package org.example.p4;

import javafx.application.Platform;
import javafx.geometry.Insets;
import javafx.geometry.Pos;
import javafx.scene.Scene;
import javafx.scene.chart.LineChart;
import javafx.scene.chart.NumberAxis;
import javafx.scene.chart.XYChart;
import javafx.scene.control.Button;
import javafx.scene.control.Label;
import javafx.scene.layout.BorderPane;
import javafx.scene.layout.HBox;
import javafx.stage.Stage;

/**
 * Ventana de JavaFX que dibuja el último minuto de señal RR recibida.
 *
 * Usamos Platform.startup(...) en lugar de "extends Application" + launch():
 *  - launch() BLOQUEA el hilo que lo llama hasta que se cierra la ventana.
 *  - Platform.startup() arranca el hilo de JavaFX en segundo plano y vuelve enseguida.
 *
 * REGLA DE ORO DE JavaFX: solo el hilo de JavaFX puede tocar la interfaz.
 * notificar() se ejecuta en un hilo de RMI, así que los cambios en la gráfica
 * se le mandan al hilo de JavaFX con Platform.runLater(...).
 */
public class VentanaGrafica {

    private static final int VENTANA_SEGUNDOS = 60; // 1 dato por segundo -> 60 puntos = 1 minuto

    // Lo necesario para renovar desde el botón
    private final InterfazServidor servidor;
    private final InterfazCliente stubCliente;
    private final int segundos;

    private final XYChart.Series<Number, Number> serie = new XYChart.Series<>();
    private NumberAxis ejeX;
    private Label etiquetaUltimo;
    private long numMuestra = 0; // contador de datos recibidos (eje X)

    public VentanaGrafica(InterfazServidor servidor, InterfazCliente stubCliente, int segundos) {
        this.servidor = servidor;
        this.stubCliente = stubCliente;
        this.segundos = segundos;

        // Arranca el hilo de JavaFX y, dentro de él, construye la ventana
        Platform.startup(() -> crearVentana());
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

        Button botonRenovar = new Button("Renovar suscripción");
        // Cada clic crea un hilo NUEVO (un Thread no se puede arrancar dos veces)
        botonRenovar.setOnAction(e ->
                new HiloRenovacion(servidor, stubCliente, segundos, this).start());

        HBox barraInferior = new HBox(15, botonRenovar, etiquetaUltimo);
        barraInferior.setAlignment(Pos.CENTER_LEFT);
        barraInferior.setPadding(new Insets(10));

        BorderPane raiz = new BorderPane();
        raiz.setCenter(grafica);
        raiz.setBottom(barraInferior);

        Stage ventana = new Stage();
        ventana.setTitle("Monitor RR");
        ventana.setScene(new Scene(raiz, 800, 450));

        // Cerrar la ventana termina el programa entero. Si no, el objeto exportado por RMI
        // mantendría la JVM viva. El servidor lo notará en el siguiente envío
        // (RemoteException) y quitará a este cliente de su lista.
        ventana.setOnCloseRequest(e -> System.exit(0));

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

    /** Muestra un mensaje en la barra inferior (desde cualquier hilo). */
    public void mostrarMensaje(String texto) {
        Platform.runLater(() -> etiquetaUltimo.setText(texto));
    }
}