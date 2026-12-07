package baseDatos;

import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

/**
 * DAO para la búsqueda unificada de trabajadores (Soldados, Médicos, Mecánicos).
 *
 * Seguridad: usa PreparedStatement en todos los casos → sin riesgo de inyección SQL.
 * Devuelve filas [ID(int), Nombre(String), Fecha(String), Rol(String)] listas para
 * el modelo de tabla de VMain.
 */
public class DAOMedicoSoldado extends AbstractDAO {

    public DAOMedicoSoldado(Connection conexion) {
        super(conexion);
    }

    /**
     * Busca trabajadores de los tres tipos filtrando opcionalmente por ID exacto
     * y/o fragmento de nombre (ILIKE).
     *
     * Si ambos parámetros son nulos/vacíos se devuelven todos los registros.
     *
     * @param id     ID exacto; null para ignorar.
     * @param nombre Fragmento de nombre; null o "" para ignorar.
     * @return Lista de Object[] con: [ID, Nombre, Fecha, Rol]
     */
    public List<Object[]> buscarTrabajadores(Integer id, String nombre) throws SQLException {

        boolean filtrarId     = (id != null);
        boolean filtrarNombre = (nombre != null && !nombre.trim().isEmpty());
        String  likeNombre    = filtrarNombre ? "%" + nombre.trim() + "%" : null;

        /*
         * Nota sobre la columna FK "cuartel":
         *   - tabla soldado  → columna id_cuartel
         *   - tabla medico   → columna cuartel  (nombre real en el esquema)
         *   - tabla mecanico → columna cuartel  (nombre real en el esquema)
         *
         * La UNION no expone columnas de cuartel; sólo ID, nombre, fecha y rol.
         */
        String sql =
            // Soldados
            "SELECT id_soldado  AS id, nombre, fecha_ingreso AS fecha, 'Soldado'  AS rol"
          + " FROM soldado"
          + construirWhere("id_soldado", filtrarId, filtrarNombre)
          + " UNION ALL "
            // Médicos
          + "SELECT id_medico   AS id, nombre, fecha_ingreso AS fecha, 'Médico'   AS rol"
          + " FROM medico"
          + construirWhere("id_medico",  filtrarId, filtrarNombre)
          + " UNION ALL "
            // Mecánicos
          + "SELECT id_mecanico AS id, nombre, fecha_ingreso AS fecha, 'Mecánico' AS rol"
          + " FROM mecanico"
          + construirWhere("id_mecanico", filtrarId, filtrarNombre)
          + " ORDER BY id";

        // Construir parámetros (misma secuencia que los '?' de la query, ×3 subselects)
        List<Object> params = new ArrayList<>();
        for (int i = 0; i < 3; i++) {
            if (filtrarId)     params.add(id);
            if (filtrarNombre) params.add(likeNombre);
        }

        List<Object[]> resultado = new ArrayList<>();

        PreparedStatement stmt = conexion.prepareStatement(sql);
        for (int i = 0; i < params.size(); i++) {
            stmt.setObject(i + 1, params.get(i));
        }
        ResultSet rs = stmt.executeQuery();

        while (rs.next()) {
            Object[] fila = new Object[4];
            fila[0] = rs.getInt("id");
            fila[1] = rs.getString("nombre");
            java.sql.Date fecha = rs.getDate("fecha");
            fila[2] = (fecha != null) ? fecha.toString() : "";
            fila[3] = rs.getString("rol");
            resultado.add(fila);
        }
        return resultado;
    }

