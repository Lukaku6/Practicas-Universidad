package ontologia;



/**
* Protege name: Subasta
* @author OntologyBeanGenerator v4.1
* @version 2026/11/24, 19:08:27
*/
public interface Subasta extends jade.content.Concept {

   /**
   * Protege name: incremento
   */
   public void setIncremento(int value);
   public int getIncremento();

   /**
   * Protege name: idSubasta
   */
   public void setIdSubasta(String value);
   public String getIdSubasta();

   /**
   * Protege name: precioInicial
   */
   public void setPrecioInicial(int value);
   public int getPrecioInicial();

   /**
   * Protege name: libro
   */
   public void setLibro(Libro value);
   public Libro getLibro();

}
