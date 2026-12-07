package gui;

import aplicacion.TrabajadorBusqueda;
import javax.swing.table.AbstractTableModel;
import java.text.SimpleDateFormat;
import java.util.ArrayList;
import java.util.List;

/**
 * Modelo de tabla para mostrar resultados de búsqueda unificada de trabajadores.
 * Columnas: ID, Nombre, Fecha Ingreso, Rol
 */
public class ModeloTablaTrabajadores extends AbstractTableModel {
    private List<TrabajadorBusqueda> datos;
    private String[] columnas = {"ID", "Nombre", "Fecha", "Rol"};
    private SimpleDateFormat dateFormat = new SimpleDateFormat("dd/MM/yyyy");

    public ModeloTablaTrabajadores() {
        this.datos = new ArrayList<>();
    }

    @Override
    public int getRowCount() {
        return datos.size();
    }

    @Override
    public int getColumnCount() {
        return columnas.length;
    }

    @Override
    public Object getValueAt(int rowIndex, int columnIndex) {
        TrabajadorBusqueda trabajador = datos.get(rowIndex);
        switch (columnIndex) {
            case 0: return trabajador.getId();
            case 1: return trabajador.getNombre();
            case 2: return trabajador.getFecha() != null ? dateFormat.format(trabajador.getFecha()) : "";
            case 3: return trabajador.getRol();
            default: return "";
        }
    }

    @Override
    public String getColumnName(int column) {
        return columnas[column];
    }

    @Override
    public Class<?> getColumnClass(int columnIndex) {
        switch (columnIndex) {
            case 0: return Integer.class;
            case 1:
            case 2:
            case 3: return String.class;
            default: return Object.class;
        }
    }

    /**
     * Reemplaza los datos de la tabla con una nueva lista de trabajadores.
     */
    public void establecerDatos(List<TrabajadorBusqueda> trabajadores) {
        this.datos = new ArrayList<>(trabajadores);
        fireTableDataChanged();
    }

    /**
     * Limpia todos los datos de la tabla.
     */
    public void limpiar() {
        datos.clear();
        fireTableDataChanged();
    }

    /**
     * Obtiene el trabajador en una fila específica.
     */
    public TrabajadorBusqueda obtenerTrabajador(int fila) {
        if (fila >= 0 && fila < datos.size()) {
            return datos.get(fila);
        }
        return null;
    }

    /**
     * Retorna todos los datos.
     */
    public List<TrabajadorBusqueda> obtenerDatos() {
        return new ArrayList<>(datos);
    }
}
