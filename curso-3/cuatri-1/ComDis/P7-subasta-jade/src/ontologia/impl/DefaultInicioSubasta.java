package ontologia.impl;


import ontologia.*;

/**
* Protege name: InicioSubasta
* @author OntologyBeanGenerator v4.1
* @version 2026/11/24, 19:08:27
*/
public class DefaultInicioSubasta implements InicioSubasta {

  private static final long serialVersionUID = 82944173238830447L;

  private String _internalInstanceName = null;

  public DefaultInicioSubasta() {
    this._internalInstanceName = "";
  }

  public DefaultInicioSubasta(String instance_name) {
    this._internalInstanceName = instance_name;
  }

  public String toString() {
    return _internalInstanceName;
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
