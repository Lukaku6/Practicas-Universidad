package aplicacion;

import java.util.Date;

public class Informe {
    private int idMision;
    private String descripcion;
    private String resultado;
    private int danos;
    private int bajas;
    private Date fechaCierre;

    public Informe() {
    }

    public Informe(int idMision, String descripcion, String resultado, int danos, int bajas, Date fechaCierre) {
        this.idMision = idMision;
        this.descripcion = descripcion;
        this.resultado = resultado;
        this.danos = danos;
        this.bajas = bajas;
        this.fechaCierre = fechaCierre;
    }

    // Getters y Setters
    public int getIdMision() {
        return idMision;
    }

    public void setIdMision(int idMision) {
        this.idMision = idMision;
    }

    public String getDescripcion() {
        return descripcion;
    }

    public void setDescripcion(String descripcion) {
        this.descripcion = descripcion;
    }

    public String getResultado() {
        return resultado;
    }

    public void setResultado(String resultado) {
        this.resultado = resultado;
    }

    public int getDanos() {
        return danos;
    }

    public void setDanos(int danos) {
        this.danos = danos;
    }

    public int  getBalas() {
        return bajas;
    }

    public void setBalas(int bajas) {
        this.bajas = bajas;
    }

    public Date getFechaCierre() {
        return fechaCierre;
    }

    public void setFechaCierre(Date fechaCierre) {
        this.fechaCierre = fechaCierre;
    }

    @Override
    public String toString() {
        return "Informe{" +
                "idMision=" + idMision +
                ", descripcion='" + descripcion + '\'' +
                ", resultado='" + resultado + '\'' +
                ", danos=" + danos +
                ", bajas=" + bajas +
                ", fechaCierre=" + fechaCierre +
                '}';
    }
}
