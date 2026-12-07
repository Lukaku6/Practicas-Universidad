package monopoly;

//Piscina:Edificio de lujo que requiere un hotel previo. Solo puede haber 1 piscina por solar.

public class Piscina extends Edificio {//clase Piscina que hereda de Edificio
    
    public Piscina(float coste, float alquiler) {
        super("piscina", coste, alquiler);
    }

    @Override//sobrescribe el metodo getDescripcion de la clase Edificio
    public String getDescripcion() {
        return "Piscina";
    }
//metodo que devuelve la descripcion del edificio
    @Override//sobrescribe el metodo puedeSerConstruido de la clase Edificio
    public boolean puedeSerConstruido(int casasExistentes, int hotelesExistentes, int piscinasExistentes, int pistasExistentes) {
        // Se puede construir una piscina si hay al menos 1 hotel y no hay piscinas aún
        return hotelesExistentes >= 1 && piscinasExistentes == 0;
    }//metodo que devuelve true si se puede construir la piscina en el solar
}