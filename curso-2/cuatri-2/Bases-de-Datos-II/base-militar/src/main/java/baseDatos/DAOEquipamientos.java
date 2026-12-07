/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package baseDatos;

import aplicacion.Equipamiento;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class DAOEquipamientos extends AbstractDAO {

    public DAOEquipamientos(Connection conexion) {
        super(conexion);
    }

    public void crearEquipamiento(Equipamiento equipamiento) throws SQLException {
        String sql = "INSERT INTO equipamiento (id_equipamiento, id_cuartel, tipo, descripcion, estado, fecha_adquisicion) VALUES (?, ?, ?, ?, ?, ?)";
        java.sql.Date fechaSql = equipamiento.getFechaAdquisicion() != null ? new java.sql.Date(equipamiento.getFechaAdquisicion().getTime()) : null;
        ejecutarModificacion(sql, equipamiento.getIdEquipamiento(), equipamiento.getIdCuartel(), equipamiento.getTipo(), 
                             equipamiento.getDescripcion(), equipamiento.getEstado(), fechaSql);
    }

    public Equipamiento obtenerEquipamiento(int idEquipamiento) throws SQLException {
        String sql = "SELECT * FROM equipamiento WHERE id_equipamiento = ?";
        ResultSet rs = ejecutarSeleccion(sql, idEquipamiento);
        if (rs.next()) {
            return mapearEquipamiento(rs);
        }
        return null;
    }

    public List<Equipamiento> obtenerTodosEquipamientos() throws SQLException {
        List<Equipamiento> equipamientos = new ArrayList<>();
        String sql = "SELECT * FROM equipamiento";
        ResultSet rs = ejecutarSeleccion(sql);
        while (rs.next()) {
            equipamientos.add(mapearEquipamiento(rs));
        }
        return equipamientos;
    }

    public void actualizarEquipamiento(Equipamiento equipamiento) throws SQLException {
        String sql = "UPDATE equipamiento SET id_cuartel = ?, tipo = ?, descripcion = ?, estado = ?, fecha_adquisicion = ? WHERE id_equipamiento = ?";
        java.sql.Date fechaSql = equipamiento.getFechaAdquisicion() != null ? new java.sql.Date(equipamiento.getFechaAdquisicion().getTime()) : null;
        ejecutarModificacion(sql, equipamiento.getIdCuartel(), equipamiento.getTipo(), equipamiento.getDescripcion(), 
                             equipamiento.getEstado(), fechaSql, equipamiento.getIdEquipamiento());
    }

    public void eliminarEquipamiento(int idEquipamiento) throws SQLException {
        String sql = "DELETE FROM equipamiento WHERE id_equipamiento = ?";
        ejecutarModificacion(sql, idEquipamiento);
    }

    private Equipamiento mapearEquipamiento(ResultSet rs) throws SQLException {
        Equipamiento equipamiento = new Equipamiento();
        equipamiento.setIdEquipamiento(rs.getInt("id_equipamiento"));
        equipamiento.setIdCuartel(rs.getInt("id_cuartel"));
        equipamiento.setTipo(rs.getString("tipo"));
        equipamiento.setDescripcion(rs.getString("descripcion"));
        equipamiento.setEstado(rs.getString("estado"));
        
        java.sql.Date fechaAdquisicion = rs.getDate("fecha_adquisicion");
        if (fechaAdquisicion != null) {
            equipamiento.setFechaAdquisicion(new java.util.Date(fechaAdquisicion.getTime()));
        }
        return equipamiento;
    }

    @Override
    public void cerrar() throws SQLException {
        if (conexion != null && !conexion.isClosed()) {
            conexion.close();
        }
    }
}
