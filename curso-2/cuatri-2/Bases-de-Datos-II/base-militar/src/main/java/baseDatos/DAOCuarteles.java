/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package baseDatos;

import aplicacion.Cuartel;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class DAOCuarteles extends AbstractDAO {

    public DAOCuarteles(Connection conexion) {
        super(conexion);
    }

    public void crearCuartel(Cuartel cuartel) throws SQLException {
        String sql = "INSERT INTO cuartel (id_cuartel, nombre, localizacion, nmaximo) VALUES (?, ?, ?, ?)";
        ejecutarModificacion(sql, cuartel.getIdCuartel(), cuartel.getNombre(), cuartel.getLocalizacion(), cuartel.getNmaximo());
    }

    public Cuartel obtenerCuartel(int idCuartel) throws SQLException {
        String sql = "SELECT * FROM cuartel WHERE id_cuartel = ?";
        ResultSet rs = ejecutarSeleccion(sql, idCuartel);
        if (rs.next()) {
            return mapearCuartel(rs);
        }
        return null;
    }

    public List<Cuartel> obtenerTodosCuarteles() throws SQLException {
        List<Cuartel> cuarteles = new ArrayList<>();
        String sql = "SELECT * FROM cuartel";
        ResultSet rs = ejecutarSeleccion(sql);
        while (rs.next()) {
            cuarteles.add(mapearCuartel(rs));
        }
        return cuarteles;
    }

    public void actualizarCuartel(Cuartel cuartel) throws SQLException {
        String sql = "UPDATE cuartel SET nombre = ?, localizacion = ?, nmaximo = ? WHERE id_cuartel = ?";
        ejecutarModificacion(sql, cuartel.getNombre(), cuartel.getLocalizacion(), cuartel.getNmaximo(), cuartel.getIdCuartel());
    }

    public void eliminarCuartel(int idCuartel) throws SQLException {
        String sql = "DELETE FROM cuartel WHERE id_cuartel = ?";
        ejecutarModificacion(sql, idCuartel);
    }

    private Cuartel mapearCuartel(ResultSet rs) throws SQLException {
        Cuartel cuartel = new Cuartel();
        cuartel.setIdCuartel(rs.getInt("id_cuartel"));
        cuartel.setNombre(rs.getString("nombre"));
        cuartel.setLocalizacion(rs.getString("localizacion"));
        cuartel.setNmaximo(rs.getInt("nmaximo"));
        return cuartel;
    }

    @Override
    public void cerrar() throws SQLException {
        if (conexion != null && !conexion.isClosed()) {
            conexion.close();
        }
    }
}
