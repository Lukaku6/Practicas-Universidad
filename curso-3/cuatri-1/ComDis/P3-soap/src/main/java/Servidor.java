
import jakarta.xml.ws.Endpoint;


public class Servidor {

    public static void main(String[] args) {

        CalculadoraImpl calculadora = new CalculadoraImpl();
        Analizador_txt_Impl analizador = new Analizador_txt_Impl();

        Endpoint.publish("http://localhost:8080/miCalculadora", calculadora); //publicamos el objeto q implementa las funciones
        Endpoint.publish("http://localhost:8080/miAnalizador", analizador);

        System.out.println("Servicio Calculadora publicado.");
        System.out.println("Servicio Analizador de textos publicado.");
    }

}

