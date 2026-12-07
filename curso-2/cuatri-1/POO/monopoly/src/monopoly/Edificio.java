package monopoly;

//Clase abstracta Edificio:
 //Define los métodos y atributos comunes para todos los tipos de edificios.

public abstract class Edificio {
    // Atributos comunes a todos los edificios
    protected String tipo;
    protected float coste;
    protected float alquiler;

    // Constructor común para todas las subclases
    public Edificio(String tipo, float coste, float alquiler) {
        this.tipo = tipo;
        this.coste = coste;
        this.alquiler = alquiler;
    }

    // Constructor con alquiler por defecto
    public Edificio(String tipo, float coste) {
        this.tipo = tipo;
        this.coste = coste;
        this.alquiler = 0;
    }

    // Métodos abstractos que deben implementar las subclases
    public abstract String getDescripcion();
    public abstract boolean puedeSerConstruido(int casasExistentes, int hotelesExistentes, int piscinasExistentes, int pistasExistentes);

    // Getters comunes
    public String getTipo() {
        return tipo;
    }

    public float getCoste() {
        return coste;
    }

    public float getAlquiler() {
        return alquiler;
    }

    // Método común para mostrar información del edificio
    public String getInfo() {
        return String.format("%s - Coste: %.0f€, Alquiler: %.0f€", getDescripcion(), coste, alquiler);
    } //devuelve una cadena con la descripcion,coste y alquiler del edificio
    //%.0f formatea el float como un numero entero sin decimales
    //String.format formatea la cadena con los valores dados
}
