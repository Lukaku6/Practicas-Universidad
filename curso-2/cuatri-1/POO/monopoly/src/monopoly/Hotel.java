package monopoly;

//Hotel:Edificio avanzado que requiere 4 casas previas. Solo puede haber 1 hotel por solar.

public class Hotel extends Edificio {//clase Hotel que hereda de Edificio
    
    public Hotel(float coste, float alquiler) {
        super("hotel", coste, alquiler);
    }//constructor de la clase Hotel que llama al constructor de la clase base Edificio con los parametros "hotel",coste,alquiler

    @Override//sobrescribe el metodo getDescripcion de la clase Edificio
    public String getDescripcion() {
        return "Hotel";
    }

    @Override//sobrescribe el metodo puedeSerConstruido de la clase Edificio
    public boolean puedeSerConstruido(int casasExistentes, int hotelesExistentes, int piscinasExistentes, int pistasExistentes) {
        // Se puede construir un hotel si hay exactamente 4 casas y no hay hoteles aún
        return casasExistentes == 4 && hotelesExistentes == 0;
    }
}