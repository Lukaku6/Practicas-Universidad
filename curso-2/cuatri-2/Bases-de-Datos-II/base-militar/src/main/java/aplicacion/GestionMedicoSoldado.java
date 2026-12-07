package aplicacion;

import baseDatos.FachadaBaseDatos;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class GestionMedicoSoldado {

    private final FachadaBaseDatos fbd;

    public GestionMedicoSoldado(FachadaBaseDatos fbd) {
        this.fbd = fbd;
    }

    public List<Object[]> buscarTrabajadores(Integer id, String nombre) {
        try {
            return fbd.getDAOMedicoSoldado().buscarTrabajadores(id, nombre);
        } catch (SQLException e) {
            System.err.println("Error al buscar trabajadores: " + e.getMessage());
            return new ArrayList<>();
        }
    }

    public List<Object[]> buscarSoldados(Integer id, String nombre) {
        try {
            return fbd.getDAOMedicoSoldado().buscarSoldadosParaMedico(id, nombre);
        } catch (SQLException e) {
            System.err.println("Error al buscar soldados: " + e.getMessage());
            return new ArrayList<>();
        }
    }

    public List<Object[]> buscarMedicos(Integer id, String nombre, String especializacion) {
        try {
            return fbd.getDAOMedicoSoldado().buscarMedicos(id, nombre, especializacion);
        } catch (SQLException e) {
            System.err.println("Error al buscar medicos: " + e.getMessage());
            return new ArrayList<>();
        }
    }

    /**
     * Intenta asignar un médico a un soldado.
     * @return null si la asignación fue exitosa, o el mensaje de error en caso contrario.
     */
    public String asignarMedicoASoldado(int idMedico, int idSoldado) {
        try {
            // SERIALIZABLE: dos sesiones podrían contar simultáneamente 2 soldados
            // para el mismo médico y ambas decidir insertar, superando el límite de 3.
            // SERIALIZABLE + pg_advisory_xact_lock (en el trigger) forman una doble
            // barrera que garantiza la restricción incluso bajo alta concurrencia.
            fbd.iniciarTransaccionSerializable();
            fbd.getDAOMedicoSoldado().asignarMedicoASoldado(idMedico, idSoldado);
            fbd.confirmarTransaccion();
            return null;
        } catch (SQLException e) {
            try {
                fbd.revertirTransaccion();
            } catch (SQLException rollbackException) {
                System.err.println("Error al revertir asignacion medico-soldado: " + rollbackException.getMessage());
            }
            System.err.println("Error al asignar medico a soldado: " + e.getMessage());
            return e.getMessage();
        }
    }
}
