package monopoly;

//Raíz de la jerarquía de cartas. El resto de clases de cartas heredan de esta clase.
 //Contiene los datos de cada carta y el método abstracto.

public abstract class Carta {
    // Atributos comunes a todas las cartas
    //protected porque las subclases las usan directamente
    // y no es necesario encapsularlas con getters/setters
    //ademas, no es necesario que sean privadas porque no hay clases externas que las usen directamente
    //y las subclases necesitan acceder a ellas


    protected int id;
    protected String tipo; // "Suerte" o "Comunidad"
    protected String descripcion;
    protected String accion; // "pagar", "cobrar", "mover", "carcel", "pagarTodos", "retroceder", "transporte", ...
    protected int cantidad; // cantidad asociada (si aplica)
    protected String destino; // casilla destino (si aplica)
    protected boolean pasarPorSalida; // si cobra al pasar por salida

    /// Constructor
    public Carta(int id, String tipo, String descripcion, String accion, int cantidad, String destino, boolean pasarPorSalida) {
        this.id = id;
        this.tipo = tipo;
        this.descripcion = descripcion;
        this.accion = accion;
        this.cantidad = cantidad;
        this.destino = destino;
        this.pasarPorSalida = pasarPorSalida;
    }

    // Getters (AccionSuerte / AccionCaja los usan)
    public int getId() { return id; }
    public String getTipo() { return tipo; }
    public String getDescripcion() { return descripcion; }
    public String getAccion() { return accion; }
    public int getCantidad() { return cantidad; }
    public String getDestino() { return destino; }
    public boolean isPasarPorSalida() { return pasarPorSalida; }

    @Override//sobrescribe el metodo toString de la clase Object
    public String toString() {
        return descripcion;
    }


     //Método: En el diseño actual la lógica concreta se mantiene en AccionSuerte / AccionCaja,
     //por eso la implementación en las subclases puede ser no-operativa.
     //Pero el método debe existir para cumplir con el diseño de la jerarquía.
    //Cada subclase implementa su propia acción.
    //Se deja abstracto para forzar a las subclases a implementarlo, aunque algunas lo dejen vacío.
    public abstract void accion();
}