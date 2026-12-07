package GUI;

import Agentes.Vendedor;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.List;

/**
 * Ventana del agente vendedor.
 * Regla de hilos: la ventana solo se toca desde el hilo de Swing (EDT). Por eso todos los métodos
 * públicos que llama el agente usan SwingUtilities.invokeLater, y lo que la ventana pide al agente
 * se hace llamando a métodos del agente que añaden un comportamiento (se ejecuta en el hilo del agente).
 */
public class Vvendedor extends JFrame {

    private final Vendedor agente;

    // Columnas de la tabla de subastas
    private static final int COL_ID = 0, COL_LIBRO = 1, COL_ESTADO = 2, COL_RONDA = 3,
            COL_PRECIO = 4, COL_INSCRITOS = 5, COL_LIDER = 6;

    private final DefaultTableModel modeloSubastas = new DefaultTableModel(
            new String[]{"Id", "Libro", "Estado", "Ronda", "Precio", "Inscritos", "Líder / ganador"}, 0) {
        @Override
        public boolean isCellEditable(int fila, int columna) {
            return false;
        }
    };

    private final DefaultListModel<String> modeloPendientes = new DefaultListModel<>();
    private final JTextArea areaLog = new JTextArea();

    private final JTextField campoTitulo = new JTextField(18);
    private final JSpinner campoPrecio = new JSpinner(new SpinnerNumberModel(30, 1, 1000000, 1));
    private final JSpinner campoIncremento = new JSpinner(new SpinnerNumberModel(5, 1, 1000000, 1));

    public Vvendedor(Vendedor agente) {
        super("Vendedor - " + agente.getLocalName());
        this.agente = agente;

        setDefaultCloseOperation(DO_NOTHING_ON_CLOSE);
        addWindowListener(new WindowAdapter() {
            @Override
            public void windowClosing(WindowEvent e) {
                int opcion = JOptionPane.showConfirmDialog(Vvendedor.this,
                        "Si cierras la ventana el vendedor termina y se cancelan sus subastas. ¿Salir?",
                        "Cerrar vendedor", JOptionPane.YES_NO_OPTION);
                if (opcion == JOptionPane.YES_OPTION) {
                    Vvendedor.this.agente.cerrarDesdeGUI();
                }
            }
        });

        // ---------- Formulario para añadir subastas en caliente ----------
        JPanel formulario = new JPanel(new FlowLayout(FlowLayout.LEFT));
        formulario.setBorder(BorderFactory.createTitledBorder("Nueva subasta"));
        formulario.add(new JLabel("Título:"));
        formulario.add(campoTitulo);
        formulario.add(new JLabel("Precio inicial:"));
        formulario.add(campoPrecio);
        formulario.add(new JLabel("Incremento:"));
        formulario.add(campoIncremento);
        JButton botonAnadir = new JButton("Añadir a la cola");
        botonAnadir.addActionListener(e -> anadirSubasta());
        campoTitulo.addActionListener(e -> anadirSubasta());   // Enter en el título también añade
        formulario.add(botonAnadir);

        // ---------- Tabla de subastas lanzadas ----------
        JTable tabla = new JTable(modeloSubastas);
        tabla.setFillsViewportHeight(true);
        tabla.getColumnModel().getColumn(COL_ID).setPreferredWidth(70);
        tabla.getColumnModel().getColumn(COL_LIBRO).setPreferredWidth(140);
        tabla.getColumnModel().getColumn(COL_ESTADO).setPreferredWidth(170);
        tabla.getColumnModel().getColumn(COL_RONDA).setPreferredWidth(45);
        tabla.getColumnModel().getColumn(COL_PRECIO).setPreferredWidth(50);
        tabla.getColumnModel().getColumn(COL_INSCRITOS).setPreferredWidth(150);
        tabla.getColumnModel().getColumn(COL_LIDER).setPreferredWidth(110);
        JScrollPane panelTabla = new JScrollPane(tabla);
        panelTabla.setBorder(BorderFactory.createTitledBorder("Subastas lanzadas"));

        // ---------- Cola de pendientes ----------
        JList<String> listaPendientes = new JList<>(modeloPendientes);
        JScrollPane panelPendientes = new JScrollPane(listaPendientes);
        panelPendientes.setBorder(BorderFactory.createTitledBorder("En cola (una cada 12 s)"));
        panelPendientes.setPreferredSize(new Dimension(220, 0));

        JPanel centro = new JPanel(new BorderLayout(5, 5));
        centro.add(panelTabla, BorderLayout.CENTER);
        centro.add(panelPendientes, BorderLayout.EAST);

        // ---------- Registro de eventos ----------
        areaLog.setEditable(false);
        areaLog.setFont(new Font(Font.MONOSPACED, Font.PLAIN, 12));
        JScrollPane panelLog = new JScrollPane(areaLog);
        panelLog.setBorder(BorderFactory.createTitledBorder("Registro"));

        JSplitPane division = new JSplitPane(JSplitPane.VERTICAL_SPLIT, centro, panelLog);
        division.setResizeWeight(0.55);

        getContentPane().setLayout(new BorderLayout(5, 5));
        getContentPane().add(formulario, BorderLayout.NORTH);
        getContentPane().add(division, BorderLayout.CENTER);

        setSize(950, 600);
        setLocationByPlatform(true);
    }

