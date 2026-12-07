package aplicacion;

import java.util.Date;

public class Mision {
    private int idMision;
    private String nombre;
    private Date fecha;
    private Integer rango;
    private String estado;
    private String objetivo;

    public Mision() {
    }

    public Mision(int idMision, String nombre, Date fecha, Integer rango, String estado, String objetivo) {
        this.idMision = idMision;
        this.nombre = nombre;
        this.fecha = fecha;
        this.rango = rango;
        this.estado = estado;
        this.objetivo = objetivo;
    }

    // Getters y Setters
    public int getIdMision() {
        return idMision;
    }

    public void setIdMision(int idMision) {
        this.idMision = idMision;
    }

    public String getNombre() {
        return nombre;
    }

    public void setNombre(String nombre) {
        this.nombre = nombre;
    }

    public Date getFecha() {
        return fecha;
    }

    public void setFecha(Date fecha) {
        this.fecha = fecha;
    }

    public Integer getRango() {
        return rango;
    }

    public void setRango(Integer rango) {
        this.rango = rango;
    }

    public String getEstado() {
        return estado;
    }

    public void setEstado(String estado) {
        this.estado = estado;
    }

    public String getObjetivo() {
        return objetivo;
    }

    public void setObjetivo(String objetivo) {
        this.objetivo = objetivo;
    }

    @Override
    public String toString() {
        return "Mision{" +
                "idMision=" + idMision +
                ", nombre='" + nombre + '\'' +
                ", fecha=" + fecha +
                ", rango='" + rango + '\'' +
                ", estado='" + estado + '\'' +
                ", objetivo='" + objetivo + '\'' +
                '}';
    }
}
