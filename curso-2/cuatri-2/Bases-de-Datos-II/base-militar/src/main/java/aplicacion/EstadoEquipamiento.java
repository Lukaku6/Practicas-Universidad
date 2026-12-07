package aplicacion;

/**
 * Estados posibles de un equipamiento.
 */
public enum EstadoEquipamiento {
    LEVE("leve"),
    MEDIO("medio"),
    GRAVE("grave");

    private final String valor;

    EstadoEquipamiento(String valor) {
        this.valor = valor;
    }

    public String getValor() {
        return valor;
    }

    /**
     * Convierte un string a EstadoEquipamiento.
     */
    public static EstadoEquipamiento fromString(String valor) {
        for (EstadoEquipamiento estado : EstadoEquipamiento.values()) {
            if (estado.valor.equalsIgnoreCase(valor)) {
                return estado;
            }
        }
        throw new IllegalArgumentException("Estado de equipamiento inválido: " + valor);
    }
}
