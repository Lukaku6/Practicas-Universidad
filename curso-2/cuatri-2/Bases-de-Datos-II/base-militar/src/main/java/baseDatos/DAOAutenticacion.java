package baseDatos;

import aplicacion.Soldado;
import aplicacion.Medico;
import aplicacion.Cocinero;
import aplicacion.Mecanico;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.Date;

/**
 * DAO que gestiona la autenticación de usuarios en múltiples tablas
 */
public class DAOAutenticacion extends AbstractDAO {

    public DAOAutenticacion(Connection conexion) {
        super(conexion);
    }

    /**
     * Valida un usuario por correo y contraseña
     * Busca en todas las tablas de usuarios: soldado, medico, cocinero, mecanico
     * 
     * @param correo El correo del usuario
     * @param contraseña La contraseña del usuario
     * @return UsuarioAutenticado si las credenciales son válidas, null en caso contrario
     */
    public UsuarioAutenticado validar(String correo, String contraseña) {
        UsuarioAutenticado usuario = null;

        // Intentar validar como Soldado
        usuario = validarSoldado(correo, contraseña);
        if (usuario != null) return usuario;

        // Intentar validar como Médico
        usuario = validarMedico(correo, contraseña);
        if (usuario != null) return usuario;

        // Intentar validar como Cocinero
        usuario = validarCocinero(correo, contraseña);
        if (usuario != null) return usuario;

        // Intentar validar como Mecánico
        usuario = validarMecanico(correo, contraseña);
        if (usuario != null) return usuario;

        return null;
    }

    /**
     * Valida un usuario en la tabla de soldados
     */
    private UsuarioAutenticado validarSoldado(String correo, String contraseña) {
        // crypt(contraseña_introducida, hash_almacenado) devuelve el hash si coincide
        String sql = "SELECT * FROM soldado WHERE correo_soldado = ? AND contraseña_soldado = crypt(?, contraseña_soldado)";
        
        try {
            ResultSet rs = ejecutarSeleccion(sql, correo, contraseña);
            
            if (rs.next()) {
                Soldado soldado = new Soldado(
                    rs.getInt("id_soldado"),
                    rs.getString("nombre"),
                    new Date(rs.getDate("fecha_ingreso").getTime()),
                    rs.getInt("rango"),
                    rs.getBoolean("disponibilidad"),
                    rs.getString("tipo_combate"),
                    rs.getObject("ser_comandante") != null ? rs.getInt("ser_comandante") : null,
                    rs.getDate("fecha_salida") != null ? new Date(rs.getDate("fecha_salida").getTime()) : null,
                    rs.getInt("id_cuartel"),
                    rs.getString("correo_soldado"),
                    rs.getString("contraseña_soldado")
                );
                
                rs.close();
                
                return new UsuarioAutenticado(
                    soldado.getIdSoldado(),
                    soldado.getNombre(),
                    "SOLDADO",
                    soldado.getCorreoSoldado(),
                    soldado
                );
            }
            rs.close();
        } catch (SQLException e) {
            e.printStackTrace();
        }
        
        return null;
    }

    /**
     * Valida un usuario en la tabla de médicos
     */
    private UsuarioAutenticado validarMedico(String correo, String contraseña) {
        String sql = "SELECT * FROM medico WHERE correo_medico = ? AND contraseña_medico = crypt(?, contraseña_medico)";
        
        try {
            ResultSet rs = ejecutarSeleccion(sql, correo, contraseña);
            
            if (rs.next()) {
                Medico medico = new Medico(
                    rs.getInt("id_medico"),
                    rs.getString("nombre"),
                    new Date(rs.getDate("fecha_ingreso").getTime()),
                    rs.getString("especializacion"),
                    rs.getInt("cuartel"),
                    rs.getDate("fecha_salida") != null ? new Date(rs.getDate("fecha_salida").getTime()) : null,
                    rs.getString("correo_medico"),
                    rs.getString("contraseña_medico")
                );
                
                rs.close();
                
                return new UsuarioAutenticado(
                    medico.getIdMedico(),
                    medico.getNombre(),
                    "MEDICO",
                    medico.getCorreoMedico(),
                    medico
                );
            }
            rs.close();
        } catch (SQLException e) {
            e.printStackTrace();
        }
        
        return null;
    }

    /**
     * Valida un usuario en la tabla de cocineros
     */
    private UsuarioAutenticado validarCocinero(String correo, String contraseña) {
        String sql = "SELECT * FROM cocinero WHERE correo_cocinero = ? AND contraseña_cocinero = crypt(?, contraseña_cocinero)";
        
        try {
            ResultSet rs = ejecutarSeleccion(sql, correo, contraseña);
            
            if (rs.next()) {
                Cocinero cocinero = new Cocinero(
                    rs.getInt("id_cocinero"),
                    rs.getString("nombre"),
                    new Date(rs.getDate("fecha_ingreso").getTime()),
                    rs.getString("especialidad"),
                    rs.getInt("cuartel"),
                    rs.getDate("fecha_salida") != null ? new Date(rs.getDate("fecha_salida").getTime()) : null,
                    rs.getString("correo_cocinero"),
                    rs.getString("contraseña_cocinero")
                );
                
                rs.close();
                
                return new UsuarioAutenticado(
                    cocinero.getIdCocinero(),
                    cocinero.getNombre(),
                    "COCINERO",
                    cocinero.getCorreoCocinero(),
                    cocinero
                );
            }
            rs.close();
        } catch (SQLException e) {
            e.printStackTrace();
        }
        
        return null;
    }

    /**
     * Valida un usuario en la tabla de mecánicos
     */
    private UsuarioAutenticado validarMecanico(String correo, String contraseña) {
        String sql = "SELECT * FROM mecanico WHERE correo_mecanico = ? AND contraseña_mecanico = crypt(?, contraseña_mecanico)";
        
        try {
            ResultSet rs = ejecutarSeleccion(sql, correo, contraseña);
            
            if (rs.next()) {
                Mecanico mecanico = new Mecanico(
                    rs.getInt("id_mecanico"),
                    rs.getString("nombre"),
                    new Date(rs.getDate("fecha_ingreso").getTime()),
                    rs.getString("vehiculo"),
                    rs.getInt("cuartel"),
                    rs.getDate("fecha_salida") != null ? new Date(rs.getDate("fecha_salida").getTime()) : null,
                    rs.getString("correo_mecanico"),
                    rs.getString("contraseña_mecanico")
                );
                
                rs.close();
                
                return new UsuarioAutenticado(
                    mecanico.getIdMecanico(),
                    mecanico.getNombre(),
                    "MECANICO",
                    mecanico.getCorreoMecanico(),
                    mecanico
                );
            }
            rs.close();
        } catch (SQLException e) {
            e.printStackTrace();
        }
        
        return null;
    }

    @Override
    public void cerrar() throws SQLException {
        // El cierre de conexión se maneja desde FachadaBaseDatos
    }
}
