package gui;

import javax.swing.table.AbstractTableModel;
import java.util.ArrayList;
import java.util.List;

/**
 * Modelo de tabla genérico para mostrar listas de strings
 */
public class ModeloListaStrings extends AbstractTableModel {
    private List<String> datos;
    private String[] columnas = {"Elemento"};

    public ModeloListaStrings() {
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
        return datos.get(rowIndex);
    }

    @Override
    public String getColumnName(int column) {
        return columnas[column];
    }

    public void agregarElemento(String elemento) {
        datos.add(elemento);
        fireTableRowsInserted(datos.size() - 1, datos.size() - 1);
    }

    public void eliminarElemento(int fila) {
        datos.remove(fila);
        fireTableRowsDeleted(fila, fila);
    }

    public void limpiar() {
        datos.clear();
        fireTableDataChanged();
    }

    public List<String> getDatos() {
        return datos;
    }
}
