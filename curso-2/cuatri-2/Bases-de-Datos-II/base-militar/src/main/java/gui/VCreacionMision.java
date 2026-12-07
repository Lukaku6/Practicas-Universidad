package gui;

import aplicacion.FachadaAplicacion;
import aplicacion.Mision;
import java.text.ParseException;
import java.text.SimpleDateFormat;
import java.util.List;
import javax.swing.JOptionPane;
import javax.swing.table.DefaultTableModel;

public class VCreacionMision extends javax.swing.JFrame {

    private static final java.util.logging.Logger logger = java.util.logging.Logger.getLogger(VCreacionMision.class.getName());

    private final SimpleDateFormat formatoFecha = new SimpleDateFormat("dd/MM/yyyy");
    private FachadaAplicacion fachadaAplicacion;

    public VCreacionMision(FachadaAplicacion fachadaAplicacion) {
        this();
        this.fachadaAplicacion = fachadaAplicacion;
        formatoFecha.setLenient(false);
        setLocationRelativeTo(null);
        configurarTablaMisiones();
        cargarMisiones();
    }

    public VCreacionMision() {
        formatoFecha.setLenient(false);
        initComponents();
        configurarTablaMisiones();
    }

    @SuppressWarnings("unchecked")
    // <editor-fold defaultstate="collapsed" desc="Generated Code">//GEN-BEGIN:initComponents
    private void initComponents() {

        jLabelListaMisiones = new javax.swing.JLabel();
        jScrollPane1 = new javax.swing.JScrollPane();
        jTable1 = new javax.swing.JTable();
        jLabelCrearMision = new javax.swing.JLabel();
        jLabelMisionNombre = new javax.swing.JLabel();
        jLabelFechaMision = new javax.swing.JLabel();
        jLabelObjetivoMision = new javax.swing.JLabel();
        jButtonCrearMision = new javax.swing.JButton();
        jTextFieldNombreMision = new javax.swing.JTextField();
        jTextFieldFechaMision = new javax.swing.JTextField();
        jTextFieldObjetivoMision = new javax.swing.JTextField();
        jButtonSoldados = new javax.swing.JButton();
        jButtonInformes = new javax.swing.JButton();

        setDefaultCloseOperation(javax.swing.WindowConstants.DISPOSE_ON_CLOSE);
        setTitle("Creacion de Misiones");

        jLabelListaMisiones.setText("Lista de Misiones:");

        jTable1.setModel(new javax.swing.table.DefaultTableModel(
            new Object [][] {
                {null, null, null, null, null, null},
                {null, null, null, null, null, null},
                {null, null, null, null, null, null},
                {null, null, null, null, null, null}
            },
            new String [] {
                "ID", "Nombre", "Fecha", "Rango", "Estado", "Objetivo"
            }
        ));
        jScrollPane1.setViewportView(jTable1);

        jLabelCrearMision.setText("Crear Mision:");

        jLabelMisionNombre.setText("Nombre:");

        jLabelFechaMision.setText("Fecha:");

        jLabelObjetivoMision.setText("Objetivo:");

        jButtonCrearMision.setText("Crear mision");
        jButtonCrearMision.addActionListener(this::jButtonCrearMisionActionPerformed);

        jButtonSoldados.setText("Gestion soldados");
        jButtonSoldados.addActionListener(this::jButtonSoldadosActionPerformed);

        jButtonInformes.setText("Informes");
        jButtonInformes.addActionListener(this::jButtonInformesActionPerformed);

        javax.swing.GroupLayout layout = new javax.swing.GroupLayout(getContentPane());
        getContentPane().setLayout(layout);
        layout.setHorizontalGroup(
            layout.createParallelGroup(javax.swing.GroupLayout.Alignment.LEADING)
            .addGroup(layout.createSequentialGroup()
                .addGap(20, 20, 20)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.LEADING)
                    .addComponent(jLabelListaMisiones)
                    .addComponent(jScrollPane1, javax.swing.GroupLayout.PREFERRED_SIZE, 560, javax.swing.GroupLayout.PREFERRED_SIZE)
                    .addGroup(layout.createSequentialGroup()
                        .addComponent(jLabelCrearMision)
                        .addGap(154, 154, 154)
                        .addComponent(jButtonSoldados)
                        .addGap(18, 18, 18)
                        .addComponent(jButtonInformes))
                    .addGroup(layout.createSequentialGroup()
                        .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.LEADING, false)
                            .addGroup(layout.createSequentialGroup()
                                .addComponent(jLabelMisionNombre)
                                .addGap(18, 18, 18)
                                .addComponent(jTextFieldNombreMision, javax.swing.GroupLayout.PREFERRED_SIZE, 260, javax.swing.GroupLayout.PREFERRED_SIZE))
                            .addGroup(layout.createSequentialGroup()
                                .addComponent(jLabelFechaMision)
                                .addGap(27, 27, 27)
                                .addComponent(jTextFieldFechaMision))
                            .addGroup(layout.createSequentialGroup()
                                .addComponent(jLabelObjetivoMision)
                                .addGap(18, 18, 18)
                                .addComponent(jTextFieldObjetivoMision, javax.swing.GroupLayout.PREFERRED_SIZE, 260, javax.swing.GroupLayout.PREFERRED_SIZE)))
                        .addGap(30, 30, 30)
                        .addComponent(jButtonCrearMision)))
                .addGap(24, 24, Short.MAX_VALUE))
        );
        layout.setVerticalGroup(
            layout.createParallelGroup(javax.swing.GroupLayout.Alignment.LEADING)
            .addGroup(layout.createSequentialGroup()
                .addGap(20, 20, 20)
                .addComponent(jLabelListaMisiones)
                .addGap(18, 18, 18)
                .addComponent(jScrollPane1, javax.swing.GroupLayout.PREFERRED_SIZE, 190, javax.swing.GroupLayout.PREFERRED_SIZE)
                .addGap(24, 24, 24)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.BASELINE)
                    .addComponent(jLabelCrearMision)
                    .addComponent(jButtonSoldados)
                    .addComponent(jButtonInformes))
                .addGap(18, 18, 18)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.BASELINE)
                    .addComponent(jLabelMisionNombre)
                    .addComponent(jTextFieldNombreMision, javax.swing.GroupLayout.PREFERRED_SIZE, javax.swing.GroupLayout.DEFAULT_SIZE, javax.swing.GroupLayout.PREFERRED_SIZE)
                    .addComponent(jButtonCrearMision))
                .addGap(18, 18, 18)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.BASELINE)
                    .addComponent(jLabelFechaMision)
                    .addComponent(jTextFieldFechaMision, javax.swing.GroupLayout.PREFERRED_SIZE, javax.swing.GroupLayout.DEFAULT_SIZE, javax.swing.GroupLayout.PREFERRED_SIZE))
                .addGap(18, 18, 18)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.BASELINE)
                    .addComponent(jLabelObjetivoMision)
                    .addComponent(jTextFieldObjetivoMision, javax.swing.GroupLayout.PREFERRED_SIZE, javax.swing.GroupLayout.DEFAULT_SIZE, javax.swing.GroupLayout.PREFERRED_SIZE))
                .addGap(24, 24, Short.MAX_VALUE))
        );

        pack();
    }// </editor-fold>//GEN-END:initComponents

    private void jButtonCrearMisionActionPerformed(java.awt.event.ActionEvent evt) {//GEN-FIRST:event_jButtonCrearMisionActionPerformed
        crearMision();
    }//GEN-LAST:event_jButtonCrearMisionActionPerformed

    private void jButtonSoldadosActionPerformed(java.awt.event.ActionEvent evt) {//GEN-FIRST:event_jButtonSoldadosActionPerformed
        if (fachadaAplicacion != null) {
            fachadaAplicacion.getFachadaGui().mostrarVentanaSoldados();
        }
    }//GEN-LAST:event_jButtonSoldadosActionPerformed

    private void jButtonInformesActionPerformed(java.awt.event.ActionEvent evt) {//GEN-FIRST:event_jButtonInformesActionPerformed
        if (fachadaAplicacion != null) {
            fachadaAplicacion.getFachadaGui().mostrarVentanaInformes();
        }
    }//GEN-LAST:event_jButtonInformesActionPerformed

    private void configurarTablaMisiones() {
        jTable1.setModel(new DefaultTableModel(
            new Object [][] {},
            new String [] {"ID", "Nombre", "Fecha", "Rango", "Estado", "Objetivo"}
        ) {
            @Override
            public boolean isCellEditable(int rowIndex, int columnIndex) {
                return false;
            }
        });
    }

    private void cargarMisiones() {
        if (fachadaAplicacion == null) {
            return;
        }

        try {
            List<Mision> misiones = fachadaAplicacion.getFachadaBaseDatos().getDAOMisiones().obtenerTodasMisiones();
            DefaultTableModel model = (DefaultTableModel) jTable1.getModel();
            model.setRowCount(0);
            for (Mision mision : misiones) {
                model.addRow(new Object[]{
                    mision.getIdMision(),
                    mision.getNombre(),
                    mision.getFecha() != null ? formatoFecha.format(mision.getFecha()) : "",
                    mision.getRango(),
                    mision.getEstado(),
                    mision.getObjetivo()
                });
            }
        } catch (Exception e) {
            fachadaAplicacion.muestraExcepcion("No se pudieron cargar las misiones: " + e.getMessage());
        }
    }

    private void crearMision() {
        if (fachadaAplicacion == null) {
            return;
        }

        String nombre = jTextFieldNombreMision.getText().trim();
        String fechaTexto = jTextFieldFechaMision.getText().trim();
        String objetivo = jTextFieldObjetivoMision.getText().trim();
        if (nombre.isEmpty() || fechaTexto.isEmpty() || objetivo.isEmpty()) {
            fachadaAplicacion.muestraExcepcion("Nombre, fecha y objetivo son obligatorios.");
            return;
        }

        Integer[] rangos = {1, 2, 3, 4, 5};
        Integer rango = (Integer) JOptionPane.showInputDialog(
            this,
            "Selecciona el rango de la mision",
            "Rango",
            JOptionPane.QUESTION_MESSAGE,
            null,
            rangos,
            rangos[0]
        );

        if (rango == null) {
            return;
        }

        try {
            Mision mision = new Mision();
            mision.setNombre(nombre);
            mision.setFecha(formatoFecha.parse(fechaTexto));
            mision.setObjetivo(objetivo);
            mision.setRango(rango);
            mision.setEstado("Activa");

            fachadaAplicacion.getFachadaBaseDatos().getDAOMisiones().crearMision(mision);
            fachadaAplicacion.mostrarInformacion("Mision creada correctamente.");
            jTextFieldNombreMision.setText("");
            jTextFieldFechaMision.setText("");
            jTextFieldObjetivoMision.setText("");
            cargarMisiones();
        } catch (ParseException e) {
            fachadaAplicacion.muestraExcepcion("La fecha debe tener formato dd/MM/yyyy.");
        } catch (Exception e) {
            fachadaAplicacion.muestraExcepcion("No se pudo crear la mision: " + e.getMessage());
        }
    }

    public static void main(String args[]) {
        java.awt.EventQueue.invokeLater(() -> new VCreacionMision().setVisible(true));
    }

    // Variables declaration - do not modify//GEN-BEGIN:variables
    private javax.swing.JButton jButtonCrearMision;
    private javax.swing.JButton jButtonInformes;
    private javax.swing.JButton jButtonSoldados;
    private javax.swing.JLabel jLabelCrearMision;
    private javax.swing.JLabel jLabelFechaMision;
    private javax.swing.JLabel jLabelListaMisiones;
    private javax.swing.JLabel jLabelMisionNombre;
    private javax.swing.JLabel jLabelObjetivoMision;
    private javax.swing.JScrollPane jScrollPane1;
    private javax.swing.JTable jTable1;
    private javax.swing.JTextField jTextFieldFechaMision;
    private javax.swing.JTextField jTextFieldNombreMision;
    private javax.swing.JTextField jTextFieldObjetivoMision;
    // End of variables declaration//GEN-END:variables
}