    /**
     * Devuelve los médicos que se pueden asignar a un soldado, filtrando por
     * ID, nombre y/o especialización. Usado por VMedicoSoldado.
     *
     * @return Lista de Object[] con: [ID, Nombre, Especialización]
     */
    public List<Object[]> buscarMedicos(Integer id, String nombre, String especializacion)
            throws SQLException {

        StringBuilder where = new StringBuilder();
        List<Object> params = new ArrayList<>();

        if (id != null) {
            where.append("id_medico = ?");
            params.add(id);
        }
        if (nombre != null && !nombre.trim().isEmpty()) {
            if (where.length() > 0) where.append(" AND ");
            where.append("nombre ILIKE ?");
            params.add("%" + nombre.trim() + "%");
        }
        if (especializacion != null && !especializacion.trim().isEmpty()) {
            if (where.length() > 0) where.append(" AND ");
            where.append("especializacion ILIKE ?");
            params.add("%" + especializacion.trim() + "%");
        }

        String sql = "SELECT id_medico, nombre, especializacion FROM medico"
                   + " WHERE fecha_salida IS NULL"
                   + (where.length() > 0 ? " AND " + where : "")
                   + " ORDER BY id_medico";

        PreparedStatement stmt = conexion.prepareStatement(sql);
        for (int i = 0; i < params.size(); i++) stmt.setObject(i + 1, params.get(i));

        List<Object[]> resultado = new ArrayList<>();
        ResultSet rs = stmt.executeQuery();
        while (rs.next()) {
            resultado.add(new Object[]{
                rs.getInt("id_medico"),
                rs.getString("nombre"),
                rs.getString("especializacion")
            });
        }
        return resultado;
    }

    /**
     * Devuelve los soldados que pueden recibir una asignación médica,
     * filtrando por ID y/o nombre.
     *
     * @return Lista de Object[] con: [ID, Nombre]
     */
    public List<Object[]> buscarSoldadosParaMedico(Integer id, String nombre)
            throws SQLException {

        StringBuilder where = new StringBuilder();
        List<Object> params = new ArrayList<>();

        if (id != null) {
            where.append("id_soldado = ?");
            params.add(id);
        }
        if (nombre != null && !nombre.trim().isEmpty()) {
            if (where.length() > 0) where.append(" AND ");
            where.append("nombre ILIKE ?");
            params.add("%" + nombre.trim() + "%");
        }

        String sql = "SELECT id_soldado, nombre FROM soldado"
                   + " WHERE fecha_salida IS NULL"
                   + (where.length() > 0 ? " AND " + where : "")
                   + " ORDER BY id_soldado";

        PreparedStatement stmt = conexion.prepareStatement(sql);
        for (int i = 0; i < params.size(); i++) stmt.setObject(i + 1, params.get(i));

        List<Object[]> resultado = new ArrayList<>();
        ResultSet rs = stmt.executeQuery();
        while (rs.next()) {
            resultado.add(new Object[]{
                rs.getInt("id_soldado"),
                rs.getString("nombre")
            });
        }
        return resultado;
    }

    /**
     * Asigna un médico a un soldado (tabla asignar_medico_soldado).
     * Lanza SQLException si la PK ya existe (asignación duplicada) o si el
     * médico ya tiene 3 soldados asignados (límite máximo).
     *
     * La validación del límite se realiza íntegramente en SQL mediante un
     * INSERT ... SELECT condicional: solo inserta si el COUNT actual < 3.
     */
    public void asignarMedicoASoldado(int idMedico, int idSoldado) throws SQLException {
        String sql =
            "INSERT INTO asignar_medico_soldado (id_medico, id_soldado) " +
            "SELECT ?, ? " +
            "WHERE (SELECT COUNT(*) FROM asignar_medico_soldado WHERE id_medico = ?) < 3";

        PreparedStatement stmt = conexion.prepareStatement(sql);
        stmt.setInt(1, idMedico);
        stmt.setInt(2, idSoldado);
        stmt.setInt(3, idMedico);

        int filasInsertadas = stmt.executeUpdate();
        if (filasInsertadas == 0) {
            throw new SQLException("El médico ya tiene 3 soldados asignados, que es el máximo permitido.");
        }
    }

    // -----------------------------------------------------------------------
    // Helpers privados
    // -----------------------------------------------------------------------

    /** Genera " WHERE campoId = ? AND nombre ILIKE ?" según los filtros activos. */
    private String construirWhere(String campoId, boolean filtrarId, boolean filtrarNombre) {
        if (!filtrarId && !filtrarNombre) return "";
        StringBuilder sb = new StringBuilder(" WHERE ");
        if (filtrarId) {
            sb.append(campoId).append(" = ?");
            if (filtrarNombre) sb.append(" AND ");
        }
        if (filtrarNombre) sb.append("nombre ILIKE ?");
        return sb.toString();
    }

    @Override
    public void cerrar() throws SQLException {
        // La conexión es compartida; el cierre lo gestiona FachadaBaseDatos
    }
}
