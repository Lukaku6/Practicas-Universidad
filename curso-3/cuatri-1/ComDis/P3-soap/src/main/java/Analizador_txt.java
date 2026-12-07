import jakarta.jws.WebService;

@WebService(
        name = "AnalizadorTextos",
        targetNamespace = "http://analizadorTextos/"
)
public interface Analizador_txt {

    int contarPalabras(String texto);
    int contarCaracteres(String texto);
    int contarFrases(String texto);
    int contarApariciones(String texto, String palabra);
    String palabraMasUsada(String texto);
    String palabraMenosUsada(String texto);
    String reemplazarPalabra(String texto, String palabra, String nueva);
}