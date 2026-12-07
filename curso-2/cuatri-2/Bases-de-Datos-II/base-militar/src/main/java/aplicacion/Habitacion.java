package aplicacion;

public class Habitacion {
    private int idCuartel;
    private int nHabita;
    private int m2;

    public Habitacion() {
    }

    public Habitacion(int idCuartel, int nHabita, int m2) {
        this.idCuartel = idCuartel;
        this.nHabita = nHabita;
        this.m2 = m2;
    }

    // Getters y Setters
    public int getIdCuartel() {
        return idCuartel;
    }

    public void setIdCuartel(int idCuartel) {
        this.idCuartel = idCuartel;
    }

    public int getNHabita() {
        return nHabita;
    }

    public void setNHabita(int nHabita) {
        this.nHabita = nHabita;
    }

    public int getM2() {
        return m2;
    }

    public void setM2(int m2) {
        this.m2 = m2;
    }

    @Override
    public String toString() {
        return "Habitacion{" +
                "idCuartel=" + idCuartel +
                ", nHabita=" + nHabita +
                ", m2=" + m2 +
                '}';
    }
}
