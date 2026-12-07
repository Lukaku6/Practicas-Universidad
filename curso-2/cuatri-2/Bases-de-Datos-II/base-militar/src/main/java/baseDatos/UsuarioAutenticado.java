package baseDatos;

/**
 * Clase que representa un usuario autenticado en el sistema
 */
public class UsuarioAutenticado {
    private int id;
    private String nombre;
    private String tipo; // SOLDADO, MEDICO, COCINERO, MECANICO
    private String correo;
    private Object usuarioCompleto; // Referencia al objeto específico (Soldado, Medico, etc.)

    public UsuarioAutenticado(int id, String nombre, String tipo, String correo, Object usuarioCompleto) {
        this.id = id;
        this.nombre = nombre;
        this.tipo = tipo;
        this.correo = correo;
        this.usuarioCompleto = usuarioCompleto;
    }

    // Getters
    public int getId() {
        return id;
    }

    public String getNombre() {
        return nombre;
    }

    public String getTipo() {
        return tipo;
    }

    public String getCorreo() {
        return correo;
    }

    public Object getUsuarioCompleto() {
        return usuarioCompleto;
    }

    @Override
    public String toString() {
        return "UsuarioAutenticado{" +
                "id=" + id +
                ", nombre='" + nombre + '\'' +
                ", tipo='" + tipo + '\'' +
                ", correo='" + correo + '\'' +
                '}';
    }
}
