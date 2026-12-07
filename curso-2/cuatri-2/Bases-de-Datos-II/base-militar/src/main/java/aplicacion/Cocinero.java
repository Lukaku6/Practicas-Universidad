package aplicacion;

import java.util.Date;

public class Cocinero {
    private int idCocinero;
    private String nombre;
    private Date fechaIngreso;
    private String especialidad;
    private int cuartel;
    private Date fechaSalida;
    private String correoCocinero;
    private String contraseñaCocinero;

    public Cocinero() {
    }

    public Cocinero(int idCocinero, String nombre, Date fechaIngreso, String especialidad, int cuartel, Date fechaSalida, String correoCocinero, String contraseñaCocinero) {
        this.idCocinero = idCocinero;
        this.nombre = nombre;
        this.fechaIngreso = fechaIngreso;
        this.especialidad = especialidad;
        this.cuartel = cuartel;
        this.fechaSalida = fechaSalida;
        this.correoCocinero = correoCocinero;
        this.contraseñaCocinero = contraseñaCocinero;
    }

    // Getters y Setters
    public int getIdCocinero() {
        return idCocinero;
    }

    public void setIdCocinero(int idCocinero) {
        this.idCocinero = idCocinero;
    }

    public String getNombre() {
        return nombre;
    }

    public void setNombre(String nombre) {
        this.nombre = nombre;
    }

    public Date getFechaIngreso() {
        return fechaIngreso;
    }

    public void setFechaIngreso(Date fechaIngreso) {
        this.fechaIngreso = fechaIngreso;
    }

    public String getEspecialidad() {
        return especialidad;
    }

    public void setEspecialidad(String especialidad) {
        this.especialidad = especialidad;
    }

    public int getCuartel() {
        return cuartel;
    }

    public void setCuartel(int cuartel) {
        this.cuartel = cuartel;
    }

    public Date getFechaSalida() {
        return fechaSalida;
    }

    public void setFechaSalida(Date fechaSalida) {
        this.fechaSalida = fechaSalida;
    }

    public String getCorreoCocinero() {
        return correoCocinero;
    }

    public void setCorreoCocinero(String correoCocinero) {
        this.correoCocinero = correoCocinero;
    }

    public String getContraseñaCocinero() {
        return contraseñaCocinero;
    }

    public void setContraseñaCocinero(String contraseñaCocinero) {
        this.contraseñaCocinero = contraseñaCocinero;
    }

    @Override
    public String toString() {
        return "Cocinero{" +
                "idCocinero=" + idCocinero +
                ", nombre='" + nombre + '\'' +
                ", fechaIngreso=" + fechaIngreso +
                ", especialidad='" + especialidad + '\'' +
                ", cuartel=" + cuartel +
                ", fechaSalida=" + fechaSalida +
                ", correoCocinero='" + correoCocinero + '\'' +
                ", contraseñaCocinero='" + contraseñaCocinero + '\'' +
                '}';
    }
}
