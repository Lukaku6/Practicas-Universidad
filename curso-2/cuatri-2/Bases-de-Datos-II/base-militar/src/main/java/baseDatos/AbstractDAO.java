package baseDatos;

import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

/**
 * Clase abstracta que contiene los métodos comunes para todos los DAOs
 */
public abstract class AbstractDAO {
    protected Connection conexion;

    public AbstractDAO(Connection conexion) {
        this.conexion = conexion;
    }

    /**
     * Método para ejecutar consultas SELECT que retornan resultados
     */
    protected ResultSet ejecutarSeleccion(String sql) throws SQLException {
        PreparedStatement stmt = conexion.prepareStatement(sql);
        return stmt.executeQuery();
    }

    /**
     * Método para ejecutar consultas SELECT con parámetros
     */
    protected ResultSet ejecutarSeleccion(String sql, Object... parametros) throws SQLException {
        PreparedStatement stmt = conexion.prepareStatement(sql);
        for (int i = 0; i < parametros.length; i++) {
            stmt.setObject(i + 1, parametros[i]);
        }
        return stmt.executeQuery();
    }

    /**
     * Método para ejecutar inserciones, actualizaciones o eliminaciones
     */
    protected int ejecutarModificacion(String sql, Object... parametros) throws SQLException {
        PreparedStatement stmt = conexion.prepareStatement(sql);
        for (int i = 0; i < parametros.length; i++) {
            stmt.setObject(i + 1, parametros[i]);
        }
        return stmt.executeUpdate();
    }

    /**
     * Método abstracto que cada DAO debe implementar para cerrar la conexión
     */
    public abstract void cerrar() throws SQLException;
}
