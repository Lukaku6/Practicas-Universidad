package baseDatos;

import aplicacion.Mecanico;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

/**
 * DAO para operaciones sobre la tabla mecanico.
 * Permite CRUD y búsquedas de mecánicos.
 */
public class DAOMecanicos extends AbstractDAO {

    public DAOMecanicos(Connection conexion) {
        super(conexion);
    }

    /**
     * Inserta un nuevo mecánico en la base de datos.
     */
    public void crearMecanico(Mecanico mecanico) throws SQLException {
        String sql = "INSERT INTO mecanico (id_mecanico, nombre, fecha_ingreso, vehiculo, cuartel, fecha_salida, correo_mecanico, contraseña_mecanico) " +
                     "VALUES (?, ?, ?, ?, ?, ?, ?, ?)";
        ejecutarModificacion(sql,
            mecanico.getIdMecanico(),
            mecanico.getNombre(),
            mecanico.getFechaIngreso() != null ? new java.sql.Date(mecanico.getFechaIngreso().getTime()) : null,
            mecanico.getVehiculo(),
            mecanico.getCuartel(),
            mecanico.getFechaSalida() != null ? new java.sql.Date(mecanico.getFechaSalida().getTime()) : null,
            mecanico.getCorreoMecanico(),
            mecanico.getContraseñaMecanico()
        );
    }

    /**
     * Obtiene un mecánico por su ID.
     */
    public Mecanico obtenerMecanico(int idMecanico) throws SQLException {
        String sql = "SELECT * FROM mecanico WHERE id_mecanico = ?";
        ResultSet rs = ejecutarSeleccion(sql, idMecanico);
        if (rs.next()) {
            return mapearMecanico(rs);
        }
        return null;
    }

    /**
     * Obtiene todos los mecánicos activos (sin fecha de salida).
     */
    public List<Mecanico> obtenerTodosMecanicos() throws SQLException {
        List<Mecanico> mecanicos = new ArrayList<>();
        String sql = "SELECT * FROM mecanico WHERE fecha_salida IS NULL ORDER BY nombre";
        ResultSet rs = ejecutarSeleccion(sql);
        while (rs.next()) {
            mecanicos.add(mapearMecanico(rs));
        }
        return mecanicos;
    }

    /**
     * Busca mecánicos por ID o nombre (búsqueda combinada).
     */
    public List<Mecanico> buscarMecanicos(Integer idMecanico, String nombre) throws SQLException {
        List<Mecanico> mecanicos = new ArrayList<>();
        String sql;
        
        if (idMecanico != null && nombre != null && !nombre.trim().isEmpty()) {
            // Búsqueda por ID y nombre
            sql = "SELECT * FROM mecanico WHERE (id_mecanico = ? OR nombre ILIKE ?) AND fecha_salida IS NULL ORDER BY nombre";
            ResultSet rs = ejecutarSeleccion(sql, idMecanico, "%" + nombre + "%");
            while (rs.next()) {
                mecanicos.add(mapearMecanico(rs));
            }
        } else if (idMecanico != null) {
            // Búsqueda solo por ID
            sql = "SELECT * FROM mecanico WHERE id_mecanico = ? AND fecha_salida IS NULL";
            ResultSet rs = ejecutarSeleccion(sql, idMecanico);
            if (rs.next()) {
                mecanicos.add(mapearMecanico(rs));
            }
        } else if (nombre != null && !nombre.trim().isEmpty()) {
            // Búsqueda solo por nombre
            sql = "SELECT * FROM mecanico WHERE nombre ILIKE ? AND fecha_salida IS NULL ORDER BY nombre";
            ResultSet rs = ejecutarSeleccion(sql, "%" + nombre + "%");
            while (rs.next()) {
                mecanicos.add(mapearMecanico(rs));
            }
        } else {
            // Sin parámetros, devolver todos
            mecanicos = obtenerTodosMecanicos();
        }
        
        return mecanicos;
    }

    /**
     * Obtiene mecánicos por cuartel.
     */
    public List<Mecanico> obtenerMecanicosPorCuartel(int idCuartel) throws SQLException {
        List<Mecanico> mecanicos = new ArrayList<>();
        String sql = "SELECT * FROM mecanico WHERE cuartel = ? AND fecha_salida IS NULL ORDER BY nombre";
        ResultSet rs = ejecutarSeleccion(sql, idCuartel);
        while (rs.next()) {
            mecanicos.add(mapearMecanico(rs));
        }
        return mecanicos;
    }

    /**
     * Actualiza un mecánico existente.
     */
    public void actualizarMecanico(Mecanico mecanico) throws SQLException {
        String sql = "UPDATE mecanico SET nombre = ?, fecha_ingreso = ?, vehiculo = ?, cuartel = ?, " +
                     "fecha_salida = ?, correo_mecanico = ?, contraseña_mecanico = ? WHERE id_mecanico = ?";
        ejecutarModificacion(sql,
            mecanico.getNombre(),
            mecanico.getFechaIngreso() != null ? new java.sql.Date(mecanico.getFechaIngreso().getTime()) : null,
            mecanico.getVehiculo(),
            mecanico.getCuartel(),
            mecanico.getFechaSalida() != null ? new java.sql.Date(mecanico.getFechaSalida().getTime()) : null,
            mecanico.getCorreoMecanico(),
            mecanico.getContraseñaMecanico(),
            mecanico.getIdMecanico()
        );
    }

    /**
     * Elimina un mecánico (lógicamente, marcando fecha de salida).
     */
    public void eliminarMecanico(int idMecanico) throws SQLException {
        String sql = "UPDATE mecanico SET fecha_salida = CURRENT_DATE WHERE id_mecanico = ? AND fecha_salida IS NULL";
        ejecutarModificacion(sql, idMecanico);
    }

    /**
     * Mapea una fila ResultSet a un objeto Mecanico.
     */
    private Mecanico mapearMecanico(ResultSet rs) throws SQLException {
        Mecanico mecanico = new Mecanico();
        mecanico.setIdMecanico(rs.getInt("id_mecanico"));
        mecanico.setNombre(rs.getString("nombre"));
        
        java.sql.Date fechaIngreso = rs.getDate("fecha_ingreso");
        if (fechaIngreso != null) {
            mecanico.setFechaIngreso(new java.util.Date(fechaIngreso.getTime()));
        }
        
        mecanico.setVehiculo(rs.getString("vehiculo"));
        mecanico.setCuartel(rs.getInt("cuartel"));
        
        java.sql.Date fechaSalida = rs.getDate("fecha_salida");
        if (fechaSalida != null) {
            mecanico.setFechaSalida(new java.util.Date(fechaSalida.getTime()));
        }
        
        mecanico.setCorreoMecanico(rs.getString("correo_mecanico"));
        mecanico.setContraseñaMecanico(rs.getString("contraseña_mecanico"));
        
        return mecanico;
    }

    @Override
    public void cerrar() throws SQLException {
        // La conexión es compartida; no la cerramos aquí
    }
}
