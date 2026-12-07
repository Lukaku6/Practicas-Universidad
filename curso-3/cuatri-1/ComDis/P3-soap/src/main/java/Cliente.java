import jakarta.xml.ws.Service;
import jakarta.xml.ws.WebServiceException;
import javax.xml.namespace.QName;
import java.net.MalformedURLException;
import java.net.URL;
import java.util.Scanner;


//ruta de la build: P3_SOAP/build/classes/java/main

//instrucciones de ejecucion de cliente: ./gradlew runCliente --console=plain  desde la raiz del proyecto

//instrucciones de ejecucion de servidor ./gradlew runServidor desde la raiz del proyecto

//es preciso tener configurado correctamente java y JAVA_HOME, de no tenerlo, estos son los comandos para configurarlo.

/*

sudo apt update
sudo apt install openjdk-21-jdk
java -version

*/
public class Cliente {

    private static Calculadora calculadora;
    private static Analizador_txt analizador;
    private static Scanner sc = new Scanner(System.in);

    public static void main(String[] args) {

        if (args.length > 0) {
            System.out.println("No se admiten argumentos.");
            System.out.println("Uso: java p2.Cliente");
            return;
        }

        try {
            System.out.println("Introduce la URL del servicio de calculadora. Ejemplo: http://localhost:8080/miCalculadora");
            String enlaceCalc = sc.nextLine().trim();

            // ?wsdl pide al servidor el XML que describe el servicio, en lugar de ejecutar una operación
            URL wsdlURL_Calc = new URL(enlaceCalc + "?wsdl");
            QName qnameCalc = new QName("http://calculadora/", "Calculadora"); //tienen q coincidir con el serviceName y targetNameSpace de las clases que implementan el codigo

            System.out.println("Introduce la URL del servicio de analizador de textos. Ejemplo: http://localhost:8080/miAnalizador");
            String enlaceAnalizador = sc.nextLine().trim();

            URL wsdlURL_Analizador = new URL(enlaceAnalizador + "?wsdl");
            QName qnameText = new QName("http://analizadorTextos/", "AnalizadorTextos");

            Service servicioCalc = Service.create(wsdlURL_Calc, qnameCalc);
            calculadora = servicioCalc.getPort(Calculadora.class);//debemos usar la interfaz, no la clase que implementa

            Service servicioText = Service.create(wsdlURL_Analizador, qnameText);
            analizador = servicioText.getPort(Analizador_txt.class); //debemos usar la interfaz, no la clase que implementa

            desplegarMenu();

        } catch (MalformedURLException e) {
            System.err.println("URL mal formada: " + e.getMessage());
        } catch (WebServiceException e) {
            // se produce al crear el proxy si el servidor no está o el QName no coincide con el WSDL
            System.err.println("No se pudo conectar con el servicio: " + e.getMessage());
        } finally {
            sc.close(); // se cierra una sola vez, al final
        }
    }


