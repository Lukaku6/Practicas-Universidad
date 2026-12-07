import jakarta.jws.WebService;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

@WebService(
        endpointInterface = "Analizador_txt",
        targetNamespace = "http://analizadorTextos/",
        serviceName = "AnalizadorTextos"
)
public class Analizador_txt_Impl implements Analizador_txt {

    @Override
    public int contarPalabras(String texto) {
        if (texto == null || texto.trim().isEmpty()) {
            return 0;
        }

        // \\s+ significa uno o más espacios en blanco

        int numPalabras = texto.trim().split("\\s+").length;

        return numPalabras;
    }

    @Override
    public int contarCaracteres(String texto) {
        if (texto == null) {
            return 0;
        }

        return texto.length(); //incluimos signos de puntacion y espacios
    }

    @Override
    public int contarFrases(String texto) {
        if (texto == null || texto.trim().isEmpty()) {
            return 0;
        }

        //asumimos q las frases solo pueden terminar con . ! o ?

        String[] frases = texto.split("[.!?]+");

        int contador = 0;
        for (String frase : frases) {
            if (!frase.trim().isEmpty()) contador++;
        }
        return contador;
    }

    @Override
    public int contarApariciones(String texto, String palabra) {

        if (texto == null || palabra == null || palabra.isEmpty()) {
            return 0;
        }

        int contador = 0;

        String[] palabras = texto.toLowerCase().split("\\s+");
        String palabraBuscar = palabra.toLowerCase();

        for (String p : palabras) {
            p = p.replaceAll("[^a-zñáéíóúü]", ""); //todo lo q no sean letras de la a-z incluyendo las vocales con tilde y la ü, se descarta para dejar la palabra con un formato limpio
            if (p.equals(palabraBuscar)) contador++;
        }
        return contador;
    }

    /**
     * Método auxiliar: recorre el texto UNA sola vez y devuelve cuántas veces
     * aparece cada palabra (limpia y en minúsculas, igual que en contarApariciones).
     * Usamos LinkedHashMap para conservar el orden en que aparecen las palabras
     * en el texto, así el resultado sale en un orden predecible.
     */
    private Map<String, Integer> contarTodas(String texto) {
        Map<String, Integer> frecuencias = new LinkedHashMap<>();

        String[] palabras = texto.toLowerCase().split("\\s+");

        for (String p : palabras) {
            p = p.replaceAll("[^a-zñáéíóúü]", "");

            if (p.isEmpty()) {
                continue; // saltamos tokens que quedaron vacíos tras limpiar
            }

            // si la palabra no estaba, empieza en 1; si estaba, suma 1
            frecuencias.merge(p, 1, Integer::sum);
        }
        return frecuencias;
    }

    @Override
    public String palabraMasUsada(String texto) {

        if (texto == null || texto.trim().isEmpty()) {
            return "";
        }

        Map<String, Integer> frecuencias = contarTodas(texto);

        List<String> masUsadas = new ArrayList<>();
        int maxApariciones = 0;

        for (Map.Entry<String, Integer> e : frecuencias.entrySet()) {
            int apariciones = e.getValue();

            if (apariciones > maxApariciones) {
                // nuevo máximo: descartamos las que teníamos y empezamos de cero
                maxApariciones = apariciones;
                masUsadas.clear();
                masUsadas.add(e.getKey());
            } else if (apariciones == maxApariciones) {
                // empate con el máximo actual: la añadimos también
                masUsadas.add(e.getKey());
            }
        }

        // Si hay empate se devuelven todas separadas por comas, ej: "casa, perro"
        return String.join(", ", masUsadas);
    }

    @Override
    public String palabraMenosUsada(String texto) {
        if (texto == null || texto.trim().isEmpty()) {
            return "";
        }

        Map<String, Integer> frecuencias = contarTodas(texto);

        List<String> menosUsadas = new ArrayList<>();
        int minApariciones = Integer.MAX_VALUE; //empezamos por el numero mas alto para asegurarnos de q el siguiente sea menor

        // OJO: aquí ya NO podemos cortar el bucle al encontrar una palabra con 1 aparición,
        // porque puede haber más palabras que también aparezcan 1 vez y queremos todas.

        for (Map.Entry<String, Integer> e : frecuencias.entrySet()) {
            int apariciones = e.getValue();

            if (apariciones < minApariciones) {
                // nuevo mínimo: descartamos las que teníamos y empezamos de cero
                minApariciones = apariciones;
                menosUsadas.clear();
                menosUsadas.add(e.getKey());
            } else if (apariciones == minApariciones) {
                // empate con el mínimo actual: la añadimos también
                menosUsadas.add(e.getKey());
            }
        }

        return String.join(", ", menosUsadas);
    }

    @Override
    public String reemplazarPalabra(String texto, String palabra, String nueva) {

        if (texto == null) return "";
        if (palabra == null || nueva == null) return texto;

        // (?i) -> no distingue mayúsculas/minúsculas
        // (?U) -> modo Unicode: hace que \\b y (?i) entiendan letras con tilde y la ñ
        // \\b  -> límite de palabra (para no reemplazar trozos dentro de otras palabras)
        // Pattern.quote -> trata 'palabra' como texto literal aunque tenga símbolos como . ? +
        // Matcher.quoteReplacement -> evita problemas si 'nueva' contiene $ o \
        String regex = "(?iU)\\b" + Pattern.quote(palabra) + "\\b";
        return texto.replaceAll(regex, Matcher.quoteReplacement(nueva));
    }
}