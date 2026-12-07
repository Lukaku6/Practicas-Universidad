package aplicacion;

import java.util.Date;

public class Equipamiento {
    private int idEquipamiento;
    private int idCuartel;
    private String tipo;
    private String descripcion;
    private String estado;
    private Date fechaAdquisicion;

    public Equipamiento() {
    }

    public Equipamiento(int idEquipamiento, int idCuartel, String tipo, String descripcion, String estado, Date fechaAdquisicion) {
        this.idEquipamiento = idEquipamiento;
        this.idCuartel = idCuartel;
        this.tipo = tipo;
        this.descripcion = descripcion;
        this.estado = estado;
        this.fechaAdquisicion = fechaAdquisicion;
    }

    // Getters y Setters
    public int getIdEquipamiento() {
        return idEquipamiento;
    }

    public void setIdEquipamiento(int idEquipamiento) {
        this.idEquipamiento = idEquipamiento;
    }

    public int getIdCuartel() {
        return idCuartel;
    }

    public void setIdCuartel(int idCuartel) {
        this.idCuartel = idCuartel;
    }

    public String getTipo() {
        return tipo;
    }

    public void setTipo(String tipo) {
        this.tipo = tipo;
    }

    public String getDescripcion() {
        return descripcion;
    }

    public void setDescripcion(String descripcion) {
        this.descripcion = descripcion;
    }

    public String getEstado() {
        return estado;
    }

    public void setEstado(String estado) {
        this.estado = estado;
    }

    public Date getFechaAdquisicion() {
        return fechaAdquisicion;
    }

    public void setFechaAdquisicion(Date fechaAdquisicion) {
        this.fechaAdquisicion = fechaAdquisicion;
    }

    @Override
    public String toString() {
        return "Equipamiento{" +
                "idEquipamiento=" + idEquipamiento +
                ", idCuartel=" + idCuartel +
                ", tipo='" + tipo + '\'' +
                ", descripcion='" + descripcion + '\'' +
                ", estado='" + estado + '\'' +
                ", fechaAdquisicion=" + fechaAdquisicion +
                '}';
    }
}
