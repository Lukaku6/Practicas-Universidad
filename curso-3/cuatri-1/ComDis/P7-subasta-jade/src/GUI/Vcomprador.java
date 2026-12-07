package GUI;

import Agentes.Comprador;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.Map;

/**
 * Ventana del agente comprador.
 * Regla de hilos: la ventana solo se toca desde el hilo de Swing (EDT). Los métodos públicos que llama
 * el agente usan SwingUtilities.invokeLater, y las acciones del usuario se le pasan al agente llamando a
 * métodos que añaden un comportamiento (así se ejecutan en el hilo del agente).
 */
public class Vcomprador extends JFrame {

    private final Comprador agente;

    // Columnas de la tabla de subastas
    private static final int COL_ID = 0, COL_LIBRO = 1, COL_VENDEDOR = 2, COL_ESTADO = 3,
            COL_PRECIO = 4, COL_DETALLE = 5;

    private final DefaultTableModel modeloSubastas = new DefaultTableModel(
            new String[]{"Id", "Libro", "Vendedor", "Mi estado", "Precio", "Detalle"}, 0) {
        @Override
        public boolean isCellEditable(int fila, int columna) {
            return false;
        }
    };

    private final DefaultTableModel modeloDeseos = new DefaultTableModel(
            new String[]{"Título", "Máximo"}, 0) {
        @Override
        public boolean isCellEditable(int fila, int columna) {
            return false;
        }
    };

    private final JTable tablaSubastas = new JTable(modeloSubastas);
    private final JTable tablaDeseos = new JTable(modeloDeseos);
    private final JTextArea areaLog = new JTextArea();
    private final JLabel etiquetaSala = new JLabel();
    private final JButton botonEntrar = new JButton("Entrar en la sala");
    private final JButton botonSalir = new JButton("Salir de la sala");

    private final JTextField campoTitulo = new JTextField(14);
    private final JSpinner campoMaximo = new JSpinner(new SpinnerNumberModel(50, 1, 1000000, 1));

