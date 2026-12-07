package BD;

import java.sql.*;

public class GestorBD {

    private final String url;

    /**
     * Constructor que recibe el nombre o ruta del archivo SQLite.
     * Ejemplo: "servidor.db"
     */
    public GestorBD(String nombreArchivoBD) {
        this.url = "jdbc:sqlite:" + nombreArchivoBD;
    }

    /**
     * Abre y devuelve una conexión nueva con el soporte de claves foráneas activado.
     */
    public Connection conectar() throws SQLException {
        Connection conn = DriverManager.getConnection(url);
        try (Statement stmt = conn.createStatement()) {
            stmt.execute("PRAGMA foreign_keys = ON;");
        }
        return conn; //esta es la conexion que utilizamos cada ez que pretendemos modificar la bd. Se crea una nueva de cada vez
    }

    /**
     * Crea las tablas Usuarios y Amistad si no existen todavía.
     */
    public void inicializarBD() {
        String sqlUsuarios = """
            CREATE TABLE IF NOT EXISTS Usuarios (
                nombreUsuario VARCHAR(255) PRIMARY KEY COLLATE NOCASE,
                contraseña VARCHAR(255) NOT NULL,
                enlinea INTEGER NOT NULL DEFAULT 1 CHECK (enlinea IN (0, 1))
            );
            """;

        String sqlAmistad = """
            CREATE TABLE IF NOT EXISTS Amistad (
                emisor_id VARCHAR(255) NOT NULL,
                receptor_id VARCHAR(255) NOT NULL,
                estado INTEGER NOT NULL DEFAULT 0 CHECK (estado IN (0, 1)),
                PRIMARY KEY (emisor_id, receptor_id),
                CHECK (emisor_id <> receptor_id),
                FOREIGN KEY (emisor_id) REFERENCES Usuarios(nombreUsuario) ON DELETE CASCADE,
                FOREIGN KEY (receptor_id) REFERENCES Usuarios(nombreUsuario) ON DELETE CASCADE
            );
            """;

        // Trigger para evitar solicitudes cruzadas (A -> B y B -> A)
        String sqlTrigger = """
            CREATE TRIGGER IF NOT EXISTS trg_evitar_amistad_cruzada
            BEFORE INSERT ON Amistad
            BEGIN
                SELECT RAISE(ABORT, 'Ya existe una solicitud o amistad entre estos usuarios')
                WHERE EXISTS (
                    SELECT 1 FROM Amistad
                    WHERE emisor_id = NEW.receptor_id
                      AND receptor_id = NEW.emisor_id
                );
            END;
            """;

        try (Connection conn = conectar();
             Statement stmt = conn.createStatement()) {

            stmt.execute(sqlUsuarios);
            stmt.execute(sqlAmistad);
            stmt.execute(sqlTrigger);
            System.out.println("Base de datos inicializada correctamente.");

        } catch (SQLException e) {
            System.err.println("Error al inicializar la base de datos: " + e.getMessage());
        }
    }
}