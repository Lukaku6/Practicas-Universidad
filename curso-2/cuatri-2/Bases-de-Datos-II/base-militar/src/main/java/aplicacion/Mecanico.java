package aplicacion;

import java.util.Date;

public class Mecanico {
    private int idMecanico;
    private String nombre;
    private Date fechaIngreso;
    private String vehiculo;
    private int cuartel;
    private Date fechaSalida;
    private String correoMecanico;
    private String contraseñaMecanico;

    public Mecanico() {
    }

    public Mecanico(int idMecanico, String nombre, Date fechaIngreso, String vehiculo, int cuartel, Date fechaSalida, String correoMecanico, String contraseñaMecanico) {
        this.idMecanico = idMecanico;
        this.nombre = nombre;
        this.fechaIngreso = fechaIngreso;
        this.vehiculo = vehiculo;
        this.cuartel = cuartel;
        this.fechaSalida = fechaSalida;
        this.correoMecanico = correoMecanico;
        this.contraseñaMecanico = contraseñaMecanico;
    }

    // Getters y Setters
    public int getIdMecanico() {
        return idMecanico;
    }

    public void setIdMecanico(int idMecanico) {
        this.idMecanico = idMecanico;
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

    public String getVehiculo() {
        return vehiculo;
    }

    public void setVehiculo(String vehiculo) {
        this.vehiculo = vehiculo;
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

    public String getCorreoMecanico() {
        return correoMecanico;
    }

    public void setCorreoMecanico(String correoMecanico) {
        this.correoMecanico = correoMecanico;
    }

    public String getContraseñaMecanico() {
        return contraseñaMecanico;
    }

    public void setContraseñaMecanico(String contraseñaMecanico) {
        this.contraseñaMecanico = contraseñaMecanico;
    }

    @Override
    public String toString() {
        return "Mecanico{" +
                "idMecanico=" + idMecanico +
                ", nombre='" + nombre + '\'' +
                ", fechaIngreso=" + fechaIngreso +
                ", vehiculo='" + vehiculo + '\'' +
                ", cuartel=" + cuartel +
                ", fechaSalida=" + fechaSalida +
                ", correoMecanico='" + correoMecanico + '\'' +
                ", contraseñaMecanico='" + contraseñaMecanico + '\'' +
                '}';
    }
}
