package monopoly;

public interface Comando {
    // Comandos básicos
    void comandoComprar(String nombreCasilla);
    void comandoHipotecar(String nombreCasilla);
    void comandoDeshipotecar(String nombreCasilla);
    void comandoEdificar(String tipoEdificio);
    void comandoVender(String tipoEdificio);
    void comandoLanzar();
    void comandoAcabar();
    void comandoListar(String parametro);
    void comandoMover(String destino);
    void comandoEstadisticas();
    void comandoVerTablero();
    void comandoVerJugador(String nombre);

    // Comandos de jugador
    void comandoCrearJugador(String nombre, String tipo);
    void comandoJugador();

    // Comandos de dados y cárcel
    void comandoLanzarDadosForzados(int dado1, int dado2);
    void comandoSalirCarcel();

    // Comandos de descripción
    void comandoDescribirJugador(String nombre);
    void comandoDescribirAvatar(String id);
    void comandoDescribirCasilla(String nombre);

    // Comandos de edificación
    void comandoEdificarConCantidad(String nombreCasilla, String tipoEdificio, int cantidad);
    void comandoListarEdificios();
    void comandoListarEdificiosGrupo(String colorGrupo);
    void comandoVenderConCantidad(String nombreCasilla, String tipoEdificio, int cantidad);

    // Comandos de estadísticas
    void comandoEstadisticasJugador(String nombre);

    // Comandos de tratos
    void comandoProponerTrato(String comando);
    void comandoAceptarTrato(String id);
    void comandoListarTratos();
    void comandoEliminarTrato(String id);
}