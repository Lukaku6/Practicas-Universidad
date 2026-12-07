module org.example.p4 {
    // Requiere los módulos gráficos de JavaFX
    requires javafx.controls;
    requires javafx.fxml;

    // Requiere el sistema de invocación remota de Java
    requires java.rmi;

    // Permite el acceso a JavaFX y exporta tu paquete principal
    opens org.example.p4 to javafx.fxml;
    exports org.example.p4;
}