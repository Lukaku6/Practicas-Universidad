package baseDatos;

import aplicacion.Soldado;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class DAOSoldados extends AbstractDAO {

    public DAOSoldados(Connection conexion) {
        super(conexion);
    }

    public void crearSoldado(Soldado soldado) throws SQLException {
        String sql = "INSERT INTO soldado (id_soldado, nombre, fecha_ingreso, rango, disponibilidad, tipo_combate, ser_comandante, fecha_salida, id_cuartel) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)";
        ejecutarModificacion(sql, soldado.getIdSoldado(), soldado.getNombre(), new java.sql.Date(soldado.getFechaIngreso().getTime()), soldado.getRango(), soldado.isDisponibilidad(), soldado.getTipoCombate(), soldado.getSerComandante(), soldado.getFechaSalida() != null ? new java.sql.Date(soldado.getFechaSalida().getTime()) : null, soldado.getIdCuartel());
    }

    public Soldado obtenerSoldado(int idSoldado) throws SQLException {
        String sql = "SELECT * FROM soldado WHERE id_soldado = ?";
        ResultSet rs = ejecutarSeleccion(sql, idSoldado);
        if (rs.next()) {
            return mapearSoldado(rs);
        }
        return null;
    }

    public List<Soldado> obtenerTodosSoldados() throws SQLException {
        List<Soldado> soldados = new ArrayList<>();
        String sql = "SELECT * FROM soldado";
        ResultSet rs = ejecutarSeleccion(sql);
        while (rs.next()) {
            soldados.add(mapearSoldado(rs));
        }
        return soldados;
    }

    public List<Soldado> obtenerSoldadosPorCuartel(int idCuartel) throws SQLException {
        List<Soldado> soldados = new ArrayList<>();
        String sql = "SELECT * FROM soldado WHERE id_cuartel = ?";
        ResultSet rs = ejecutarSeleccion(sql, idCuartel);
        while (rs.next()) {
            soldados.add(mapearSoldado(rs));
        }
        return soldados;
    }

    public void actualizarSoldado(Soldado soldado) throws SQLException {
        String sql = "UPDATE soldado SET nombre = ?, fecha_ingreso = ?, rango = ?, disponibilidad = ?, tipo_combate = ?, ser_comandante = ?, fecha_salida = ?, id_cuartel = ? WHERE id_soldado = ?";
        ejecutarModificacion(sql, soldado.getNombre(), new java.sql.Date(soldado.getFechaIngreso().getTime()), soldado.getRango(), soldado.isDisponibilidad(), soldado.getTipoCombate(), soldado.getSerComandante(), soldado.getFechaSalida() != null ? new java.sql.Date(soldado.getFechaSalida().getTime()) : null, soldado.getIdCuartel(), soldado.getIdSoldado());
    }

    public void eliminarSoldado(int idSoldado) throws SQLException {
        String sql = "DELETE FROM soldado WHERE id_soldado = ?";
        ejecutarModificacion(sql, idSoldado);
    }

    private Soldado mapearSoldado(ResultSet rs) throws SQLException {
        Soldado soldado = new Soldado();
        soldado.setIdSoldado(rs.getInt("id_soldado"));
        soldado.setNombre(rs.getString("nombre"));
        java.sql.Date fechaIngreso = rs.getDate("fecha_ingreso");
        if (fechaIngreso != null) {
            soldado.setFechaIngreso(new java.util.Date(fechaIngreso.getTime()));
        }
        soldado.setRango(rs.getInt("rango"));
        soldado.setDisponibilidad(rs.getBoolean("disponibilidad"));
        soldado.setTipoCombate(rs.getString("tipo_combate"));
        soldado.setSerComandante(rs.getInt("ser_comandante") > 0 ? rs.getInt("ser_comandante") : null);
        java.sql.Date fechaSalida = rs.getDate("fecha_salida");
        if (fechaSalida != null) {
            soldado.setFechaSalida(new java.util.Date(fechaSalida.getTime()));
        }
        soldado.setIdCuartel(rs.getInt("id_cuartel"));
        return soldado;
    }

    public List<Soldado> buscarSoldadosParaMision(String busqueda, Integer rangoMinimoMision) throws SQLException {
        List<Soldado> soldados = new ArrayList<>();
        String termino = busqueda != null ? busqueda.trim() : "";
        boolean filtrar = !termino.isEmpty();

        StringBuilder sql = new StringBuilder(
            "SELECT * FROM soldado " +
            "WHERE disponibilidad = true " +
            "AND fecha_salida IS NULL "
        );

        List<Object> params = new ArrayList<>();
        if (rangoMinimoMision != null) {
            sql.append("AND rango >= ? ");
            params.add(rangoMinimoMision);
        }

        if (filtrar) {
            sql.append("AND (CAST(id_soldado AS TEXT) = ? OR nombre ILIKE ? OR CAST(rango AS TEXT) ILIKE ? OR tipo_combate ILIKE ?) ");
            params.add(termino);
            params.add("%" + termino + "%");
            params.add("%" + termino + "%");
            params.add("%" + termino + "%");
        }

        sql.append("ORDER BY rango DESC, nombre ASC");

        ResultSet rs = ejecutarSeleccion(sql.toString(), params.toArray());
        while (rs.next()) {
            soldados.add(mapearSoldado(rs));
        }
        return soldados;
    }

    public boolean marcarNoDisponibleSiDisponible(int idSoldado) throws SQLException {
        String sql = "UPDATE soldado SET disponibilidad = false WHERE id_soldado = ? AND disponibilidad = true AND fecha_salida IS NULL";
        return ejecutarModificacion(sql, idSoldado) == 1;
    }

    @Override
    public void cerrar() throws SQLException {
        if (conexion != null && !conexion.isClosed()) {
            conexion.close();
        }
    }
}
