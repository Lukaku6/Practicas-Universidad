package baseDatos;

import aplicacion.Cocinero;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

/**
 * DAO para operaciones sobre la tabla cocinero.
 * Permite CRUD y búsquedas de cocineros.
 */
public class DAOCocineros extends AbstractDAO {

    public DAOCocineros(Connection conexion) {
        super(conexion);
    }

    /**
     * Inserta un nuevo cocinero en la base de datos.
     */
    public void crearCocinero(Cocinero cocinero) throws SQLException {
        String sql = "INSERT INTO cocinero (id_cocinero, nombre, fecha_ingreso, especialidad, cuartel, fecha_salida, correo_cocinero, contraseña_cocinero) " +
                     "VALUES (?, ?, ?, ?, ?, ?, ?, ?)";
        ejecutarModificacion(sql,
            cocinero.getIdCocinero(),
            cocinero.getNombre(),
            cocinero.getFechaIngreso() != null ? new java.sql.Date(cocinero.getFechaIngreso().getTime()) : null,
            cocinero.getEspecialidad(),
            cocinero.getCuartel(),
            cocinero.getFechaSalida() != null ? new java.sql.Date(cocinero.getFechaSalida().getTime()) : null,
            cocinero.getCorreoCocinero(),
            cocinero.getContraseñaCocinero()
        );
    }

    /**
     * Obtiene un cocinero por su ID.
     */
    public Cocinero obtenerCocinero(int idCocinero) throws SQLException {
        String sql = "SELECT * FROM cocinero WHERE id_cocinero = ?";
        ResultSet rs = ejecutarSeleccion(sql, idCocinero);
        if (rs.next()) {
            return mapearCocinero(rs);
        }
        return null;
    }

    /**
     * Obtiene todos los cocineros activos (sin fecha de salida).
     */
    public List<Cocinero> obtenerTodosCocineros() throws SQLException {
        List<Cocinero> cocineros = new ArrayList<>();
        String sql = "SELECT * FROM cocinero WHERE fecha_salida IS NULL ORDER BY nombre";
        ResultSet rs = ejecutarSeleccion(sql);
        while (rs.next()) {
            cocineros.add(mapearCocinero(rs));
        }
        return cocineros;
    }

    /**
     * Busca cocineros por ID o nombre (búsqueda combinada).
     */
    public List<Cocinero> buscarCocineros(Integer idCocinero, String nombre) throws SQLException {
        List<Cocinero> cocineros = new ArrayList<>();
        String sql;
        
        if (idCocinero != null && nombre != null && !nombre.trim().isEmpty()) {
            // Búsqueda por ID y nombre
            sql = "SELECT * FROM cocinero WHERE (id_cocinero = ? OR nombre ILIKE ?) AND fecha_salida IS NULL ORDER BY nombre";
            ResultSet rs = ejecutarSeleccion(sql, idCocinero, "%" + nombre + "%");
            while (rs.next()) {
                cocineros.add(mapearCocinero(rs));
            }
        } else if (idCocinero != null) {
            // Búsqueda solo por ID
            sql = "SELECT * FROM cocinero WHERE id_cocinero = ? AND fecha_salida IS NULL";
            ResultSet rs = ejecutarSeleccion(sql, idCocinero);
            if (rs.next()) {
                cocineros.add(mapearCocinero(rs));
            }
        } else if (nombre != null && !nombre.trim().isEmpty()) {
            // Búsqueda solo por nombre
            sql = "SELECT * FROM cocinero WHERE nombre ILIKE ? AND fecha_salida IS NULL ORDER BY nombre";
            ResultSet rs = ejecutarSeleccion(sql, "%" + nombre + "%");
            while (rs.next()) {
                cocineros.add(mapearCocinero(rs));
            }
        } else {
            // Sin parámetros, devolver todos
            cocineros = obtenerTodosCocineros();
        }
        
        return cocineros;
    }

    /**
     * Obtiene cocineros por cuartel.
     */
    public List<Cocinero> obtenerCocineroPorCuartel(int idCuartel) throws SQLException {
        List<Cocinero> cocineros = new ArrayList<>();
        String sql = "SELECT * FROM cocinero WHERE cuartel = ? AND fecha_salida IS NULL ORDER BY nombre";
        ResultSet rs = ejecutarSeleccion(sql, idCuartel);
        while (rs.next()) {
            cocineros.add(mapearCocinero(rs));
        }
        return cocineros;
    }

    /**
     * Actualiza un cocinero existente.
     */
    public void actualizarCocinero(Cocinero cocinero) throws SQLException {
        String sql = "UPDATE cocinero SET nombre = ?, fecha_ingreso = ?, especialidad = ?, cuartel = ?, " +
                     "fecha_salida = ?, correo_cocinero = ?, contraseña_cocinero = ? WHERE id_cocinero = ?";
        ejecutarModificacion(sql,
            cocinero.getNombre(),
            cocinero.getFechaIngreso() != null ? new java.sql.Date(cocinero.getFechaIngreso().getTime()) : null,
            cocinero.getEspecialidad(),
            cocinero.getCuartel(),
            cocinero.getFechaSalida() != null ? new java.sql.Date(cocinero.getFechaSalida().getTime()) : null,
            cocinero.getCorreoCocinero(),
            cocinero.getContraseñaCocinero(),
            cocinero.getIdCocinero()
        );
    }

    /**
     * Elimina un cocinero (lógicamente, marcando fecha de salida).
     */
    public void eliminarCocinero(int idCocinero) throws SQLException {
        String sql = "UPDATE cocinero SET fecha_salida = CURRENT_DATE WHERE id_cocinero = ? AND fecha_salida IS NULL";
        ejecutarModificacion(sql, idCocinero);
    }

    /**
     * Mapea una fila ResultSet a un objeto Cocinero.
     */
    private Cocinero mapearCocinero(ResultSet rs) throws SQLException {
        Cocinero cocinero = new Cocinero();
        cocinero.setIdCocinero(rs.getInt("id_cocinero"));
        cocinero.setNombre(rs.getString("nombre"));
        
        java.sql.Date fechaIngreso = rs.getDate("fecha_ingreso");
        if (fechaIngreso != null) {
            cocinero.setFechaIngreso(new java.util.Date(fechaIngreso.getTime()));
        }
        
        cocinero.setEspecialidad(rs.getString("especialidad"));
        cocinero.setCuartel(rs.getInt("cuartel"));
        
        java.sql.Date fechaSalida = rs.getDate("fecha_salida");
        if (fechaSalida != null) {
            cocinero.setFechaSalida(new java.util.Date(fechaSalida.getTime()));
        }
        
        cocinero.setCorreoCocinero(rs.getString("correo_cocinero"));
        cocinero.setContraseñaCocinero(rs.getString("contraseña_cocinero"));
        
        return cocinero;
    }

    @Override
    public void cerrar() throws SQLException {
        // La conexión es compartida; no la cerramos aquí
    }
}
