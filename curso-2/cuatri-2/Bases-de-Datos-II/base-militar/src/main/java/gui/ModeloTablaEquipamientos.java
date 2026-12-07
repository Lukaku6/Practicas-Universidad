package gui;

import javax.swing.table.AbstractTableModel;
import java.util.ArrayList;
import java.util.List;

/**
 * Modelo de tabla para mostrar equipamiento
 */
public class ModeloTablaEquipamientos extends AbstractTableModel {
    private List<String[]> datos;
    private String[] columnas = {"ID", "Tipo", "Descripción", "Estado", "Cuartel", "Fecha Adquisición"};

    public ModeloTablaEquipamientos() {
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
        return datos.get(rowIndex)[columnIndex];
    }

    @Override
    public String getColumnName(int column) {
        return columnas[column];
    }

    public void agregarFila(String[] fila) {
        datos.add(fila);
        fireTableRowsInserted(datos.size() - 1, datos.size() - 1);
    }

    public void eliminarFila(int fila) {
        datos.remove(fila);
        fireTableRowsDeleted(fila, fila);
    }

    public void limpiar() {
        datos.clear();
        fireTableDataChanged();
    }

    public List<String[]> getDatos() {
        return datos;
    }
}