    // Lee el formulario y le pasa la subasta al agente
    private void anadirSubasta() {
        String titulo = campoTitulo.getText().trim();
        if (titulo.isEmpty()) {
            JOptionPane.showMessageDialog(this, "Escribe el título del libro.", "Falta el título",
                    JOptionPane.WARNING_MESSAGE);
            return;
        }
        if (titulo.contains(";")) {
            JOptionPane.showMessageDialog(this, "El título no puede contener ';'.", "Título no válido",
                    JOptionPane.WARNING_MESSAGE);
            return;
        }
        int precio = (Integer) campoPrecio.getValue();
        int incremento = (Integer) campoIncremento.getValue();
        agente.anadirSubastaDesdeGUI(titulo, precio, incremento);
        campoTitulo.setText("");
        campoTitulo.requestFocusInWindow();
    }

    // =====================================================================
    // Métodos que llama el agente (desde su hilo): todos pasan por invokeLater
    // =====================================================================

    public void mostrar() {
        SwingUtilities.invokeLater(() -> setVisible(true));
    }

    public void cerrar() {
        SwingUtilities.invokeLater(this::dispose);
    }

    public void anadirLog(String texto) {
        String hora = new SimpleDateFormat("HH:mm:ss").format(new Date());
        SwingUtilities.invokeLater(() -> {
            areaLog.append(hora + "  " + texto + "\n");
            areaLog.setCaretPosition(areaLog.getDocument().getLength());   // baja al final
        });
    }

    // Recibe una copia de los títulos pendientes (nunca la cola del agente)
    public void actualizarPendientes(List<String> titulos) {
        SwingUtilities.invokeLater(() -> {
            modeloPendientes.clear();
            for (String t : titulos) {
                modeloPendientes.addElement(t);
            }
        });
    }

    // Crea o actualiza la fila de una subasta (todos los valores son copias inmutables)
    public void actualizarSubasta(String id, String libro, String estado, int ronda, int precio,
                                  String inscritos, String lider) {
        SwingUtilities.invokeLater(() -> {
            Object[] fila = {id, libro, estado, ronda == 0 ? "-" : ronda, precio, inscritos, lider};
            for (int i = 0; i < modeloSubastas.getRowCount(); i++) {
                if (id.equals(modeloSubastas.getValueAt(i, COL_ID))) {
                    for (int c = 0; c < fila.length; c++) {
                        modeloSubastas.setValueAt(fila[c], i, c);
                    }
                    return;
                }
            }
            modeloSubastas.addRow(fila);
        });
    }
}
