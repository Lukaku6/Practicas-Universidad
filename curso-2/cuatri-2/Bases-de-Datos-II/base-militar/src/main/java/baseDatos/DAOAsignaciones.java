/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package baseDatos;

import java.sql.Connection;
import java.sql.SQLException;

public class DAOAsignaciones extends AbstractDAO {

    public DAOAsignaciones(Connection conexion) {
        super(conexion);
    }
    public void registrarAsignacion(int idMision, int idSoldado, java.sql.Date fechaEnvio) throws SQLException {
        String sql = "INSERT INTO enviar_soldado_mision (id_mision, id_soldado, fecha_envio) VALUES (?, ?, ?)";
        ejecutarModificacion(sql, idMision, idSoldado, fechaEnvio);
    }

    public int registrarAsignacionSiValida(int idMision, int idSoldado, java.sql.Date fechaEnvio) throws SQLException {
        // Paso 1: comprobar condiciones con un SELECT simple
        String sqlCheck =
            "SELECT COUNT(*) AS ok " +
            "FROM mision m, soldado s " +
            "WHERE m.id_mision = ? " +
            "AND s.id_soldado = ? " +
            "AND m.estado <> 'finalizada' " +
            "AND s.disponibilidad = true " +
            "AND s.fecha_salida IS NULL " +
            "AND s.rango >= m.rango " +
            "AND NOT EXISTS ( " +
            "    SELECT 1 FROM enviar_soldado_mision esm " +
            "    WHERE esm.id_mision = ? AND esm.id_soldado = ? " +
            ")";

        java.sql.ResultSet rs = ejecutarSeleccion(sqlCheck, idMision, idSoldado, idMision, idSoldado);
        int ok = rs.next() ? rs.getInt("ok") : 0;
        System.err.println("[DEBUG] registrarAsignacionSiValida check ok=" + ok
            + " idMision=" + idMision + " idSoldado=" + idSoldado);
        if (ok == 0) {
            return 0;
        }

        // Paso 2: INSERT simple
        String sqlInsert = "INSERT INTO enviar_soldado_mision (id_mision, id_soldado, fecha_envio) VALUES (?, ?, ?)";
        return ejecutarModificacion(sqlInsert, idMision, idSoldado, fechaEnvio);
    }

    public String diagnosticarMotivoAsignacion(int idMision, int idSoldado) throws SQLException {
        String sql =
            "SELECT CASE " +
            "    WHEN m.id_mision IS NULL THEN 'MISION_NO_EXISTE' " +
            "    WHEN s.id_soldado IS NULL THEN 'SOLDADO_NO_EXISTE' " +
             "    WHEN m.estado = 'finalizada' THEN 'MISION_FINALIZADA' " +
            "    WHEN s.fecha_salida IS NOT NULL THEN 'SOLDADO_BAJA' " +
            "    WHEN s.disponibilidad = false THEN 'SOLDADO_NO_DISPONIBLE' " +
            "    WHEN s.rango < m.rango THEN 'RANGO_INSUFICIENTE' " +
            "    WHEN EXISTS ( " +
            "        SELECT 1 " +
            "        FROM enviar_soldado_mision esm " +
            "        WHERE esm.id_mision = ? AND esm.id_soldado = ? " +
            "    ) THEN 'ASIGNACION_EXISTENTE' " +
            "    ELSE 'DESCONOCIDO' " +
            "END AS motivo " +
            "FROM (SELECT 1) base " +
            "LEFT JOIN mision m ON m.id_mision = ? " +
            "LEFT JOIN soldado s ON s.id_soldado = ?";

        java.sql.ResultSet rs = ejecutarSeleccion(sql, idMision, idSoldado, idMision, idSoldado);
        return rs.next() ? rs.getString("motivo") : "DESCONOCIDO";
    }

    @Override
    public void cerrar() throws SQLException {
        if (conexion != null && !conexion.isClosed()) {
            conexion.close();
        }
    }
}
