package ontologia.impl;


import ontologia.*;

/**
* Protege name: Inscribirse
* @author OntologyBeanGenerator v4.1
* @version 2026/11/24, 19:08:27
*/
public class DefaultInscribirse implements Inscribirse {

  private static final long serialVersionUID = 82944173238830447L;

  private String _internalInstanceName = null;

  public DefaultInscribirse() {
    this._internalInstanceName = "";
  }

  public DefaultInscribirse(String instance_name) {
    this._internalInstanceName = instance_name;
  }

  public String toString() {
    return _internalInstanceName;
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