    public Vcomprador(Comprador agente) {
        super("Comprador - " + agente.getLocalName());
        this.agente = agente;

        setDefaultCloseOperation(DO_NOTHING_ON_CLOSE);
        addWindowListener(new WindowAdapter() {
            @Override
            public void windowClosing(WindowEvent e) {
                int opcion = JOptionPane.showConfirmDialog(Vcomprador.this,
                        "Si cierras la ventana el comprador termina (abandona las subastas en curso). ¿Salir?",
                        "Cerrar comprador", JOptionPane.YES_NO_OPTION);
                if (opcion == JOptionPane.YES_OPTION) {
                    Vcomprador.this.agente.cerrarDesdeGUI();
                }
            }
        });

        // ---------- Barra superior: sala ----------
        JPanel barraSala = new JPanel(new FlowLayout(FlowLayout.LEFT));
        barraSala.add(etiquetaSala);
        botonEntrar.addActionListener(e -> agente.entrarSalaDesdeGUI());
        botonSalir.addActionListener(e -> agente.salirSalaDesdeGUI());
        barraSala.add(botonEntrar);
        barraSala.add(botonSalir);
        actualizarSalaAhora(false);

        // ---------- Lista de deseos ----------
        tablaDeseos.setFillsViewportHeight(true);
        tablaDeseos.getSelectionModel().addListSelectionListener(e -> {
            // Al seleccionar un deseo se copia al formulario para cambiar su máximo
            int fila = tablaDeseos.getSelectedRow();
            if (fila >= 0) {
                campoTitulo.setText((String) modeloDeseos.getValueAt(fila, 0));
                campoMaximo.setValue(modeloDeseos.getValueAt(fila, 1));
            }
        });

        JButton botonAnadir = new JButton("Añadir / cambiar máximo");
        botonAnadir.addActionListener(e -> anadirDeseo());
        campoTitulo.addActionListener(e -> anadirDeseo());
        JButton botonQuitar = new JButton("Quitar seleccionado");
        botonQuitar.addActionListener(e -> quitarDeseo());

        JPanel formulario = new JPanel(new GridBagLayout());
        GridBagConstraints g = new GridBagConstraints();
        g.insets = new Insets(2, 2, 2, 2);
        g.fill = GridBagConstraints.HORIZONTAL;
        g.gridx = 0; g.gridy = 0; formulario.add(new JLabel("Título:"), g);
        g.gridx = 1; g.weightx = 1; formulario.add(campoTitulo, g);
        g.gridx = 0; g.gridy = 1; g.weightx = 0; formulario.add(new JLabel("Máximo:"), g);
        g.gridx = 1; formulario.add(campoMaximo, g);
        g.gridx = 0; g.gridy = 2; g.gridwidth = 2; formulario.add(botonAnadir, g);
        g.gridy = 3; formulario.add(botonQuitar, g);

        JPanel panelDeseos = new JPanel(new BorderLayout(5, 5));
        panelDeseos.setBorder(BorderFactory.createTitledBorder("Lista de deseos (máximo privado)"));
        panelDeseos.add(new JScrollPane(tablaDeseos), BorderLayout.CENTER);
        panelDeseos.add(formulario, BorderLayout.SOUTH);
        panelDeseos.setPreferredSize(new Dimension(280, 0));

        // ---------- Subastas ----------
        tablaSubastas.setFillsViewportHeight(true);
        tablaSubastas.getColumnModel().getColumn(COL_ID).setPreferredWidth(70);
        tablaSubastas.getColumnModel().getColumn(COL_LIBRO).setPreferredWidth(120);
        tablaSubastas.getColumnModel().getColumn(COL_VENDEDOR).setPreferredWidth(70);
        tablaSubastas.getColumnModel().getColumn(COL_ESTADO).setPreferredWidth(110);
        tablaSubastas.getColumnModel().getColumn(COL_PRECIO).setPreferredWidth(70);
        tablaSubastas.getColumnModel().getColumn(COL_DETALLE).setPreferredWidth(200);

        JButton botonParticipar = new JButton("Participar en la seleccionada...");
        botonParticipar.addActionListener(e -> participarEnSeleccionada());
        JPanel pieSubastas = new JPanel(new FlowLayout(FlowLayout.LEFT));
        pieSubastas.add(botonParticipar);
        pieSubastas.add(new JLabel("(se puede entrar aunque ya haya empezado)"));

        JPanel panelSubastas = new JPanel(new BorderLayout(5, 5));
        panelSubastas.setBorder(BorderFactory.createTitledBorder("Subastas"));
        panelSubastas.add(new JScrollPane(tablaSubastas), BorderLayout.CENTER);
        panelSubastas.add(pieSubastas, BorderLayout.SOUTH);

        JPanel centro = new JPanel(new BorderLayout(5, 5));
        centro.add(panelDeseos, BorderLayout.WEST);
        centro.add(panelSubastas, BorderLayout.CENTER);

        // ---------- Registro ----------
        areaLog.setEditable(false);
        areaLog.setFont(new Font(Font.MONOSPACED, Font.PLAIN, 12));
        JScrollPane panelLog = new JScrollPane(areaLog);
        panelLog.setBorder(BorderFactory.createTitledBorder("Registro"));

        JSplitPane division = new JSplitPane(JSplitPane.VERTICAL_SPLIT, centro, panelLog);
        division.setResizeWeight(0.6);

        getContentPane().setLayout(new BorderLayout(5, 5));
        getContentPane().add(barraSala, BorderLayout.NORTH);
        getContentPane().add(division, BorderLayout.CENTER);

        setSize(950, 600);
        setLocationByPlatform(true);
    }

    private void anadirDeseo() {
        String titulo = campoTitulo.getText().trim();
        if (titulo.isEmpty()) {
            JOptionPane.showMessageDialog(this, "Escribe el título del libro.", "Falta el título",
                    JOptionPane.WARNING_MESSAGE);
            return;
        }
        agente.anadirDeseoDesdeGUI(titulo, (Integer) campoMaximo.getValue());
        campoTitulo.setText("");
    }

