package aplicacion;

import baseDatos.FachadaBaseDatos;
import java.sql.SQLException;
import java.util.ArrayList;
import java.util.List;

public class GestionSoldadoMision {
    private final FachadaBaseDatos fbd;

    public GestionSoldadoMision(FachadaBaseDatos fbd) {
        this.fbd = fbd;
    }

    public List<Mision> buscarMisiones(String busqueda) {
        try {
            return fbd.getDAOMisiones().consultarMisionesDinamico(busqueda);
        } catch (SQLException e) {
            System.err.println("Error al buscar las misiones: " + e.getMessage());
            return new ArrayList<>();
        }
    }

    public List<Soldado> buscarSoldados(String busqueda, Integer rangoMin) {
        try {
            return fbd.getDAOSoldados().buscarSoldadosParaMision(busqueda, rangoMin);
        } catch (SQLException e) {
            System.err.println("Error buscando soldados: " + e.getMessage());
            return new ArrayList<>();
        }
    }

    public ResultadoOperacion asignarVigilancia(int idMision, int idSoldado) {
        try {
            // SERIALIZABLE: si dos sesiones concurrentes comprueban la disponibilidad
            // del mismo soldado a la vez, PostgreSQL detecta el conflicto al hacer
            // commit y aborta una de ellas, garantizando que nunca se asigne el mismo
            // soldado dos veces. El trigger trg_validar_asignacion_mision añade una
            // segunda barrera dentro de la propia BD.
            fbd.iniciarTransaccionSerializable();
            java.sql.Date fechaActual = new java.sql.Date(System.currentTimeMillis());

            // El INSERT activa en la BD:
            // · trg_validar_asignacion_mision → comprueba disponibilidad y estado de misión
            // · trg_soldado_no_disponible → pone disponibilidad=false automáticamente
            // Si alguna validación falla, el trigger lanza EXCEPTION y llegamos al catch.
            if (fbd.getDAOAsignaciones().registrarAsignacionSiValida(idMision, idSoldado, fechaActual) != 1) {
                fbd.revertirTransaccion();
                String motivo = traducirMotivoAsignacion(idMision, idSoldado);
                System.err.println("[DEBUG] Motivo fallo asignacion: " + motivo);
                return ResultadoOperacion.error(motivo);
            }

            fbd.confirmarTransaccion();
            return ResultadoOperacion.exito("Asignacion registrada exitosamente.");
        } catch (SQLException e) {
            try {
                fbd.revertirTransaccion();
            } catch (SQLException rollbackException) {
                System.err.println("Error al revertir la asignacion: " + rollbackException.getMessage());
            }
            // El mensaje de EXCEPTION del trigger ya es descriptivo
            System.err.println("Error al registrar la asignacion: " + e.getMessage());
            return ResultadoOperacion.error("Error al registrar la asignacion: " + e.getMessage());
        }
    }

    private String traducirMotivoAsignacion(int idMision, int idSoldado) {
        try {
            String motivo = fbd.getDAOAsignaciones().diagnosticarMotivoAsignacion(idMision, idSoldado);
            switch (motivo) {
                case "MISION_NO_EXISTE":
                    return "La mision seleccionada no existe.";
                case "SOLDADO_NO_EXISTE":
                    return "El soldado seleccionado no existe.";
                case "MISION_FINALIZADA":
                    return "No se pueden asignar soldados a una mision finalizada.";
                case "SOLDADO_BAJA":
                    return "El soldado seleccionado ya no pertenece a la base.";
                case "SOLDADO_NO_DISPONIBLE":
                    return "El soldado seleccionado no esta disponible para otra mision.";
                case "RANGO_INSUFICIENTE":
                    return "El soldado no cumple el rango requerido por la mision.";
                case "ASIGNACION_EXISTENTE":
                    return "Ese soldado ya estaba asignado a esa mision.";
                default:
                    return "No se pudo registrar la asignacion.";
            }
        } catch (SQLException e) {
            System.err.println("Error al diagnosticar la asignacion: " + e.getMessage());
            return "No se pudo registrar la asignacion.";
        }
    }
}
