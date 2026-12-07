package baseDatos;

import java.sql.Connection;
import java.sql.SQLException;

/**
 * Fachada para gestionar toda la capa de acceso a datos
 */
public class FachadaBaseDatos {
    private aplicacion.FachadaAplicacion fa;
    private Connection conexion;

    private DAOAutenticacion daoAutenticacion;
    private DAOCuarteles daoCuarteles;
    private DAOSoldados daoSoldados;
    private DAOMisiones daoMisiones;
    private DAOEquipamientos daoEquipamientos;
    private DAOAsignaciones daoAsignaciones;
    private DAOMedicoSoldado daoMedicoSoldado;
    private DAOInformeMision daoInformeMision;
    private DAOMedicos daoMedicos;
    private DAOMecanicos daoMecanicos;
    private DAOCocineros daoCocineros;
    private DAOBusquedaTrabajadores daoBusquedaTrabajadores;

    public FachadaBaseDatos(aplicacion.FachadaAplicacion fa) {
        this.fa = fa;
        try {
            String gestor = "postgresql";
            String servidor = "localhost";
            String puerto = "5432";
            String baseDatos = "BaseMilitarNueva";
            String usuario = "alumnogreibd";
            String clave = "greibd2021";

            String url = "jdbc:" + gestor + "://" + servidor + ":" + puerto + "/" + baseDatos;

            this.conexion = java.sql.DriverManager.getConnection(url, usuario, clave);
            inicializarDAOs();

        } catch (java.sql.SQLException e) {
            fa.muestraExcepcion("Error de conexión a la base de datos: " + e.getMessage());
        }
    }

    private void inicializarDAOs() {
        this.daoAutenticacion = new DAOAutenticacion(conexion);
        this.daoCuarteles = new DAOCuarteles(conexion);
        this.daoSoldados = new DAOSoldados(conexion);
        this.daoMisiones = new DAOMisiones(conexion);
        this.daoEquipamientos = new DAOEquipamientos(conexion);
        this.daoAsignaciones = new DAOAsignaciones(conexion);
        this.daoMedicoSoldado = new DAOMedicoSoldado(conexion);
        this.daoInformeMision = new DAOInformeMision(conexion);
        this.daoMedicos = new DAOMedicos(conexion);
        this.daoMecanicos = new DAOMecanicos(conexion);
        this.daoCocineros = new DAOCocineros(conexion);
        this.daoBusquedaTrabajadores = new DAOBusquedaTrabajadores(conexion);
    }

    // Getters para acceder a los DAOs
    public DAOAutenticacion getDAOAutenticacion() {
        return daoAutenticacion;
    }

    public DAOCuarteles getDAOCuarteles() {
        return daoCuarteles;
    }

    public DAOSoldados getDAOSoldados() {
        return daoSoldados;
    }

    public DAOMisiones getDAOMisiones() {
        return daoMisiones;
    }

    public DAOEquipamientos getDAOEquipamientos() {
        return daoEquipamientos;
    }

    public DAOAsignaciones getDAOAsignaciones() {
        return daoAsignaciones;
    }

    public DAOMedicoSoldado getDAOMedicoSoldado() {
        return daoMedicoSoldado;
    }

    public DAOInformeMision getDAOInformeMision() {
        return daoInformeMision;
    }

    public DAOMedicos getDAOMedicos() {
        return daoMedicos;
    }

    public DAOMecanicos getDAOMecanicos() {
        return daoMecanicos;
    }

    public DAOCocineros getDAOCocineros() {
        return daoCocineros;
    }

    public DAOBusquedaTrabajadores getDAOBusquedaTrabajadores() {
        return daoBusquedaTrabajadores;
    }

    /**
     * Cierra la conexión a la base de datos
     */
    public void cerrarConexion() throws SQLException {
        if (conexion != null && !conexion.isClosed()) {
            conexion.close();
        }
    }

    /**
     * Inicia una transacción desactivando el autocommit.
     * Ningún cambio se confirma en la BD hasta llamar a confirmarTransaccion().
     * Nivel de aislamiento por defecto: REPEATABLE READ.
     */
    public void iniciarTransaccion() throws SQLException {
        conexion.setAutoCommit(false);
        conexion.setTransactionIsolation(Connection.TRANSACTION_REPEATABLE_READ);
    }

    /**
     * Inicia una transacción con el nivel de aislamiento indicado.
     *
     * Constantes disponibles en java.sql.Connection:
     *   TRANSACTION_READ_COMMITTED   (2) – nivel por defecto de PostgreSQL
     *   TRANSACTION_REPEATABLE_READ  (4) – evita lecturas no repetibles
     *   TRANSACTION_SERIALIZABLE     (8) – máxima protección contra concurrencia
     *
     * @param nivelAislamiento  Constante Connection.TRANSACTION_*
     */
    public void iniciarTransaccion(int nivelAislamiento) throws SQLException {
        conexion.setAutoCommit(false);
        conexion.setTransactionIsolation(nivelAislamiento);
    }

    /**
     * Inicia una transacción SERIALIZABLE.
     * Usar cuando la corrección depende de que ninguna sesión concurrente
     * modifique los datos leídos durante la transacción (p.ej. asignar
     * soldado a misión comprobando disponibilidad, o asignar médico
     * comprobando el límite de 3 soldados).
     */
    public void iniciarTransaccionSerializable() throws SQLException {
        iniciarTransaccion(Connection.TRANSACTION_SERIALIZABLE);
    }

    /**
     * Inicia una transacción REPEATABLE READ.
     * Usar cuando se necesita consistencia de lectura durante la transacción
     * pero no la serialización completa (p.ej. crear informe y cerrar misión).
     */
    public void iniciarTransaccionRepetibleRead() throws SQLException {
        iniciarTransaccion(Connection.TRANSACTION_REPEATABLE_READ);
    }

    /**
     * Confirma la transacción activa y restaura el autocommit.
     */
    public void confirmarTransaccion() throws SQLException {
        conexion.commit();
        conexion.setAutoCommit(true);
    }

    /**
     * Revierte la transacción activa y restaura el autocommit.
     */
    public void revertirTransaccion() throws SQLException {
        conexion.rollback();
        conexion.setAutoCommit(true);
    }
}
