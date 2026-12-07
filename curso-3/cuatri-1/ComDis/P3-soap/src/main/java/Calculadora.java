import jakarta.jws.WebService;

@WebService(
        name = "Calculadora",
        targetNamespace = "http://calculadora/")


public interface Calculadora {

    int suma(int a, int b);
    int resta(int a, int b);
    int multiplicacion(int a, int b);
    double division(int a, int b);
    double potencia(int base, int exponente);
    double raiz(int n);
    double logaritmo(int n);

    int maximo(int[] lista);
    int minimo(int[] lista);
    double media(int[] lista);
    double mediana(int[] lista);
    String moda(int[] lista);
    double desviacionTipica(int[] lista);
}
