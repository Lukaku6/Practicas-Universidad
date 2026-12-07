package aplicacion;

import java.util.Date;

/**
 * TAD (Tipo Abstracto de Dato) para representar un trabajador
 * en los resultados de búsqueda unificada.
 * Contiene los campos comunes: ID, Nombre, Fecha Ingreso y Rol.
 */
public class TrabajadorBusqueda {
    private int id;
    private String nombre;
    private Date fecha;
    private String rol;  // "Soldado", "Médico", "Mecánico", "Cocinero"

    public TrabajadorBusqueda(int id, String nombre, Date fecha, String rol) {
        this.id = id;
        this.nombre = nombre;
        this.fecha = fecha;
        this.rol = rol;
    }

    // Getters
    public int getId() {
        return id;
    }

    public String getNombre() {
        return nombre;
    }

    public Date getFecha() {
        return fecha;
    }

    public String getRol() {
        return rol;
    }

    // Setters
    public void setId(int id) {
        this.id = id;
    }

    public void setNombre(String nombre) {
        this.nombre = nombre;
    }

    public void setFecha(Date fecha) {
        this.fecha = fecha;
    }

    public void setRol(String rol) {
        this.rol = rol;
    }

    @Override
    public String toString() {
        return "TrabajadorBusqueda{" +
                "id=" + id +
                ", nombre='" + nombre + '\'' +
                ", fecha=" + fecha +
                ", rol='" + rol + '\'' +
                '}';
    }
}
