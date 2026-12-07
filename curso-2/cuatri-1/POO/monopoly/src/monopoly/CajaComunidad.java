package monopoly;


 //Representa una carta del mazo Comunidad (Caja) en la jerarquía Carta -> CajaComunidad.
 //La ejecución real de la acción la hace AccionCaja usando los datos de la carta, así que accion() queda vacía por diseño.

public class CajaComunidad extends Carta {//clase que representa una carta del mazo comunidad

    public CajaComunidad(int id, String tipo, String descripcion, String accion, int cantidad, String destino, boolean pasarPorSalida) {
        super(id, tipo, descripcion, accion, cantidad, destino, pasarPorSalida);
    }//constructor de la clase CajaComunidad que llama al constructor de la clase base Carta con los parametros id,tipo,descripcion,accion,cantidad,destino,pasarPorSalida
    //super es para llamar al constructor de la clase base Carta

    @Override//sobrescribe el metodo accion de la clase Carta
    public void accion() {//metodo que ejecuta la accion de la carta
        // No-op: la lógica se ejecuta desde AccionCaja.
    }
}