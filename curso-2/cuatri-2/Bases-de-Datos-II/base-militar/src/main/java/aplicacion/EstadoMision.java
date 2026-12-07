package aplicacion;

/**
 * Estados posibles de una misión.
 */
public enum EstadoMision {
    ACTIVA("activa"),
    FINALIZADA("finalizada");

    private final String valor;

    EstadoMision(String valor) {
        this.valor = valor;
    }

    public String getValor() {
        return valor;
    }

    /**
     * Convierte un string a EstadoMision.
     */
    public static EstadoMision fromString(String valor) {
        for (EstadoMision estado : EstadoMision.values()) {
            if (estado.valor.equalsIgnoreCase(valor)) {
                return estado;
            }
        }
        throw new IllegalArgumentException("Estado de misión inválido: " + valor);
    }
}
