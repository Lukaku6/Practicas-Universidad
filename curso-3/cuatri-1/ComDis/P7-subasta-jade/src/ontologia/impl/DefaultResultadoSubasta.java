package ontologia.impl;


import ontologia.*;

/**
* Protege name: ResultadoSubasta
* @author OntologyBeanGenerator v4.1
* @version 2026/11/24, 19:08:27
*/
public class DefaultResultadoSubasta implements ResultadoSubasta {

  private static final long serialVersionUID = 82944173238830447L;

  private String _internalInstanceName = null;

  public DefaultResultadoSubasta() {
    this._internalInstanceName = "";
  }

  public DefaultResultadoSubasta(String instance_name) {
    this._internalInstanceName = instance_name;
  }

  public String toString() {
    return _internalInstanceName;
  }

   /**
   * Protege name: precio
   */
   private int precio;
   public void setPrecio(int value) { 
    this.precio=value;
   }
   public int getPrecio() {
     return this.precio;
   }

   /**
   * Protege name: ganador
   */
   private jade.core.AID ganador;
   public void setGanador(jade.core.AID value) { 
    this.ganador=value;
   }
   public jade.core.AID getGanador() {
     return this.ganador;
   }

   /**
   * Protege name: vendido
   */
   private boolean vendido;
   public void setVendido(boolean value) { 
    this.vendido=value;
   }
   public boolean getVendido() {
     return this.vendido;
   }

   /**
   * Protege name: subasta
   */
   private Subasta subasta;
   public void setSubasta(Subasta value) { 
    this.subasta=value;
   }
   public Subasta getSubasta() {
     return this.subasta;
   }

}
