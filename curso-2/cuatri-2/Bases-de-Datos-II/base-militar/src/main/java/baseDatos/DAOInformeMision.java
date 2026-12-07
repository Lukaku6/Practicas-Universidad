package baseDatos;

import aplicacion.Informe;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class DAOInformeMision extends AbstractDAO {

    public DAOInformeMision(Connection conexion) {
        super(conexion);
    }

    public void crearInforme(Informe informe) throws SQLException {
        String sql = "INSERT INTO informe (id_mision, descripcion, resultado, danos, bajas, fecha_cierre) VALUES (?, ?, ?, ?, ?, ?)";
        ejecutarModificacion(sql,
            informe.getIdMision(),
            informe.getDescripcion(),
            informe.getResultado(),
            informe.getDanos(),
            informe.getBalas(),
            informe.getFechaCierre() != null ? new java.sql.Date(informe.getFechaCierre().getTime()) : null
        );
    }

    public void crearOActualizarInforme(Informe informe) throws SQLException {
        String sql = "INSERT INTO informe (id_mision, descripcion, resultado, danos, bajas, fecha_cierre) " +
                     "VALUES (?, ?, ?, ?, ?, ?) " +
                     "ON CONFLICT (id_mision) DO UPDATE SET " +
                     "descripcion = EXCLUDED.descripcion, " +
                     "resultado = EXCLUDED.resultado, " +
                     "danos = EXCLUDED.danos, " +
                     "bajas = EXCLUDED.bajas, " +
                     "fecha_cierre = EXCLUDED.fecha_cierre";

        ejecutarModificacion(sql,
            informe.getIdMision(),
            informe.getDescripcion(),
            informe.getResultado(),
            informe.getDanos(),
            informe.getBalas(),
            informe.getFechaCierre() != null ? new java.sql.Date(informe.getFechaCierre().getTime()) : null
        );
    }

    public boolean existeInforme(int idMision) throws SQLException {
        String sql = "SELECT COUNT(*) FROM informe WHERE id_mision = ?";
        ResultSet rs = ejecutarSeleccion(sql, idMision);
        if (rs.next()) {
            return rs.getInt(1) > 0;
        }
        return false;
    }

    public List<Object[]> obtenerEquipamientosDeMision(int idMision) throws SQLException {
        List<Object[]> lista = new ArrayList<>();
        String sql = "SELECT DISTINCT e.id_equipamiento, e.estado " +
                     "FROM enviar_soldado_mision esm " +
                     "JOIN asignacion_equipamiento_soldado aes ON aes.id_soldado = esm.id_soldado " +
                     "JOIN equipamiento e ON e.id_equipamiento = aes.id_equipamiento " +
                     "WHERE esm.id_mision = ? " +
                     "AND (aes.fecha_devolucion IS NULL OR aes.fecha_devolucion >= esm.fecha_envio) " +
                     "ORDER BY e.id_equipamiento";

        ResultSet rs = ejecutarSeleccion(sql, idMision);
        while (rs.next()) {
            lista.add(new Object[] {
                rs.getInt("id_equipamiento"),
                rs.getString("estado")
            });
        }
        return lista;
    }

    public int contarDanosDeMision(int idMision) throws SQLException {
        String sql = "SELECT COUNT(*) " +
                     "FROM enviar_soldado_mision esm " +
                     "JOIN asignacion_equipamiento_soldado aes ON aes.id_soldado = esm.id_soldado " +
                     "JOIN equipamiento e ON e.id_equipamiento = aes.id_equipamiento " +
                     "WHERE esm.id_mision = ? " +
                     "AND e.estado IN ('medio', 'grave') " +
                     "AND (aes.fecha_devolucion IS NULL OR aes.fecha_devolucion >= esm.fecha_envio)";
        ResultSet rs = ejecutarSeleccion(sql, idMision);
        return rs.next() ? rs.getInt(1) : 0;
    }

    public void actualizarEstadoEquipamiento(int idEquipamiento, String nuevoEstado) throws SQLException {
        String sql = "UPDATE equipamiento SET estado = ? WHERE id_equipamiento = ?";
        ejecutarModificacion(sql, nuevoEstado, idEquipamiento);
    }

    public boolean finalizarMision(int idMision) throws SQLException {
        String sql = "UPDATE mision SET estado = 'finalizada' WHERE id_mision = ? AND estado <> 'finalizada'";
        return ejecutarModificacion(sql, idMision) == 1;
    }

    public void liberarSoldadosDeMisionFinalizada(int idMision) throws SQLException {
        String sql =
            "UPDATE soldado s " +
            "SET disponibilidad = true " +
            "WHERE s.id_soldado IN ( " +
            "    SELECT esm.id_soldado " +
            "    FROM enviar_soldado_mision esm " +
            "    WHERE esm.id_mision = ? " +
            ") " +
            "AND s.fecha_salida IS NULL " +
            "AND NOT EXISTS ( " +
            "    SELECT 1 " +
            "    FROM enviar_soldado_mision esm2 " +
            "    JOIN mision m2 ON m2.id_mision = esm2.id_mision " +
            "    WHERE esm2.id_soldado = s.id_soldado " +
            "    AND esm2.id_mision <> ? " +
            "    AND m2.estado = 'activa' " +
            ")";
        ejecutarModificacion(sql, idMision, idMision);
    }

    @Override
    public void cerrar() throws SQLException {
    }
}
