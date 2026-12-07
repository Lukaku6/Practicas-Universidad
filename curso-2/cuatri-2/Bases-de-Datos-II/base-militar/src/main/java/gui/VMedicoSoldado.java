package gui;

import aplicacion.FachadaAplicacion;
import javax.swing.JOptionPane;
import javax.swing.table.DefaultTableModel;

public class VMedicoSoldado extends javax.swing.JFrame {

    private FachadaAplicacion fachadaAplicacion;

    public VMedicoSoldado(FachadaAplicacion fachadaAplicacion) {
        this();
        this.fachadaAplicacion = fachadaAplicacion;
        setLocationRelativeTo(null);
        
        configurarTablas();
    }

    public VMedicoSoldado() {
        initComponents();
        configurarTablas();
    }

    @SuppressWarnings("unchecked")
    // <editor-fold defaultstate="collapsed" desc="Generated Code">//GEN-BEGIN:initComponents
    private void initComponents() {

        jLabelIDSoldado = new javax.swing.JLabel();
        jTextFieldIDSoldado = new javax.swing.JTextField();
        jLabelNombreSoldado = new javax.swing.JLabel();
        jButtonBuscarSoldado = new javax.swing.JButton();
        jTextFieldNombreSoldado = new javax.swing.JTextField();
        jScrollPane1 = new javax.swing.JScrollPane();
        jTable1 = new javax.swing.JTable();
        jLabelIDMedico = new javax.swing.JLabel();
        jTextFieldIDMedico = new javax.swing.JTextField();
        jLabelNombreMedico = new javax.swing.JLabel();
        jTextFieldNombreMedico = new javax.swing.JTextField();
        jButtonFiltrarMedico = new javax.swing.JButton();
        jLabelEspecializacion = new javax.swing.JLabel();
        jTextFieldEspecializacion = new javax.swing.JTextField();
        jScrollPane2 = new javax.swing.JScrollPane();
        jTable2 = new javax.swing.JTable();
        jButtonCompletar = new javax.swing.JButton();

        setDefaultCloseOperation(javax.swing.WindowConstants.DISPOSE_ON_CLOSE);
        setTitle("Asignacion de Medico a Soldado");

        jLabelIDSoldado.setText("ID Soldado:");

        jLabelNombreSoldado.setText("Nombre:");

        jButtonBuscarSoldado.setText("Buscar soldados");
        jButtonBuscarSoldado.addActionListener(this::jButtonBuscarSoldadoActionPerformed);

        jTable1.setModel(new javax.swing.table.DefaultTableModel(
            new Object [][] {
                {null, null},
                {null, null},
                {null, null},
                {null, null}
            },
            new String [] {
                "ID", "Nombre"
            }
        ));
        jScrollPane1.setViewportView(jTable1);

        jLabelIDMedico.setText("ID Medico:");

        jLabelNombreMedico.setText("Nombre Medico:");

        jButtonFiltrarMedico.setText("Buscar medicos");
        jButtonFiltrarMedico.addActionListener(this::jButtonFiltrarMedicoActionPerformed);

        jLabelEspecializacion.setText("Especializacion:");

        jTable2.setModel(new javax.swing.table.DefaultTableModel(
            new Object [][] {
                {null, null, null},
                {null, null, null},
                {null, null, null},
                {null, null, null}
            },
            new String [] {
                "ID", "Nombre", "Especializacion"
            }
        ));
        jScrollPane2.setViewportView(jTable2);

        jButtonCompletar.setText("Asignar medico");
        jButtonCompletar.addActionListener(this::jButtonCompletarActionPerformed);

        javax.swing.GroupLayout layout = new javax.swing.GroupLayout(getContentPane());
        getContentPane().setLayout(layout);
        layout.setHorizontalGroup(
            layout.createParallelGroup(javax.swing.GroupLayout.Alignment.LEADING)
            .addGroup(layout.createSequentialGroup()
                .addGap(22, 22, 22)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.LEADING)
                    .addGroup(layout.createSequentialGroup()
                        .addComponent(jLabelIDSoldado)
                        .addGap(12, 12, 12)
                        .addComponent(jTextFieldIDSoldado, javax.swing.GroupLayout.PREFERRED_SIZE, 90, javax.swing.GroupLayout.PREFERRED_SIZE)
                        .addGap(18, 18, 18)
                        .addComponent(jLabelNombreSoldado)
                        .addGap(12, 12, 12)
                        .addComponent(jTextFieldNombreSoldado, javax.swing.GroupLayout.PREFERRED_SIZE, 160, javax.swing.GroupLayout.PREFERRED_SIZE)
                        .addGap(18, 18, 18)
                        .addComponent(jButtonBuscarSoldado))
                    .addComponent(jScrollPane1, javax.swing.GroupLayout.PREFERRED_SIZE, 520, javax.swing.GroupLayout.PREFERRED_SIZE)
                    .addGroup(layout.createSequentialGroup()
                        .addComponent(jLabelIDMedico)
                        .addGap(12, 12, 12)
                        .addComponent(jTextFieldIDMedico, javax.swing.GroupLayout.PREFERRED_SIZE, 90, javax.swing.GroupLayout.PREFERRED_SIZE))
                    .addGroup(layout.createSequentialGroup()
                        .addComponent(jLabelNombreMedico)
                        .addGap(12, 12, 12)
                        .addComponent(jTextFieldNombreMedico, javax.swing.GroupLayout.PREFERRED_SIZE, 180, javax.swing.GroupLayout.PREFERRED_SIZE))
                    .addGroup(layout.createSequentialGroup()
                        .addComponent(jLabelEspecializacion)
                        .addGap(12, 12, 12)
                        .addComponent(jTextFieldEspecializacion, javax.swing.GroupLayout.PREFERRED_SIZE, 180, javax.swing.GroupLayout.PREFERRED_SIZE)
                        .addGap(18, 18, 18)
                        .addComponent(jButtonFiltrarMedico))
                    .addComponent(jScrollPane2, javax.swing.GroupLayout.PREFERRED_SIZE, 520, javax.swing.GroupLayout.PREFERRED_SIZE)
                    .addComponent(jButtonCompletar))
                .addGap(22, 22, Short.MAX_VALUE))
        );
        layout.setVerticalGroup(
            layout.createParallelGroup(javax.swing.GroupLayout.Alignment.LEADING)
            .addGroup(layout.createSequentialGroup()
                .addGap(22, 22, 22)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.BASELINE)
                    .addComponent(jLabelIDSoldado)
                    .addComponent(jTextFieldIDSoldado, javax.swing.GroupLayout.PREFERRED_SIZE, javax.swing.GroupLayout.DEFAULT_SIZE, javax.swing.GroupLayout.PREFERRED_SIZE)
                    .addComponent(jLabelNombreSoldado)
                    .addComponent(jTextFieldNombreSoldado, javax.swing.GroupLayout.PREFERRED_SIZE, javax.swing.GroupLayout.DEFAULT_SIZE, javax.swing.GroupLayout.PREFERRED_SIZE)
                    .addComponent(jButtonBuscarSoldado))
                .addGap(18, 18, 18)
                .addComponent(jScrollPane1, javax.swing.GroupLayout.PREFERRED_SIZE, 160, javax.swing.GroupLayout.PREFERRED_SIZE)
                .addGap(53, 53, 53)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.BASELINE)
                    .addComponent(jLabelIDMedico)
                    .addComponent(jTextFieldIDMedico, javax.swing.GroupLayout.PREFERRED_SIZE, javax.swing.GroupLayout.DEFAULT_SIZE, javax.swing.GroupLayout.PREFERRED_SIZE))
                .addGap(18, 18, 18)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.BASELINE)
                    .addComponent(jLabelNombreMedico)
                    .addComponent(jTextFieldNombreMedico, javax.swing.GroupLayout.PREFERRED_SIZE, javax.swing.GroupLayout.DEFAULT_SIZE, javax.swing.GroupLayout.PREFERRED_SIZE))
                .addGap(18, 18, 18)
                .addGroup(layout.createParallelGroup(javax.swing.GroupLayout.Alignment.BASELINE)
                    .addComponent(jLabelEspecializacion)
                    .addComponent(jTextFieldEspecializacion, javax.swing.GroupLayout.PREFERRED_SIZE, javax.swing.GroupLayout.DEFAULT_SIZE, javax.swing.GroupLayout.PREFERRED_SIZE)
                    .addComponent(jButtonFiltrarMedico))
                .addGap(18, 18, 18)
                .addComponent(jScrollPane2, javax.swing.GroupLayout.PREFERRED_SIZE, 150, javax.swing.GroupLayout.PREFERRED_SIZE)
                .addGap(18, 18, 18)
                .addComponent(jButtonCompletar)
                .addGap(22, 22, Short.MAX_VALUE))
        );

        pack();
    }// </editor-fold>//GEN-END:initComponents

    private void jButtonBuscarSoldadoActionPerformed(java.awt.event.ActionEvent evt) {//GEN-FIRST:event_jButtonBuscarSoldadoActionPerformed
        buscarSoldados();
    }//GEN-LAST:event_jButtonBuscarSoldadoActionPerformed

    private void jButtonFiltrarMedicoActionPerformed(java.awt.event.ActionEvent evt) {//GEN-FIRST:event_jButtonFiltrarMedicoActionPerformed
        buscarMedicos();
    }//GEN-LAST:event_jButtonFiltrarMedicoActionPerformed

    private void jButtonCompletarActionPerformed(java.awt.event.ActionEvent evt) {//GEN-FIRST:event_jButtonCompletarActionPerformed
        asignarMedico();
    }//GEN-LAST:event_jButtonCompletarActionPerformed

    private void configurarTablas() {
        jTable1.setModel(new DefaultTableModel(
            new Object [][] {},
            new String [] {"ID", "Nombre"}
        ) {
            @Override
            public boolean isCellEditable(int rowIndex, int columnIndex) {
                return false;
            }
        });

        jTable2.setModel(new DefaultTableModel(
            new Object [][] {},
            new String [] {"ID", "Nombre", "Especializacion"}
        ) {
            @Override
            public boolean isCellEditable(int rowIndex, int columnIndex) {
                return false;
            }
        });
    }

    private void buscarSoldados() {
        if (fachadaAplicacion == null) {
            return;
        }

        Integer id = parseEntero(jTextFieldIDSoldado.getText().trim(), "ID de soldado");
        if (id == null && !jTextFieldIDSoldado.getText().trim().isEmpty()) {
            return;
        }

        DefaultTableModel model = (DefaultTableModel) jTable1.getModel();
        model.setRowCount(0);
        for (Object[] fila : fachadaAplicacion.getGestionMedicoSoldado().buscarSoldados(id, textoONull(jTextFieldNombreSoldado.getText()))) {
            model.addRow(fila);
        }
    }

    private void buscarMedicos() {
        if (fachadaAplicacion == null) {
            return;
        }

        Integer id = parseEntero(jTextFieldIDMedico.getText().trim(), "ID de medico");
        if (id == null && !jTextFieldIDMedico.getText().trim().isEmpty()) {
            return;
        }

        DefaultTableModel model = (DefaultTableModel) jTable2.getModel();
        model.setRowCount(0);
        for (Object[] fila : fachadaAplicacion.getGestionMedicoSoldado().buscarMedicos(
            id,
            textoONull(jTextFieldNombreMedico.getText()),
            textoONull(jTextFieldEspecializacion.getText())
        )) {
            model.addRow(fila);
        }
    }

    private void asignarMedico() {
        if (fachadaAplicacion == null) {
            return;
        }

        int filaSoldado = jTable1.getSelectedRow();
        int filaMedico = jTable2.getSelectedRow();
        if (filaSoldado < 0 || filaMedico < 0) {
            fachadaAplicacion.muestraExcepcion("Debes seleccionar un soldado y un medico.");
            return;
        }

        int idSoldado = ((Number) jTable1.getValueAt(filaSoldado, 0)).intValue();
        int idMedico = ((Number) jTable2.getValueAt(filaMedico, 0)).intValue();

        String error = fachadaAplicacion.getGestionMedicoSoldado().asignarMedicoASoldado(idMedico, idSoldado);
        if (error == null) {
            fachadaAplicacion.mostrarInformacion("Asignacion registrada correctamente.");
        } else {
            fachadaAplicacion.muestraExcepcion(error);
        }
    }

    private Integer parseEntero(String texto, String campo) {
        if (texto == null || texto.isEmpty()) {
            return null;
        }
        try {
            return Integer.valueOf(texto);
        } catch (NumberFormatException e) {
            if (fachadaAplicacion != null) {
                fachadaAplicacion.muestraExcepcion(campo + " debe ser numerico.");
            } else {
                JOptionPane.showMessageDialog(this, campo + " debe ser numerico.");
            }
            return null;
        }
    }

    private String textoONull(String texto) {
        if (texto == null) {
            return null;
        }
        String limpio = texto.trim();
        return limpio.isEmpty() ? null : limpio;
    }

    public static void main(String args[]) {
        java.awt.EventQueue.invokeLater(() -> new VMedicoSoldado().setVisible(true));
    }

    // Variables declaration - do not modify//GEN-BEGIN:variables
    private javax.swing.JButton jButtonBuscarSoldado;
    private javax.swing.JButton jButtonCompletar;
    private javax.swing.JButton jButtonFiltrarMedico;
    private javax.swing.JLabel jLabelEspecializacion;
    private javax.swing.JLabel jLabelIDMedico;
    private javax.swing.JLabel jLabelIDSoldado;
    private javax.swing.JLabel jLabelNombreMedico;
    private javax.swing.JLabel jLabelNombreSoldado;
    private javax.swing.JScrollPane jScrollPane1;
    private javax.swing.JScrollPane jScrollPane2;
    private javax.swing.JTable jTable1;
    private javax.swing.JTable jTable2;
    private javax.swing.JTextField jTextFieldEspecializacion;
    private javax.swing.JTextField jTextFieldIDMedico;
    private javax.swing.JTextField jTextFieldIDSoldado;
    private javax.swing.JTextField jTextFieldNombreMedico;
    private javax.swing.JTextField jTextFieldNombreSoldado;
    // End of variables declaration//GEN-END:variables
}
