package aplicacion;

import baseDatos.FachadaBaseDatos;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class GestionInformeMision {

    private final FachadaBaseDatos fbd;

    public GestionInformeMision(FachadaBaseDatos fbd) {
        this.fbd = fbd;
    }

    public boolean crearInforme(int idMision, String descripcion, String resultado,
                                int bajas, java.util.Date fechaCierre) {
        try {
            if (descripcion == null || descripcion.trim().isEmpty()) {
                System.err.println("La descripcion del informe no puede estar vacia.");
                return false;
            }
            if (fechaCierre == null) {
                System.err.println("La fecha de cierre no puede ser nula.");
                return false;
            }

            Informe informe = new Informe();
            informe.setIdMision(idMision);
            informe.setDescripcion(descripcion.trim());
            informe.setResultado(resultado);
            informe.setDanos(fbd.getDAOInformeMision().contarDanosDeMision(idMision));
            informe.setBalas(bajas);
            informe.setFechaCierre(fechaCierre);

            fbd.iniciarTransaccionRepetibleRead();

            // El INSERT activa en cascada los siguientes triggers de la BD:
            //   1. trg_validar_resultado_informe       → valida y normaliza el campo resultado
            //   2. trg_finalizar_mision_con_informe     → UPDATE mision SET estado='Finalizada'
            //   3. trg_restaurar_disponibilidad_fin_mision → disponibilidad=true para todos
            //                                              los soldados de la misión
            // Todo ocurre de forma atómica dentro de esta misma transacción.
            fbd.getDAOInformeMision().crearOActualizarInforme(informe);

            fbd.confirmarTransaccion();
            return true;
        } catch (SQLException e) {
            try {
                fbd.revertirTransaccion();
            } catch (SQLException rollbackException) {
                System.err.println("Error al revertir cierre de informe: " + rollbackException.getMessage());
            }
            System.err.println("Error al crear el informe: " + e.getMessage());
            return false;
        }
    }

    public List<Object[]> obtenerEquipamientosDeMision(int idMision) {
        try {
            return fbd.getDAOInformeMision().obtenerEquipamientosDeMision(idMision);
        } catch (SQLException e) {
            System.err.println("Error al obtener equipamientos: " + e.getMessage());
            return new ArrayList<>();
        }
    }

    public boolean marcarEquipamientoDanado(int idEquipamiento, String estado) {
        try {
            fbd.getDAOInformeMision().actualizarEstadoEquipamiento(idEquipamiento, estado);
            return true;
        } catch (SQLException e) {
            System.err.println("Error al actualizar equipamiento: " + e.getMessage());
            return false;
        }
    }
}
