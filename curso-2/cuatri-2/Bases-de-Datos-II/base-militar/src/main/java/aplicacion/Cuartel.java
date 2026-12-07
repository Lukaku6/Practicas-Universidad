package aplicacion;

public class Cuartel {
    private int idCuartel;
    private String nombre;
    private String localizacion;
    private int nmaximo;

    public Cuartel() {
    }

    public Cuartel(int idCuartel, String nombre, String localizacion, int nmaximo) {
        this.idCuartel = idCuartel;
        this.nombre = nombre;
        this.localizacion = localizacion;
        this.nmaximo = nmaximo;
    }

    // Getters y Setters
    public int getIdCuartel() {
        return idCuartel;
    }

    public void setIdCuartel(int idCuartel) {
        this.idCuartel = idCuartel;
    }

    public String getNombre() {
        return nombre;
    }

    public void setNombre(String nombre) {
        this.nombre = nombre;
    }

    public String getLocalizacion() {
        return localizacion;
    }

    public void setLocalizacion(String localizacion) {
        this.localizacion = localizacion;
    }

    public int getNmaximo() {
        return nmaximo;
    }

    public void setNmaximo(int nmaximo) {
        this.nmaximo = nmaximo;
    }

    @Override
    public String toString() {
        return "Cuartel{" +
                "idCuartel=" + idCuartel +
                ", nombre='" + nombre + '\'' +
                ", localizacion='" + localizacion + '\'' +
                ", nmaximo=" + nmaximo +
                '}';
    }
}
