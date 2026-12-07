package BD;

import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.sql.*;
import java.util.ArrayList;
import java.util.Base64;
import java.util.List;

public class UsuarioDAO {

    private final GestorBD gestorBD;

    public UsuarioDAO(GestorBD gestorBD) {
        this.gestorBD = gestorBD;
    }



    //transacciones y consultas q atañen a la tabla de amistades.
    //siempre misma estructura: Sentencia SQL en string, prepared statement con dicha sentencia, ejecucion de consulta,
    // conversion a dato retornable si es preciso

    /**
     * 1. Registra un nuevo usuario usando la consulta 1 de Usuarios.
     */
    public boolean registrar(String nombreUsuario, String contrasena) {
        String sql = "INSERT INTO Usuarios (nombreUsuario, contraseña, enlinea) VALUES (?, ?, ?);";

        try (Connection conn = gestorBD.conectar();
             PreparedStatement pstmt = conn.prepareStatement(sql)) {

            pstmt.setString(1, nombreUsuario);
            pstmt.setString(2, hashear(contrasena));
            pstmt.setInt(3, 1); // Por defecto en línea (1), cámbialo a 0 si entra desconectado
            return pstmt.executeUpdate() > 0;

        } catch (SQLException e) {
            if (e.getMessage() != null && e.getMessage().contains("SQLITE_CONSTRAINT_PRIMARYKEY")) {
                System.err.println("El nombre de usuario '" + nombreUsuario + "' ya está en uso.");
            } else {
                System.err.println("Error de base de datos: " + e.getMessage());
            }
            return false;
        }
    }

    /**
     * 2. Valida las credenciales de acceso usando la consulta 4 de Usuarios.
     */
    public boolean login(String nombreUsuario, String contrasena) {
        String sql = "SELECT nombreUsuario FROM Usuarios WHERE nombreUsuario = ? AND contraseña = ?;";

        try (Connection conn = gestorBD.conectar();
             PreparedStatement pstmt = conn.prepareStatement(sql)) {

            pstmt.setString(1, nombreUsuario);
            pstmt.setString(2, hashear(contrasena));

            try (ResultSet rs = pstmt.executeQuery()) {
                return rs.next(); // true si existe una fila con ese usuario y contraseña
            }

        } catch (SQLException e) {
            System.err.println("Error en login para '" + nombreUsuario + "': " + e.getMessage());
            return false;
        }
    }

    /**
     * 3. Cambia el estado en línea (true = 1, false = 0) usando la consulta 2 de Usuarios.
     */
    public void cambiarEstadoEnLinea(String nombreUsuario, boolean enLinea) {
        String sql = "UPDATE Usuarios SET enlinea = ? WHERE nombreUsuario = ?;";

        try (Connection conn = gestorBD.conectar();
             PreparedStatement pstmt = conn.prepareStatement(sql)) {

            pstmt.setInt(1, enLinea ? 1 : 0);
            pstmt.setString(2, nombreUsuario);
            pstmt.executeUpdate();

        } catch (SQLException e) {
            System.err.println("Error al cambiar estado en línea de '" + nombreUsuario + "': " + e.getMessage());
        }
    }

    /**
     * 4. Cambia la contraseña de forma segura verificando primero la actual (Consulta 4)
     * y actualizando después (Consulta 3) dentro de una misma transacción.
     */
    public boolean cambiarContrasena(String nombreUsuario, String contrasenaActual, String nuevaContrasena) {
        String sqlVerificar = "SELECT nombreUsuario FROM Usuarios WHERE nombreUsuario = ? AND contraseña = ?;";
        String sqlActualizar = "UPDATE Usuarios SET contraseña = ? WHERE nombreUsuario = ?;";

        try (Connection conn = gestorBD.conectar()) {
            conn.setAutoCommit(false); // Iniciamos transacción

            try (PreparedStatement pstmtVerificar = conn.prepareStatement(sqlVerificar)) {
                pstmtVerificar.setString(1, nombreUsuario);
                pstmtVerificar.setString(2, hashear(contrasenaActual));

                try (ResultSet rs = pstmtVerificar.executeQuery()) {
                    if (!rs.next()) {
                        conn.rollback();
                        return false; // La contraseña actual no coincide
                    }
                }
            }

            try (PreparedStatement pstmtActualizar = conn.prepareStatement(sqlActualizar)) {
                pstmtActualizar.setString(1, hashear(nuevaContrasena));
                pstmtActualizar.setString(2, nombreUsuario);
                int filasActualizadas = pstmtActualizar.executeUpdate();

                conn.commit(); // Confirmamos ambos pasos
                return filasActualizadas > 0;
            } catch (SQLException e) {
                conn.rollback();
                throw e;
            }

        } catch (SQLException e) {
            System.err.println("Error al cambiar contraseña de '" + nombreUsuario + "': " + e.getMessage());
            return false;
        }
    }

    /**
     * 5. Busca usuarios cuyo nombre coincida parcialmente usando la consulta 5 de Usuarios.
     * Nota: Se añade 'enlinea' al SELECT para poder construir el String completo sin exponer la contraseña.
     */
    public List<String> obtenerUsuariosPorNombre(String patronNombre) {
        String sql = "SELECT nombreUsuario FROM Usuarios WHERE nombreUsuario LIKE ?;";
        List<String> resultados = new ArrayList<>();

        try (Connection conn = gestorBD.conectar();
             PreparedStatement pstmt = conn.prepareStatement(sql)) {

            pstmt.setString(1, "%" + patronNombre + "%");

            try (ResultSet rs = pstmt.executeQuery()) {
                while (rs.next()) {
                    String nombre = rs.getString("nombreUsuario");
                    resultados.add(nombre);
                }
            }

        } catch (SQLException e) {
            System.err.println("Error al buscar usuarios por nombre '" + patronNombre + "': " + e.getMessage());
        }

        return resultados;
    }

    public void resetearEstadosEnLinea() {
        String sql = "UPDATE Usuarios SET enlinea = 0";

        try (Connection conn = gestorBD.conectar();
             Statement stmt = conn.createStatement()) {
            int filasActualizadas = stmt.executeUpdate(sql);
            System.out.println("Estados enlinea reseteados a 0. Filas afectadas: " + filasActualizadas);
        } catch (SQLException e) {
            System.err.println("Error al resetear enlinea al arrancar la BD: " + e.getMessage());
        }
    }

    /**
     * Convierte cualquier contraseña en una huella SHA-256 irreversible.
     */
    private String hashear(String contrasena) {
        try {
            MessageDigest digest = MessageDigest.getInstance("SHA-256");
            byte[] hashBytes = digest.digest(contrasena.getBytes(StandardCharsets.UTF_8));
            return Base64.getEncoder().encodeToString(hashBytes);
        } catch (NoSuchAlgorithmException e) {
            throw new RuntimeException("Error al hashear contraseña", e);
        }
    }
}