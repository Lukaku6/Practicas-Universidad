package monopoly;

//Representa una carta del mazo Suerte en la jerarquía Carta -> Suerte.
 //La ejecución real de la acción la hace AccionSuerte usando los datos de la carta,así que accion() queda vacía por diseño.

public class Suerte extends Carta {//clase que representa una carta del mazo suerte

    public Suerte(int id, String tipo, String descripcion, String accion, int cantidad, String destino, boolean pasarPorSalida) {
        super(id, tipo, descripcion, accion, cantidad, destino, pasarPorSalida);
    }//constructor de la clase Suerte que llama al constructor de la clase base Carta con los parametros id,tipo,descripcion,accion,cantidad,destino,pasarPorSalida

    @Override//sobrescribe el metodo accion de la clase Carta
    public void accion() {
        // No-op: la lógica se ejecuta desde AccionSuerte (se mantiene la separación de responsabilidades).
    }
}