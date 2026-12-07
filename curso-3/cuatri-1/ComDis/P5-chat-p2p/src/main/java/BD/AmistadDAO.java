package BD;

import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class AmistadDAO {

    //transacciones y consultas q atañen a la tabla de amistades.

    //siempre misma estructura: Sentencia SQL en string, prepared statement con dicha sentencia, ejecucion de consulta,
    // conversion a dato retornable si es preciso

    private final GestorBD gestorBD;

    public AmistadDAO(GestorBD gestorBD) {
        this.gestorBD = gestorBD;
    }

    /**
     * 1. Envía una solicitud de amistad (estado = 0) usando la transacción 1 de Amistad.
     */
    public void enviarSolicitud(String emisorId, String receptorId) {
        String sql = "INSERT INTO Amistad (emisor_id, receptor_id, estado) VALUES (?, ?, 0);";

        try (Connection conn = gestorBD.conectar();
             PreparedStatement pstmt = conn.prepareStatement(sql)) {

            pstmt.setString(1, emisorId);
            pstmt.setString(2, receptorId);
            pstmt.executeUpdate();

        } catch (SQLException e) {
            System.err.println("No se pudo enviar la solicitud de '" + emisorId + "' a '" + receptorId + "': " + e.getMessage());
        }
    }

    /**
     * 2. Acepta una solicitud de amistad pendiente (cambia estado a 1) usando la transacción 2 de Amistad.
     */
    public void aceptarSolicitud(String emisorId, String receptorId) {
        String sql = "UPDATE Amistad SET estado = 1 WHERE emisor_id = ? AND receptor_id = ?;";

        try (Connection conn = gestorBD.conectar();
             PreparedStatement pstmt = conn.prepareStatement(sql)) {

            pstmt.setString(1, emisorId);
            pstmt.setString(2, receptorId);
            pstmt.executeUpdate();

        } catch (SQLException e) {
            System.err.println("Error al aceptar solicitud de '" + emisorId + "' para '" + receptorId + "': " + e.getMessage());
        }
    }

    /**
     * 3. Rechaza (o elimina) una solicitud de amistad usando la transacción 3 de Amistad.
     */
    public void rechazarSolicitud(String emisorId, String receptorId) {
        String sql = "DELETE FROM Amistad WHERE emisor_id = ? AND receptor_id = ?;";

        try (Connection conn = gestorBD.conectar();
             PreparedStatement pstmt = conn.prepareStatement(sql)) {

            pstmt.setString(1, emisorId);
            pstmt.setString(2, receptorId);
            pstmt.executeUpdate();

        } catch (SQLException e) {
            System.err.println("Error al rechazar solicitud de '" + emisorId + "' para '" + receptorId + "': " + e.getMessage());
        }
    }

    /**
     * 4. Devuelve la lista de usuarios (String) que han enviado una solicitud pendiente
     * al usuario indicado, haciendo JOIN con Usuarios para obtener también su estado en línea.
     */
    public List<String> mostrarSolicitudesPendientes(String receptorId) {
        String sql = """
            SELECT u.nombreUsuario
            FROM Amistad a
            JOIN Usuarios u ON a.emisor_id = u.nombreUsuario
            WHERE a.receptor_id = ? AND a.estado = 0;
            """;

        List<String> solicitudes = new ArrayList<>();

        try (Connection conn = gestorBD.conectar();
             PreparedStatement pstmt = conn.prepareStatement(sql)) {

            pstmt.setString(1, receptorId);

            try (ResultSet rs = pstmt.executeQuery()) {
                while (rs.next()) {
                    String nombreEmisor = rs.getString("nombreUsuario");
                    solicitudes.add(nombreEmisor);
                }
            }

        } catch (SQLException e) {
            System.err.println("Error al obtener solicitudes pendientes de '" + receptorId + "': " + e.getMessage());
        }

        return solicitudes;
    }

    /**
     * 5. Devuelve la lista de amigos conectados (estado = 1 y enlinea = 1)
     * usando la consulta 5 de Amistad con UNION porque para cada amistad solo hay una linea pero la amistad es biyectiva.
     */
    public List<String> obtenerListaAmigosOnline(String nombreUsuario) {
        String sql = """
            SELECT u.nombreUsuario
            FROM Amistad a JOIN Usuarios u ON a.receptor_id = u.nombreUsuario
            WHERE a.emisor_id = ? AND a.estado = 1 AND u.enlinea = 1
            
            UNION
            
            SELECT u.nombreUsuario
            FROM Amistad a JOIN Usuarios u ON a.emisor_id = u.nombreUsuario
            WHERE a.receptor_id = ? AND a.estado = 1 AND u.enlinea = 1;
            """;

        List<String> amigosOnline = new ArrayList<>();

        try (Connection conn = gestorBD.conectar();
             PreparedStatement pstmt = conn.prepareStatement(sql)) {

            pstmt.setString(1, nombreUsuario);
            pstmt.setString(2, nombreUsuario);

            try (ResultSet rs = pstmt.executeQuery()) {
                while (rs.next()) {
                    String nombreAmigo = rs.getString("nombreUsuario");
                    amigosOnline.add(nombreAmigo);
                }
            }

        } catch (SQLException e) {
            System.err.println("Error al obtener amigos online de '" + nombreUsuario + "': " + e.getMessage());
        }

        return amigosOnline;
    }
}