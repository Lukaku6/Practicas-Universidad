package baseDatos;

import aplicacion.TrabajadorBusqueda;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

/**
 * DAO especializado para búsqueda unificada de trabajadores.
 * Busca simultáneamente en todas las tablas de personal:
 * soldado, medico, mecanico y cocinero.
 * 
 * Implementa búsqueda SQL con UNION para eficiencia.
 */
public class DAOBusquedaTrabajadores extends AbstractDAO {

    public DAOBusquedaTrabajadores(Connection conexion) {
        super(conexion);
    }

    /**
     * Busca trabajadores por ID, nombre o ambos.
     * Retorna un List de TrabajadorBusqueda con los campos: ID, Nombre, Fecha Ingreso, Rol.
     * 
     * @param idTrabajador ID a buscar (puede ser null)
     * @param nombre Nombre a buscar (puede ser null)
     * @return Lista de trabajadores encontrados
     * @throws SQLException si hay error en la BD
     */
    public List<TrabajadorBusqueda> buscarTrabajadores(Integer idTrabajador, String nombre) throws SQLException {
        List<TrabajadorBusqueda> trabajadores = new ArrayList<>();
        
        // Construir consulta SQL con UNION de todas las tablas
        StringBuilder sql = new StringBuilder();
        sql.append("(SELECT id_soldado AS id, nombre, fecha_ingreso AS fecha, 'Soldado' AS rol ")
           .append("FROM soldado WHERE fecha_salida IS NULL ");
        
        sql.append("UNION ALL ")
           .append("SELECT id_medico, nombre, fecha_ingreso, 'Médico' ")
           .append("FROM medico WHERE fecha_salida IS NULL ")
        
           .append("UNION ALL ")
           .append("SELECT id_mecanico, nombre, fecha_ingreso, 'Mecánico' ")
           .append("FROM mecanico WHERE fecha_salida IS NULL ")
        
           .append("UNION ALL ")
           .append("SELECT id_cocinero, nombre, fecha_ingreso, 'Cocinero' ")
           .append("FROM cocinero WHERE fecha_salida IS NULL ")
           .append(") AS todos_trabajadores ");
        
        // Aplicar filtros WHERE según parámetros
        if (idTrabajador != null || (nombre != null && !nombre.trim().isEmpty())) {
            sql.insert(0, "SELECT * FROM ");
            sql.append("WHERE ");
            
            boolean needAnd = false;
            
            if (idTrabajador != null) {
                sql.append("id = ?");
                needAnd = true;
            }
            
            if (nombre != null && !nombre.trim().isEmpty()) {
                if (needAnd) {
                    sql.append(" OR ");
                }
                sql.append("nombre ILIKE ?");
            }
            
            sql.append(" ORDER BY nombre");
        } else {
            sql.insert(0, "SELECT * FROM ");
            sql.append("ORDER BY nombre");
        }
        
        // Ejecutar consulta
        try {
            ResultSet rs = ejecutarSeleccionConParametros(sql.toString(), idTrabajador, nombre);
            
            while (rs.next()) {
                int id = rs.getInt("id");
                String nombreTrabajador = rs.getString("nombre");
                java.sql.Date fechaSql = rs.getDate("fecha");
                java.util.Date fecha = (fechaSql != null) ? new java.util.Date(fechaSql.getTime()) : null;
                String rol = rs.getString("rol");
                
                trabajadores.add(new TrabajadorBusqueda(id, nombreTrabajador, fecha, rol));
            }
        } catch (SQLException e) {
            System.err.println("Error en búsqueda de trabajadores: " + e.getMessage());
            throw e;
        }
        
        return trabajadores;
    }

    /**
     * Método auxiliar para ejecutar la consulta con UNION y parámetros variables.
     * Maneja correctamente el seteo de parámetros según lo que se proporcionó.
     */
    private ResultSet ejecutarSeleccionConParametros(String sql, Integer idTrabajador, String nombre) throws SQLException {
        java.sql.PreparedStatement stmt = conexion.prepareStatement(sql);
        int paramIndex = 1;
        
        if (idTrabajador != null) {
            stmt.setInt(paramIndex++, idTrabajador);
        }
        
        if (nombre != null && !nombre.trim().isEmpty()) {
            stmt.setString(paramIndex++, "%" + nombre + "%");
        }
        
        return stmt.executeQuery();
    }

    @Override
    public void cerrar() throws SQLException {
        // La conexión es compartida; no la cerramos aquí
    }
}
