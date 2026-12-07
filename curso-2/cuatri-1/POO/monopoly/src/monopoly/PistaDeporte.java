package monopoly;

//PistaDeporte:Edificio de máximo lujo que requiere hotel y piscina previos. Solo puede haber 1 pista por solar.

public class PistaDeporte extends Edificio {// clase PistaDeporte que hereda de Edificio
    
    public PistaDeporte(float coste, float alquiler) {
        super("pista_deporte", coste, alquiler);
    }// constructor de la clase PistaDeporte que llama al constructor de la clase base Edificio con los parametros "pista_deporte",coste,alquiler

    @Override// sobrescribe el metodo getDescripcion de la clase Edificio
    public String getDescripcion() {
        return "Pista de Deporte";
    }// metodo que devuelve la descripcion del edificio

    @Override// sobrescribe el metodo puedeSerConstruido de la clase Edificio
    public boolean puedeSerConstruido(int casasExistentes, int hotelesExistentes, int piscinasExistentes, int pistasExistentes) {
        // Se puede construir una pista si hay hotel, piscina y no hay pistas aún
        return hotelesExistentes >= 1 && piscinasExistentes >= 1 && pistasExistentes == 0;
        // metodo que devuelve true si se puede construir la pista en el solar
    }
}