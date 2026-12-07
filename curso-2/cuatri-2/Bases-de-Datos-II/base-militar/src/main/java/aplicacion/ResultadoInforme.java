package aplicacion;

/**
 * Resultados posibles de un informe de misión.
 */
public enum ResultadoInforme {
    EXITO("exito"),
    FRACASO("fracaso"),
    NEUTRO("neutro");

    private final String valor;

    ResultadoInforme(String valor) {
        this.valor = valor;
    }

    public String getValor() {
        return valor;
    }

    /**
     * Convierte un string a ResultadoInforme.
     */
    public static ResultadoInforme fromString(String valor) {
        for (ResultadoInforme resultado : ResultadoInforme.values()) {
            if (resultado.valor.equalsIgnoreCase(valor)) {
                return resultado;
            }
        }
        throw new IllegalArgumentException("Resultado inválido: " + valor);
    }
}
