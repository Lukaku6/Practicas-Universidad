package monopoly;

//Casa:Tipo básico de edificio. Se pueden construir hasta 4 casas en un solar.
public class Casa extends Edificio {//clase Casa que hereda de Edificio
    
    public Casa(float coste, float alquiler) {
        super("casa", coste, alquiler);
    }//constructor de la clase Casa que llama al constructor de la clase base Edificio con los parametros "casa",coste,alquiler

    @Override//sobrescribe el metodo getDescripcion de la clase Edificio
    public String getDescripcion() {
        return "Casa";
    }

    @Override//sobrescribe el metodo puedeSerConstruido de la clase Edificio
    public boolean puedeSerConstruido(int casasExistentes, int hotelesExistentes, int piscinasExistentes, int pistasExistentes) {
        // Se pueden construir casas si hay menos de 4 y no hay hoteles
        return casasExistentes < 4 && hotelesExistentes == 0;
    }
}
//override indica que el metodo sobrescribe un metodo de la clase base Edificio porque cada tipo de edificio tiene su propia descripcion y reglas de construccion
