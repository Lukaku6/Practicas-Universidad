package baseDatos;

import aplicacion.Mision;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class DAOMisiones extends AbstractDAO {

    public DAOMisiones(Connection conexion) {
        super(conexion);
    }

    public void crearMision(Mision mision) throws SQLException {
        // Obtener el siguiente ID disponible 
        int nextId;
        ResultSet rsMax = ejecutarSeleccion("SELECT COALESCE(MAX(id_mision), 0) + 1 AS next_id FROM mision");
        if (rsMax.next()) {
            nextId = rsMax.getInt("next_id");
        } else {
            nextId = 1;
        }
        mision.setIdMision(nextId);
        String sql = "INSERT INTO mision (id_mision, nombre, fecha, rango, estado, objetivo) VALUES (?, ?, ?, ?, ?, ?)";
        ejecutarModificacion(sql, mision.getIdMision(), mision.getNombre(), new java.sql.Date(mision.getFecha().getTime()), mision.getRango(), mision.getEstado(), mision.getObjetivo());
    }

    public Mision obtenerMision(int idMision) throws SQLException {
        String sql = "SELECT * FROM mision WHERE id_mision = ?";
        ResultSet rs = ejecutarSeleccion(sql, idMision);
        if (rs.next()) {
            return mapearMision(rs);
        }
        return null;
    }

    public List<Mision> obtenerTodasMisiones() throws SQLException {
        List<Mision> misiones = new ArrayList<>();
        String sql = "SELECT * FROM mision ORDER BY fecha DESC, id_mision DESC";
        ResultSet rs = ejecutarSeleccion(sql);
        while (rs.next()) {
            misiones.add(mapearMision(rs));
        }
        return misiones;
    }

    public void actualizarMision(Mision mision) throws SQLException {
        String sql = "UPDATE mision SET nombre = ?, fecha = ?, rango = ?, estado = ?, objetivo = ? WHERE id_mision = ?";
        ejecutarModificacion(sql, mision.getNombre(), new java.sql.Date(mision.getFecha().getTime()), mision.getRango(), mision.getEstado(), mision.getObjetivo(), mision.getIdMision());
    }

    public void eliminarMision(int idMision) throws SQLException {
        String sql = "DELETE FROM mision WHERE id_mision = ?";
        ejecutarModificacion(sql, idMision);
    }

    private Mision mapearMision(ResultSet rs) throws SQLException {
        Mision mision = new Mision();
        mision.setIdMision(rs.getInt("id_mision"));
        mision.setNombre(rs.getString("nombre"));
        java.sql.Date fecha = rs.getDate("fecha");
        if (fecha != null) {
            mision.setFecha(new java.util.Date(fecha.getTime()));
        }
        mision.setRango(rs.getInt("rango"));
        mision.setEstado(rs.getString("estado"));
        mision.setObjetivo(rs.getString("objetivo"));
        return mision;
    }

    public List<Mision> consultarMisionesDinamico(String busqueda) throws SQLException {
        List<Mision> misiones = new ArrayList<>();
        String termino = busqueda != null ? busqueda.trim() : "";
        if (termino.isEmpty()) {
            return obtenerTodasMisiones();
        }

        String sql = "SELECT * FROM mision WHERE CAST(id_mision AS TEXT) LIKE ? OR nombre ILIKE ? ORDER BY fecha DESC";
        ResultSet rs = ejecutarSeleccion(sql, "%" + termino + "%", "%" + termino + "%");
        while (rs.next()) {
            misiones.add(mapearMision(rs));
        }
        return misiones;
    }

    public List<Mision> buscarMisiones(Integer idMision, String nombre, java.util.Date fecha) throws SQLException {
        List<Mision> misiones = new ArrayList<>();
        StringBuilder sql = new StringBuilder("SELECT * FROM mision WHERE 1=1");
        ArrayList<Object> params = new ArrayList<>();

        if (idMision != null) {
            sql.append(" AND id_mision = ?");
            params.add(idMision);
        }

        if (nombre != null && !nombre.trim().isEmpty()) {
            sql.append(" AND nombre ILIKE ?");
            params.add("%" + nombre + "%");
        }

        if (fecha != null) {
            sql.append(" AND fecha = ?");
            params.add(new java.sql.Date(fecha.getTime()));
        }

        sql.append(" ORDER BY fecha DESC");

        ResultSet rs = ejecutarSeleccion(sql.toString(), params.toArray());
        while (rs.next()) {
            misiones.add(mapearMision(rs));
        }
        return misiones;
    }

    @Override
    public void cerrar() throws SQLException {
        if (conexion != null && !conexion.isClosed()) {
            conexion.close();
        }
    }
}
