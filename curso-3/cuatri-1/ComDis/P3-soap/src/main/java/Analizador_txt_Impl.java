import jakarta.jws.WebService;
import java.util.HashMap;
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


    @Override
    public String palabraMasUsada(String texto) {

        if (texto == null || texto.trim().isEmpty()) {
            return "";
        }

        String masUsada = "";
        int maxApariciones = 0;

        // Separamos el texto en palabras (mismo formato que en contarApariciones)
        String[] palabras = texto.toLowerCase().split("\\s+");

        for (String p : palabras) {
            // Limpiamos la palabra igual que hacemos en contarApariciones
            p = p.replaceAll("[^a-zñáéíóúü]", "");

            if (p.isEmpty()) {
                continue; // saltamos tokens que quedaron vacíos tras limpiar
            }

            int apariciones = contarApariciones(texto, p);

            if (apariciones > maxApariciones) {
                maxApariciones = apariciones;
                masUsada = p;
            }
        }

        return masUsada;
    }

    @Override
    public String palabraMenosUsada(String texto) {
        if (texto == null || texto.trim().isEmpty()) {
            return "";
        }

        String menosUsada = "";
        int minApariciones = Integer.MAX_VALUE; //empezamos por el numero mas alto para asegurarnos de q el siguiente sea menor

        //Otra alternativa habría sido establecer el mínimo como el número de apariciones de la primera palabra y luego seguir la ejecución

        // Separamos el texto en palabras (mismo formato que en contarApariciones)
        String[] palabras = texto.toLowerCase().split("\\s+");

        for (String p : palabras) {
            // Limpiamos la palabra igual que hacemos en contarApariciones
            p = p.replaceAll("[^a-zñáéíóúü]", "");

            if (p.isEmpty()) {
                continue; // saltamos tokens que quedaron vacíos tras limpiar
            }

            int apariciones = contarApariciones(texto, p);

            if (apariciones < minApariciones) {
                minApariciones = apariciones;
                menosUsada = p;
            }

            // Optimización: ninguna palabra puede aparecer menos de 1 vez,
            // así que en cuanto encontramos una con 1 aparición, terminamos
            if (minApariciones == 1) {
                break;
            }
        }

        return menosUsada;
    }

    @Override
    public String reemplazarPalabra(String texto, String palabra, String nueva) {

        if (texto == null) return "";
        if (palabra == null || nueva == null) return texto;
        // (?i) sirve para que no distinga mayúsculas/minúsculas
        // \\b sirve para decir donde estan los límites de una palabra
        return texto.replaceAll("(?i)\\b" + palabra + "\\b", nueva);
    }
}

