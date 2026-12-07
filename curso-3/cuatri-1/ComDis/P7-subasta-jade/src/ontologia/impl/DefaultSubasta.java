package ontologia.impl;


import ontologia.*;

/**
* Protege name: Subasta
* @author OntologyBeanGenerator v4.1
* @version 2026/11/24, 19:08:27
*/
public class DefaultSubasta implements Subasta {

  private static final long serialVersionUID = 82944173238830447L;

  private String _internalInstanceName = null;

  public DefaultSubasta() {
    this._internalInstanceName = "";
  }

  public DefaultSubasta(String instance_name) {
    this._internalInstanceName = instance_name;
  }

  public String toString() {
    return _internalInstanceName;
  }

   /**
   * Protege name: incremento
   */
   private int incremento;
   public void setIncremento(int value) { 
    this.incremento=value;
   }
   public int getIncremento() {
     return this.incremento;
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

   /**
   * Protege name: precioInicial
   */
   private int precioInicial;
   public void setPrecioInicial(int value) { 
    this.precioInicial=value;
   }
   public int getPrecioInicial() {
     return this.precioInicial;
   }

   /**
   * Protege name: libro
   */
   private Libro libro;
   public void setLibro(Libro value) { 
    this.libro=value;
   }
   public Libro getLibro() {
     return this.libro;
   }

}
