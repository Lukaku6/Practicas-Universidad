package aplicacion;

import java.util.Date;

public class Medico {
    private int idMedico;
    private String nombre;
    private Date fechaIngreso;
    private String especializacion;
    private int cuartel;
    private Date fechaSalida;
    private String correoMedico;
    private String contraseñaMedico;

    public Medico() {
    }

    public Medico(int idMedico, String nombre, Date fechaIngreso, String especializacion, int cuartel, Date fechaSalida, String correoMedico, String contraseñaMedico) {
        this.idMedico = idMedico;
        this.nombre = nombre;
        this.fechaIngreso = fechaIngreso;
        this.especializacion = especializacion;
        this.cuartel = cuartel;
        this.fechaSalida = fechaSalida;
        this.correoMedico = correoMedico;
        this.contraseñaMedico = contraseñaMedico;
    }

    // Getters y Setters
    public int getIdMedico() {
        return idMedico;
    }

    public void setIdMedico(int idMedico) {
        this.idMedico = idMedico;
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

    public String getEspecializacion() {
        return especializacion;
    }

    public void setEspecializacion(String especializacion) {
        this.especializacion = especializacion;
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

    public String getCorreoMedico() {
        return correoMedico;
    }

    public void setCorreoMedico(String correoMedico) {
        this.correoMedico = correoMedico;
    }

    public String getContraseñaMedico() {
        return contraseñaMedico;
    }

    public void setContraseñaMedico(String contraseñaMedico) {
        this.contraseñaMedico = contraseñaMedico;
    }

    @Override
    public String toString() {
        return "Medico{" +
                "idMedico=" + idMedico +
                ", nombre='" + nombre + '\'' +
                ", fechaIngreso=" + fechaIngreso +
                ", especializacion='" + especializacion + '\'' +
                ", cuartel=" + cuartel +
                ", fechaSalida=" + fechaSalida +
                ", correoMedico='" + correoMedico + '\'' +
                ", contraseñaMedico='" + contraseñaMedico + '\'' +
                '}';
    }
}