    private static void desplegarMenu() {
        boolean salir = false;
        while (!salir) {
            System.out.println("\n=== MENÚ ===");
            System.out.println("--- Calculadora ---");
            System.out.println(" 1. Suma");
            System.out.println(" 2. Resta");
            System.out.println(" 3. Multiplicación");
            System.out.println(" 4. División");
            System.out.println(" 5. Potencia");
            System.out.println(" 6. Raíz cuadrada");
            System.out.println(" 7. Logaritmo neperiano");
            System.out.println(" 8. Máximo de una lista");
            System.out.println(" 9. Mínimo de una lista");
            System.out.println("10. Media de una lista");
            System.out.println("11. Mediana de una lista");
            System.out.println("12. Moda de una lista");
            System.out.println("13. Desviación típica de una lista");
            System.out.println("--- Analizador de textos ---");
            System.out.println("14. Contar palabras");
            System.out.println("15. Contar caracteres");
            System.out.println("16. Contar frases");
            System.out.println("17. Apariciones de una palabra");
            System.out.println("18. Palabra más usada");
            System.out.println("19. Palabra menos usada");
            System.out.println("20. Reemplazar palabra");
            System.out.println(" 0. Salir");
            System.out.print("Opción: ");

            try {
                int opcion = Integer.parseInt(sc.nextLine().trim());

                switch (opcion) {
                    case 1:
                        System.out.println("Resultado: " + calculadora.suma(leerEntero(sc, "Sumando 1: "), leerEntero(sc, "Sumando 2: ")));
                        break;
                    case 2:
                        System.out.println("Resultado: " + calculadora.resta(leerEntero(sc, "Minuendo: "), leerEntero(sc, "Sustraendo: ")));
                        break;
                    case 3:
                        System.out.println("Resultado: " + calculadora.multiplicacion(leerEntero(sc, "Factor 1: "), leerEntero(sc, "Factor 2: ")));
                        break;
                    case 4:
                        System.out.println("Resultado: " + calculadora.division(leerEntero(sc, "Dividendo: "), leerEntero(sc, "Divisor: ")));
                        break;
                    case 5:
                        System.out.println("Resultado: " + calculadora.potencia(leerEntero(sc, "Base: "), leerEntero(sc, "Exponente: ")));
                        break;
                    case 6:
                        System.out.println("Resultado: " + calculadora.raiz(leerEntero(sc, "Número: ")));
                        break;
                    case 7:
                        System.out.println("Resultado: " + calculadora.logaritmo(leerEntero(sc, "Número: ")));
                        break;
                    case 8:
                        System.out.println("Resultado: " + calculadora.maximo(leerLista(sc)));
                        break;
                    case 9:
                        System.out.println("Resultado: " + calculadora.minimo(leerLista(sc)));
                        break;
                    case 10:
                        System.out.println("Resultado: " + calculadora.media(leerLista(sc)));
                        break;
                    case 11:
                        System.out.println("Resultado: " + calculadora.mediana(leerLista(sc)));
                        break;
                    case 12:
                        System.out.println("Resultado: " + calculadora.moda(leerLista(sc)));
                        break;
                    case 13:
                        System.out.println("Resultado: " + calculadora.desviacionTipica(leerLista(sc)));
                        break;
                    case 14:
                        System.out.println("Resultado: " + analizador.contarPalabras(leerTexto(sc, "Texto: ")));
                        break;
                    case 15:
                        System.out.println("Resultado: " + analizador.contarCaracteres(leerTexto(sc, "Texto: ")));
                        break;
                    case 16:
                        System.out.println("Resultado: " + analizador.contarFrases(leerTexto(sc, "Texto: ")));
                        break;
                    case 17:
                        System.out.println("Resultado: " + analizador.contarApariciones(leerTexto(sc, "Texto: "), leerTexto(sc, "Palabra: ")));
                        break;
                    case 18:
                        System.out.println("Resultado: " + analizador.palabraMasUsada(leerTexto(sc, "Texto: ")));
                        break;
                    case 19:
                        System.out.println("Resultado: " + analizador.palabraMenosUsada(leerTexto(sc, "Texto: ")));
                        break;
                    case 20:
                        System.out.println("Resultado: " + analizador.reemplazarPalabra(
                                leerTexto(sc, "Texto: "),
                                leerTexto(sc, "Palabra a reemplazar: "),
                                leerTexto(sc, "Palabra nueva: ")));
                        break;
                    case 0:
                        salir = true;
                        break;
                    default:
                        System.out.println("Opción no válida.");
                }
            } catch (NumberFormatException e) {
                System.err.println("Entrada no válida: se esperaba un número entero.");
            } catch (WebServiceException e) {
                // fallo de comunicación o excepción lanzada por el servicio (p. ej. división entre 0)
                System.err.println("Error en la llamada al servicio: " + e.getMessage());
            }
        }
    }

    private static int leerEntero(Scanner sc, String mensaje) {
        System.out.print(mensaje);
        return Integer.parseInt(sc.nextLine().trim());
    }

    private static String leerTexto(Scanner sc, String mensaje) {
        System.out.print(mensaje);
        return sc.nextLine();
    }

    private static int[] leerLista(Scanner sc) {
        System.out.print("Números separados por espacios: ");
        String entrada = sc.nextLine().trim();

        if (entrada.isEmpty()) {
            throw new IllegalArgumentException("La lista no puede estar vacía.");
        }

        String[] partes = entrada.split("\\s+");
        int[] lista = new int[partes.length];

        for (int i = 0; i < partes.length; i++) {
            lista[i] = Integer.parseInt(partes[i]);
        }

        return lista;
    }
}