import java.util.Arrays;
import jakarta.jws.WebService;
import java.util.HashMap;
import java.util.Map;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;



@WebService(
        endpointInterface = "Calculadora",
        targetNamespace = "http://calculadora/",
        serviceName = "Calculadora"
)

public class CalculadoraImpl implements Calculadora {
    @Override
    public int suma(int a, int b){
        return a+b;
    }

    @Override
    public int resta(int a, int b){

    return a-b;

    }

    @Override
    public int multiplicacion(int a, int b){

    return a*b;

    }

    @Override
    public double division(int a, int b) {

        if (b == 0) {
            throw new IllegalArgumentException("El divisor no puede ser cero.");
        }

        return (double) a/b;
    }

    @Override
    public double potencia(int base, int exponente){

        return Math.pow(base, exponente);

/* Alternativa manual:
*
* double resultado = 1.0;
*
*for (int i = 0; i < exponente; i++) {
*       resultado *= base; // Multiplica el resultado por la base en cada vuelta
*   }
*
*return resultado;
*
*
*/
    }

    @Override
    public double raiz(int n){

        if (n < 0) {
            throw new IllegalArgumentException("Raíces negativas no son válidas.");
        }
        return Math.sqrt(n);
    }


    @Override
    public double logaritmo(int n){

        if (n <= 0) {
            throw new IllegalArgumentException("El logaritmo no está definido para valores negativos ni cero.");
        }
        return Math.log(n);

    }
    @Override
    public int maximo(int[] lista){
        int i = 0;

        if (lista == null || lista.length == 0) {
            throw new IllegalArgumentException("La lista no puede estar vacía.");
        }

        int maximo = lista[0];

        for(i=1;i < lista.length;i++){
            if (lista[i] > maximo) {
                maximo = lista[i];
            }

        }
        return maximo;
    }

    @Override
    public int minimo(int[] lista){

        int i = 0;

        if (lista == null || lista.length == 0) {
            throw new IllegalArgumentException("La lista no puede estar vacía.");
        }

        int minimo = lista[0];

        for(i=1;i < lista.length;i++){
            if (lista[i] < minimo) {
                minimo = lista[i];
            }

        }
        return minimo;
    }
    @Override
    public double media(int[] lista){

        int i = 0;

        if (lista == null || lista.length == 0) {
            throw new IllegalArgumentException("La lista no puede estar vacía.");
        }

        int suma = 0;

        for (i = 0; i < lista.length; i++) {
            suma += lista[i];
        }

        return (double) suma / lista.length;


    }

    @Override
    public double mediana(int[] lista){

        if (lista == null || lista.length == 0) {
            throw new IllegalArgumentException("La lista no puede estar vacía.");
        }

        int[] copia = lista.clone();
        Arrays.sort(copia);

        int n = copia.length;

        if (n % 2 != 0) {
            return copia[n / 2]; //funciona pq es una division entera, por lo q en caso de q la lista sea
            //de un único elemento, devolveria ese único elemento

            //ejemplo: la división de enteros 1 / 2 da como resultado 0
        }
        else {
            return (double) (copia[(n / 2) - 1] + copia[n / 2]) / 2.0;
        }
    }

    @Override
    public String moda(int[] lista) {

        if (lista == null || lista.length == 0) {
            throw new IllegalArgumentException("La lista no puede estar vacía.");
        }

        // 1. Contamos las apariciones de cada valor (LinkedHashMap respeta el orden de aparición)
        Map<Integer, Integer> frecuencias = new LinkedHashMap<>();
        for (int n : lista) {
            frecuencias.merge(n, 1, Integer::sum);
        }

        // 2. Buscamos el máximo de apariciones
        int maxVeces = 0;
        for (int veces : frecuencias.values()) {
            if (veces > maxVeces) {
                maxVeces = veces;
            }
        }

        // 3. Si nadie se repite, no hay moda
        if (maxVeces == 1) {
            return "No hay moda: todos los valores aparecen una sola vez.";
        }

        // 4. Recogemos todos los valores que empatan en el máximo
        List<Integer> modas = new ArrayList<>();
        for (Map.Entry<Integer, Integer> e : frecuencias.entrySet()) {
            if (e.getValue() == maxVeces) {
                modas.add(e.getKey());
            }
        }

        return "Moda: " + modas + " (aparece " + maxVeces + " veces)";
    }
    @Override
    public double desviacionTipica(int[] lista){

        if (lista == null || lista.length == 0) {
            throw new IllegalArgumentException("La lista no puede estar vacía.");
        }

        double media = media(lista);

        double sumaDiferenciasAlCuadrado = 0;
        for (int i = 0; i < lista.length; i++) {
            sumaDiferenciasAlCuadrado += Math.pow(lista[i] - media, 2);
        }

        double varianza = sumaDiferenciasAlCuadrado / lista.length;
        return Math.sqrt(varianza); //no podemos usar nuestra funcion de raiz pq es para enteros


    }

}
