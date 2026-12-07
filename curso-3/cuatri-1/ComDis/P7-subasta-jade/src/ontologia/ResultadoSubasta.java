package ontologia;



/**
* Protege name: ResultadoSubasta
* @author OntologyBeanGenerator v4.1
* @version 2026/11/24, 19:08:27
*/
public interface ResultadoSubasta extends jade.content.Predicate {

   /**
   * Protege name: precio
   */
   public void setPrecio(int value);
   public int getPrecio();

   /**
   * Protege name: ganador
   */
   public void setGanador(jade.core.AID value);
   public jade.core.AID getGanador();

   /**
   * Protege name: vendido
   */
   public void setVendido(boolean value);
   public boolean getVendido();

   /**
   * Protege name: subasta
   */
   public void setSubasta(Subasta value);
   public Subasta getSubasta();

}
