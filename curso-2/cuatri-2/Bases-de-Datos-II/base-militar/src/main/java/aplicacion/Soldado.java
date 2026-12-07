package aplicacion;

import java.util.Date;

public class Soldado {
    private int idSoldado;
    private String nombre;
    private Date fechaIngreso;
    private Integer rango;
    private boolean disponibilidad;
    private String tipoCombate;
    private Integer serComandante;
    private Date fechaSalida;
    private int idCuartel;
    private String correoSoldado;
    private String contrasenaSoldado;

    public Soldado() {
    }

    public Soldado(int idSoldado, String nombre, Date fechaIngreso, Integer rango, boolean disponibilidad,
                   String tipoCombate, Integer serComandante, Date fechaSalida, int idCuartel,
                   String correoSoldado, String contrasenaSoldado) {
        this.idSoldado = idSoldado;
        this.nombre = nombre;
        this.fechaIngreso = fechaIngreso;
        this.rango = rango;
        this.disponibilidad = disponibilidad;
        this.tipoCombate = tipoCombate;
        this.serComandante = serComandante;
        this.fechaSalida = fechaSalida;
        this.idCuartel = idCuartel;
        this.correoSoldado = correoSoldado;
        this.contrasenaSoldado = contrasenaSoldado;
    }

    public int getIdSoldado() {
        return idSoldado;
    }

    public void setIdSoldado(int idSoldado) {
        this.idSoldado = idSoldado;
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

    public Integer getRango() {
        return rango;
    }

    public void setRango(Integer rango) {
        this.rango = rango;
    }

    public boolean isDisponibilidad() {
        return disponibilidad;
    }

    public void setDisponibilidad(boolean disponibilidad) {
        this.disponibilidad = disponibilidad;
    }

    public String getTipoCombate() {
        return tipoCombate;
    }

    public void setTipoCombate(String tipoCombate) {
        this.tipoCombate = tipoCombate;
    }

    public Integer getSerComandante() {
        return serComandante;
    }

    public void setSerComandante(Integer serComandante) {
        this.serComandante = serComandante;
    }

    public Date getFechaSalida() {
        return fechaSalida;
    }

    public void setFechaSalida(Date fechaSalida) {
        this.fechaSalida = fechaSalida;
    }

    public int getIdCuartel() {
        return idCuartel;
    }

    public void setIdCuartel(int idCuartel) {
        this.idCuartel = idCuartel;
    }

    public String getCorreoSoldado() {
        return correoSoldado;
    }

    public void setCorreoSoldado(String correoSoldado) {
        this.correoSoldado = correoSoldado;
    }

    public String getContrasenaSoldado() {
        return contrasenaSoldado;
    }

    public void setContrasenaSoldado(String contrasenaSoldado) {
        this.contrasenaSoldado = contrasenaSoldado;
    }

    public String getContraseñaSoldado() {
        return contrasenaSoldado;
    }

    public void setContraseñaSoldado(String contraseñaSoldado) {
        this.contrasenaSoldado = contraseñaSoldado;
    }

    @Override
    public String toString() {
        return "Soldado{" +
                "idSoldado=" + idSoldado +
                ", nombre='" + nombre + '\'' +
                ", fechaIngreso=" + fechaIngreso +
                ", rango='" + rango + '\'' +
                ", disponibilidad=" + disponibilidad +
                ", tipoCombate='" + tipoCombate + '\'' +
                ", serComandante=" + serComandante +
                ", fechaSalida=" + fechaSalida +
                ", idCuartel=" + idCuartel +
                '}';
    }
}
