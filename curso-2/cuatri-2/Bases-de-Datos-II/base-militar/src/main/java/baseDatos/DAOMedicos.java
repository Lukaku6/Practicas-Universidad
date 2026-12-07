package baseDatos;

import aplicacion.Medico;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

/**
 * DAO para operaciones sobre la tabla medico.
 * Permite CRUD y búsquedas de médicos.
 */
public class DAOMedicos extends AbstractDAO {

    public DAOMedicos(Connection conexion) {
        super(conexion);
    }

    /**
     * Inserta un nuevo médico en la base de datos.
     */
    public void crearMedico(Medico medico) throws SQLException {
        String sql = "INSERT INTO medico (id_medico, nombre, fecha_ingreso, especializacion, cuartel, fecha_salida, correo_medico, contraseña_medico) " +
                     "VALUES (?, ?, ?, ?, ?, ?, ?, ?)";
        ejecutarModificacion(sql,
            medico.getIdMedico(),
            medico.getNombre(),
            medico.getFechaIngreso() != null ? new java.sql.Date(medico.getFechaIngreso().getTime()) : null,
            medico.getEspecializacion(),
            medico.getCuartel(),
            medico.getFechaSalida() != null ? new java.sql.Date(medico.getFechaSalida().getTime()) : null,
            medico.getCorreoMedico(),
            medico.getContraseñaMedico()
        );
    }

    /**
     * Obtiene un médico por su ID.
     */
    public Medico obtenerMedico(int idMedico) throws SQLException {
        String sql = "SELECT * FROM medico WHERE id_medico = ?";
        ResultSet rs = ejecutarSeleccion(sql, idMedico);
        if (rs.next()) {
            return mapearMedico(rs);
        }
        return null;
    }

    /**
     * Obtiene todos los médicos activos (sin fecha de salida).
     */
    public List<Medico> obtenerTodosMedicos() throws SQLException {
        List<Medico> medicos = new ArrayList<>();
        String sql = "SELECT * FROM medico WHERE fecha_salida IS NULL ORDER BY nombre";
        ResultSet rs = ejecutarSeleccion(sql);
        while (rs.next()) {
            medicos.add(mapearMedico(rs));
        }
        return medicos;
    }

    /**
     * Busca médicos por ID o nombre (búsqueda combinada).
     * Si solo se proporciona el nombre, busca por ILIKE.
     * Si solo se proporciona ID, busca por ID exacto.
     */
    public List<Medico> buscarMedicos(Integer idMedico, String nombre) throws SQLException {
        List<Medico> medicos = new ArrayList<>();
        String sql;
        
        if (idMedico != null && nombre != null && !nombre.trim().isEmpty()) {
            // Búsqueda por ID y nombre
            sql = "SELECT * FROM medico WHERE (id_medico = ? OR nombre ILIKE ?) AND fecha_salida IS NULL ORDER BY nombre";
            ResultSet rs = ejecutarSeleccion(sql, idMedico, "%" + nombre + "%");
            while (rs.next()) {
                medicos.add(mapearMedico(rs));
            }
        } else if (idMedico != null) {
            // Búsqueda solo por ID
            sql = "SELECT * FROM medico WHERE id_medico = ? AND fecha_salida IS NULL";
            ResultSet rs = ejecutarSeleccion(sql, idMedico);
            if (rs.next()) {
                medicos.add(mapearMedico(rs));
            }
        } else if (nombre != null && !nombre.trim().isEmpty()) {
            // Búsqueda solo por nombre
            sql = "SELECT * FROM medico WHERE nombre ILIKE ? AND fecha_salida IS NULL ORDER BY nombre";
            ResultSet rs = ejecutarSeleccion(sql, "%" + nombre + "%");
            while (rs.next()) {
                medicos.add(mapearMedico(rs));
            }
        } else {
            // Sin parámetros, devolver todos
            medicos = obtenerTodosMedicos();
        }
        
        return medicos;
    }

    /**
     * Obtiene médicos por cuartel.
     */
    public List<Medico> obtenerMedicosPorCuartel(int idCuartel) throws SQLException {
        List<Medico> medicos = new ArrayList<>();
        String sql = "SELECT * FROM medico WHERE cuartel = ? AND fecha_salida IS NULL ORDER BY nombre";
        ResultSet rs = ejecutarSeleccion(sql, idCuartel);
        while (rs.next()) {
            medicos.add(mapearMedico(rs));
        }
        return medicos;
    }

    /**
     * Actualiza un médico existente.
     */
    public void actualizarMedico(Medico medico) throws SQLException {
        String sql = "UPDATE medico SET nombre = ?, fecha_ingreso = ?, especializacion = ?, cuartel = ?, " +
                     "fecha_salida = ?, correo_medico = ?, contraseña_medico = ? WHERE id_medico = ?";
        ejecutarModificacion(sql,
            medico.getNombre(),
            medico.getFechaIngreso() != null ? new java.sql.Date(medico.getFechaIngreso().getTime()) : null,
            medico.getEspecializacion(),
            medico.getCuartel(),
            medico.getFechaSalida() != null ? new java.sql.Date(medico.getFechaSalida().getTime()) : null,
            medico.getCorreoMedico(),
            medico.getContraseñaMedico(),
            medico.getIdMedico()
        );
    }

    /**
     * Elimina un médico (lógicamente, marcando fecha de salida).
     */
    public void eliminarMedico(int idMedico) throws SQLException {
        String sql = "UPDATE medico SET fecha_salida = CURRENT_DATE WHERE id_medico = ? AND fecha_salida IS NULL";
        ejecutarModificacion(sql, idMedico);
    }

    /**
     * Mapea una fila ResultSet a un objeto Medico.
     */
    private Medico mapearMedico(ResultSet rs) throws SQLException {
        Medico medico = new Medico();
        medico.setIdMedico(rs.getInt("id_medico"));
        medico.setNombre(rs.getString("nombre"));
        
        java.sql.Date fechaIngreso = rs.getDate("fecha_ingreso");
        if (fechaIngreso != null) {
            medico.setFechaIngreso(new java.util.Date(fechaIngreso.getTime()));
        }
        
        medico.setEspecializacion(rs.getString("especializacion"));
        medico.setCuartel(rs.getInt("cuartel"));
        
        java.sql.Date fechaSalida = rs.getDate("fecha_salida");
        if (fechaSalida != null) {
            medico.setFechaSalida(new java.util.Date(fechaSalida.getTime()));
        }
        
        medico.setCorreoMedico(rs.getString("correo_medico"));
        medico.setContraseñaMedico(rs.getString("contraseña_medico"));
        
        return medico;
    }

    @Override
    public void cerrar() throws SQLException {
        // La conexión es compartida; no la cerramos aquí
    }
}
