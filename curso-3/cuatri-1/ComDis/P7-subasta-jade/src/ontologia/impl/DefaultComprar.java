package ontologia.impl;


import ontologia.*;

/**
* Protege name: Comprar
* @author OntologyBeanGenerator v4.1
* @version 2026/11/24, 19:08:27
*/
public class DefaultComprar implements Comprar {

  private static final long serialVersionUID = 82944173238830447L;

  private String _internalInstanceName = null;

  public DefaultComprar() {
    this._internalInstanceName = "";
  }

  public DefaultComprar(String instance_name) {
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
   * Protege name: idSubasta
   */
   private String idSubasta;
   public void setIdSubasta(String value) { 
    this.idSubasta=value;
   }
   public String getIdSubasta() {
     return this.idSubasta;
   }

}