    private void quitarDeseo() {
        int fila = tablaDeseos.getSelectedRow();
        if (fila < 0) {
            JOptionPane.showMessageDialog(this, "Selecciona un libro de la lista de deseos.");
            return;
        }
        agente.quitarDeseoDesdeGUI((String) modeloDeseos.getValueAt(fila, 0));
    }

    // Pide el máximo y lo añade como deseo: el agente se inscribe en esa subasta (aunque ya esté en marcha)
    private void participarEnSeleccionada() {
        int fila = tablaSubastas.getSelectedRow();
        if (fila < 0) {
            JOptionPane.showMessageDialog(this, "Selecciona una subasta de la tabla.");
            return;
        }
        String libro = (String) modeloSubastas.getValueAt(fila, COL_LIBRO);
        String texto = JOptionPane.showInputDialog(this,
                "¿Precio máximo que pagarías por \"" + libro + "\"?", "Participar", JOptionPane.QUESTION_MESSAGE);
        if (texto == null) return;   // cancelado
        try {
            int maximo = Integer.parseInt(texto.trim());
            if (maximo <= 0) throw new NumberFormatException();
            agente.anadirDeseoDesdeGUI(libro, maximo);
        } catch (NumberFormatException e) {
            JOptionPane.showMessageDialog(this, "El máximo debe ser un número entero positivo.",
                    "Máximo no válido", JOptionPane.WARNING_MESSAGE);
        }
    }

    private void actualizarSalaAhora(boolean enSala) {
        etiquetaSala.setText(enSala ? "Sala: DENTRO" : "Sala: FUERA");
        etiquetaSala.setForeground(enSala ? new Color(0, 120, 0) : Color.RED.darker());
        botonEntrar.setEnabled(!enSala);
        botonSalir.setEnabled(enSala);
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
            areaLog.setCaretPosition(areaLog.getDocument().getLength());
        });
    }

    public void actualizarSala(boolean enSala) {
        SwingUtilities.invokeLater(() -> actualizarSalaAhora(enSala));
    }

    public void avisar(String texto) {
        SwingUtilities.invokeLater(() -> JOptionPane.showMessageDialog(this, texto, "Aviso",
                JOptionPane.INFORMATION_MESSAGE));
    }

    // Recibe una COPIA de la lista de deseos (título -> máximo)
    public void actualizarDeseos(Map<String, Integer> deseos) {
        SwingUtilities.invokeLater(() -> {
            modeloDeseos.setRowCount(0);
            for (Map.Entry<String, Integer> d : deseos.entrySet()) {
                modeloDeseos.addRow(new Object[]{d.getKey(), d.getValue()});
            }
        });
    }

    // Crea o actualiza la fila de una subasta. Un valor null deja el que había.
    public void actualizarSubasta(String id, String libro, String vendedor, String estado,
                                  Integer precio, String detalle) {
        SwingUtilities.invokeLater(() -> {
            int fila = buscarFila(id);
            if (fila < 0) {
                modeloSubastas.addRow(new Object[]{id, libro, vendedor, estado,
                        precio == null ? "-" : precio, detalle == null ? "" : detalle});
                return;
            }
            if (libro != null) modeloSubastas.setValueAt(libro, fila, COL_LIBRO);
            if (vendedor != null) modeloSubastas.setValueAt(vendedor, fila, COL_VENDEDOR);
            if (estado != null) modeloSubastas.setValueAt(estado, fila, COL_ESTADO);
            if (precio != null) modeloSubastas.setValueAt(precio, fila, COL_PRECIO);
            if (detalle != null) modeloSubastas.setValueAt(detalle, fila, COL_DETALLE);
        });
    }

    public void quitarSubasta(String id) {
        SwingUtilities.invokeLater(() -> {
            int fila = buscarFila(id);
            if (fila >= 0) modeloSubastas.removeRow(fila);
        });
    }

    private int buscarFila(String id) {
        for (int i = 0; i < modeloSubastas.getRowCount(); i++) {
            if (id.equals(modeloSubastas.getValueAt(i, COL_ID))) return i;
        }
        return -1;
    }
}
