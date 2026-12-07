package Agentes;

import jade.core.AID;
import jade.core.behaviours.TickerBehaviour;
import GUI.Vcomprador;

import jade.core.Agent;
import jade.core.behaviours.Behaviour;
import jade.core.behaviours.CyclicBehaviour;
import jade.core.behaviours.OneShotBehaviour;
import jade.domain.DFService;
import jade.domain.FIPAAgentManagement.SearchConstraints;
import jade.domain.FIPAException;
import jade.domain.FIPAAgentManagement.DFAgentDescription;
import jade.domain.FIPAAgentManagement.ServiceDescription;
import jade.lang.acl.ACLMessage;
import jade.content.lang.Codec;
import jade.content.lang.sl.SLCodec;
import jade.content.onto.Ontology;
import jade.content.onto.basic.Action;
import jade.content.ContentElement;
import jade.proto.SubscriptionInitiator;
import ontologia.SubastasOntologyOntology;
import jade.core.AID;
import jade.domain.FIPANames;
import jade.domain.FIPAAgentManagement.Property;
import jade.content.onto.OntologyException;
import ontologia.Inscribirse;
import ontologia.impl.DefaultInscribirse;
import ontologia.Comprar;
import ontologia.InicioSubasta;
import ontologia.Puja;
import ontologia.ResultadoSubasta;
import ontologia.impl.DefaultCompraConfirmada;
import jade.lang.acl.MessageTemplate;
import javax.swing.*;
import java.awt.GraphicsEnvironment;
import java.io.BufferedReader;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.*;


public class Comprador extends Agent {

    private Codec codec = new SLCodec();
    private Ontology ontologia = SubastasOntologyOntology.getInstance();
    private boolean enSala;

    // Subastas abiertas que anuncia el DF (idSubasta -> vendedor y título). Se guardan aunque al principio
    // no me interesen, para poder entrar más tarde (deseo nuevo desde la ventana o al volver a la sala).
    private Map<String, SubastaConocida> subastasConocidas = new HashMap<>();

    // Subastas a las que ya he pedido inscripción (para no inscribirme dos veces en la misma)
    private Set<String> subastasInscritas = new HashSet<>();

    private DFAgentDescription anuncioSala;   // mi anuncio "sala-subastas", para poder volver a entrar
    private Vcomprador gui = null;            // null si se ejecuta sin interfaz ("nogui")

    // Lo que sé de una subasta anunciada en el DF
    private static class SubastaConocida {
        final AID vendedor;
        final String titulo;

        SubastaConocida(AID vendedor, String titulo) {
            this.vendedor = vendedor;
            this.titulo = titulo;
        }
    }

    private Map<String, Integer> pujas = new HashMap<>();// Hashmap para almacenar los libros por los que va a pujar y su tope máximo (int, como los precios de la ontología)

    // Subastas en las que participo activamente (INSCRITO o PUJANDO): mientras haya alguna no salgo de la sala
    private Set<String> subastasActivas = new HashSet<>();

    @Override
    //se ejecuta una sola vez, al arrancar. Es solo la preparación: cargar datos, registrarse en el DF y añadir los comportamientos con addBehaviour
    protected void setup() {

        // Argumentos: [fichero de deseos] [nogui]  (en cualquier orden)
        String fichero = null;
        boolean sinGUI = GraphicsEnvironment.isHeadless();
        Object[] args = getArguments();
        if (args != null) {
            for (Object a : args) {
                String arg = a.toString().trim();
                if (arg.equalsIgnoreCase("nogui")) {
                    sinGUI = true;
                } else if (!arg.isEmpty()) {
                    fichero = arg;
                }
            }
        }

        if (!sinGUI) {
            crearVentana();
        }

        //carga de datos
        mostrar("Agente comprador " + getAID().getName() + " está preparado.");

        getContentManager().registerLanguage(codec);
        getContentManager().registerOntology(ontologia);

        if (fichero != null) {
            Path ruta = Path.of(fichero);
            cargarListaDeseos(ruta);
        } else {
            mostrar("sin fichero de deseos, empiezo con la lista vacía.");
        }
        refrescarDeseos();

        //registro en el DF (publico mi anuncio sala-subastas)

        DFAgentDescription dfd = new DFAgentDescription();
        dfd.setName(getAID()); //creo la descripción de mi agente con mi AID


        ServiceDescription sd = new ServiceDescription();
        sd.setType("sala-subastas");
        sd.setName(getLocalName()); //no es obligatorio

        dfd.addServices(sd);

        anuncioSala = dfd;   // lo guardo para volver a entrar desde la ventana
        entrarSala(dfd);



        // Añadir comportamientos

        // 1. Crear plantilla de búsqueda del DF a un anuncio de tipo subasta
        DFAgentDescription plantilla = new DFAgentDescription();
        ServiceDescription tipoSubasta = new ServiceDescription();
        tipoSubasta.setType("subasta");          // lo único que me importa: que sea de tipo "subasta"
        plantilla.addServices(tipoSubasta);

        // 2. Crear mensaje de suscripción a la subasta
        ACLMessage suscripcion = DFService.createSubscriptionMessage(this, getDefaultDF(), plantilla, new SearchConstraints());

        // 3. Comportamiento de suscripción: envía ese mensaje (automaticamente con subscriptionInitiator) y deja al agente esperando los avisos.
        // Cada aviso que llegue ejecuta tu handleInform

        addBehaviour(new SubscriptionInitiator(this, suscripcion) {

            @Override
            protected void handleInform(ACLMessage inform) { //esta funcion cunado reciba un mensaje este comprador ejecutará el codigo que hay en el interior
                try {
                    // El contenido del aviso es una lista de anuncios (uno por agente)
                    DFAgentDescription[] anuncios = DFService.decodeNotification(inform.getContent());

                    for (DFAgentDescription anuncio : anuncios) {

                        AID vendedor = anuncio.getName();               // quién publica el anuncio
                        Set<String> idsAnunciados = new HashSet<>();     // subastas abiertas de este vendedor

                        // Cada servicio del anuncio es una subasta
                        Iterator<?> servicios = anuncio.getAllServices();
                        while (servicios.hasNext()) {
                            ServiceDescription servicio = (ServiceDescription) servicios.next();

                            String titulo = servicio.getName().trim().toLowerCase();
                            String idSubasta = leerIdSubasta(servicio);

                            if (idSubasta == null) continue;                    // servicio sin id: lo ignoro
                            idsAnunciados.add(idSubasta);
                            if (subastasConocidas.containsKey(idSubasta)) continue;   // ya la conocía

                            // La guardo aunque no me interese ahora: podría interesarme más tarde
                            subastasConocidas.put(idSubasta, new SubastaConocida(vendedor, titulo));
                            mostrar("nueva subasta en la sala: \"" + titulo + "\" (" + idSubasta + ") de " + vendedor.getLocalName());
                            if (gui != null) {
                                gui.actualizarSubasta(idSubasta, titulo, vendedor.getLocalName(), "No inscrito", null, "");
                            }

                            intentarInscribirse(idSubasta);   // solo si estoy en la sala y está en mis deseos
                        }

                        // Las subastas de este vendedor que ya no aparecen en su anuncio se han cerrado
                        olvidarCerradas(vendedor, idsAnunciados);
                    }
                } catch (FIPAException e) {
                    e.printStackTrace();
                }

            }
        }); //fin del behaviour

    } //fin de setup




        // Busca la propiedad "idSubasta" que el vendedor pone en cada servicio de subasta
        private String leerIdSubasta(ServiceDescription servicio) {
            Iterator<?> propiedades = servicio.getAllProperties();
            while (propiedades.hasNext()) {
                Property p = (Property) propiedades.next();
                if (p.getName().equals("idSubasta")) {
                    return p.getValue().toString();
                }
            }
            return null;
        }


    // Se inscribe en una subasta conocida si estoy en la sala, me interesa y aún no participo.
    // Se llama al conocer una subasta nueva, al añadir un deseo y al volver a entrar en la sala.
    private void intentarInscribirse(String idSubasta) {
        SubastaConocida subasta = subastasConocidas.get(idSubasta);
        if (subasta == null) return;                         // ya no está abierta
        if (!enSala) return;                                 // no estoy en la sala
        if (subastasInscritas.contains(idSubasta)) return;   // ya participo en ella
        if (!pujas.containsKey(subasta.titulo)) return;      // no está en mi lista de deseos

        mostrar("me interesa \"" + subasta.titulo + "\" (" + idSubasta + ") del vendedor " + subasta.vendedor.getLocalName());
        inscribirse(subasta.vendedor, idSubasta, subasta.titulo);
    }

    private void revisarSubastas() {
        for (String idSubasta : new ArrayList<>(subastasConocidas.keySet())) {
            intentarInscribirse(idSubasta);
        }
    }

    // Quita de las conocidas las subastas de ese vendedor que ya no anuncia (cerradas)
    private void olvidarCerradas(AID vendedor, Set<String> abiertas) {
        Iterator<Map.Entry<String, SubastaConocida>> it = subastasConocidas.entrySet().iterator();
        while (it.hasNext()) {
            Map.Entry<String, SubastaConocida> entrada = it.next();
            String idSubasta = entrada.getKey();
            if (entrada.getValue().vendedor.equals(vendedor) && !abiertas.contains(idSubasta)) {
                it.remove();
                // Si no participé, la quito de la ventana; si participé, se queda con su resultado
                if (gui != null && !subastasInscritas.contains(idSubasta)) {
                    gui.quitarSubasta(idSubasta);
                }
            }
        }
    }


    private void inscribirse(AID vendedor, String idSubasta, String titulo){

        ACLMessage msg = new ACLMessage(ACLMessage.REQUEST);
        msg.addReceiver(vendedor);
        msg.setProtocol(FIPANames.InteractionProtocol.FIPA_REQUEST);
        msg.setConversationId(idSubasta);
        msg.setLanguage(codec.getName());
        msg.setOntology(ontologia.getName());

        Inscribirse inscripcion = new DefaultInscribirse();
        inscripcion.setIdSubasta(idSubasta);

        try {
            getContentManager().fillContent(msg, new Action(vendedor, inscripcion));
            send(msg); //enviamos el request de inscripcion a la subasta
            mostrar("inscripción enviada a " + idSubasta);
            subastasInscritas.add(idSubasta);
            // El comportamiento de participación recoge la respuesta y el resto de la subasta
            addBehaviour(new Participacion(vendedor, idSubasta, titulo));
        } catch (Codec.CodecException | OntologyException e) {
            e.printStackTrace();
        }

        //
    }


    // =====================================================================
    // Participación en una subasta (una instancia por subasta)
    // =====================================================================

    /*
    Un comprador puede estar interesado en varios libros a la vez. Creo esta clase para q aplique su propio filtro y solo lea los
    mensajes de la subasta concreta.

    */

    private class Participacion extends Behaviour {

        private static final int INSCRITO = 0;    // REQUEST enviado / AGREE recibido, aún no ha empezado
        private static final int PUJANDO = 1;     // subasta empezada, respondo a los CFP
        private static final int RETIRADO = 2;    // el precio superó mi máximo; solo espero el resultado
        private static final int TERMINADO = 3;

        /*
        Los 4 estados del comprador en esa subasta:

        INSCRITO: Ya pidió entrar, espera que empiece.

        PUJANDO: La subasta está viva y sigue respondiendo ofertas.

        RETIRADO: El precio subió por encima de su máximo; deja de pujar pero no se destruye aún porque quiere recibir el INFORM final para saber quién ganó.

        TERMINADO: Ya terminó. Resultado: fue rechazado, perdió o completó la compra.
        */

        private final AID vendedor;
        private final String idSubasta;
        private final String titulo;
        // El máximo NO se guarda aquí: se lee de "pujas" en cada CFP, así se puede cambiar (o quitar el
        // deseo para dejar de pujar) desde la ventana en mitad de la subasta. Nunca se envía en un mensaje.
        private final MessageTemplate plantilla;  // todos los mensajes llevan conversationId = idSubasta

        private int estado = INSCRITO;
        private boolean heGanado = false;

        // Solo para la ventana
        private Integer precioRonda = null;   // precio del último CFP recibido
        private String resultado = null;      // texto final cuando pasa a TERMINADO

        Participacion(AID vendedor, String idSubasta, String titulo) {
            super(Comprador.this);
            this.vendedor = vendedor;
            this.idSubasta = idSubasta;
            this.titulo = titulo;
            this.plantilla = MessageTemplate.MatchConversationId(idSubasta); //Filtro por conversationId para que si el comprador participa en "subasta-1" y "subasta-2" a la vez, cada Participacion coja únicamente sus propios mensajes.
            subastasActivas.add(idSubasta);   // cuenta como activa desde que pido la inscripción
        }

        @Override
        public void onStart() {
            pantalla("inscripción pedida");
        }

        @Override
        public void action() {
            //Busca en el buzón un mensaje con su idSubasta. Si no hay ninguno, duerme el comportamiento (block()) hasta que llegue uno.
            ACLMessage msg = myAgent.receive(plantilla);
            if (msg == null) {
                block();
                return;
            }

            try { //Clasifico cada mensaje según su tipo FIPA
                switch (msg.getPerformative()) {
                    case ACLMessage.AGREE:
                        log("inscripción aceptada");
                        cambiarEstado(INSCRITO);
                        break;

                    case ACLMessage.REFUSE:
                        log("inscripción rechazada");
                        resultado = "RECHAZADO";
                        cambiarEstado(TERMINADO);
                        break;

                    case ACLMessage.INFORM:
                        atenderInform(msg); //Puede ser el inicio de la subasta o el resultado final
                        break;

                    case ACLMessage.CFP:
                        atenderCFP(msg); //Nueva ronda de puja
                        break;

                    case ACLMessage.ACCEPT_PROPOSAL:
                        log("soy el LÍDER de la ronda (" + leerPuja(msg).getPrecio() + ")");
                        pantalla("soy el líder de la ronda " + leerPuja(msg).getPrecio());
                        break;

                    case ACLMessage.REJECT_PROPOSAL:
                        log("no soy el líder de la ronda (" + leerPuja(msg).getPrecio() + "), sigo en la subasta");
                        pantalla("no soy el líder (otro pujó antes), sigo");
                        break;

                        /*ACCEPT_PROPOSAL / REJECT_PROPOSAL: El vendedor avisa al cierre de cada ronda de si este comprador fue el más rápido en pujar (ACCEPT)
                        o si otro pujó antes en esa misma ronda (REJECT, aunque sigue dentro de la subasta para la siguiente ronda).*/

                    case ACLMessage.REQUEST:
                        atenderCompra(msg); //El vendedor le pide formalizar la compra tras haber ganado
                        break;

                    default:
                        log("mensaje inesperado: " + ACLMessage.getPerformative(msg.getPerformative()));
                }
            } catch (Codec.CodecException | OntologyException | ClassCastException e) {
                // No entiendo el contenido: se lo digo al vendedor
                log("no entiendo el mensaje " + ACLMessage.getPerformative(msg.getPerformative()) + " -> NOT_UNDERSTOOD");
                ACLMessage respuesta = msg.createReply();
                respuesta.setPerformative(ACLMessage.NOT_UNDERSTOOD);
                myAgent.send(respuesta);
            }
        }

        @Override
        public boolean done() {
            return estado == TERMINADO;
        }

        //Distingue qué tipo de INFORM envió el vendedor usando instanceof
        private void atenderInform(ACLMessage msg) throws Codec.CodecException, OntologyException {
            ContentElement contenido = myAgent.getContentManager().extractContent(msg);

            if (contenido instanceof InicioSubasta) { //Pasa de INSCRITO a PUJANDO
                log("empieza la subasta de \"" + titulo + "\"");
                cambiarEstado(PUJANDO);

            } else if (contenido instanceof ResultadoSubasta) { //Comprueba si vendido es true y si el AID ganador es el suyo
                ResultadoSubasta resultado = (ResultadoSubasta) contenido;
                AID ganador = resultado.getGanador();

                if (resultado.getVendido() && getAID().equals(ganador)) {
                    // He ganado: espero el REQUEST Comprar del vendedor
                    heGanado = true; //no cambia a TERMINADO todavía porque tiene que quedarse esperando el REQUEST Comprar del vendedor
                    log("RESULTADO: ¡he ganado a " + resultado.getPrecio() + "! Espero la petición de compra");
                    precioRonda = resultado.getPrecio();
                    pantalla("he ganado, espero la petición de compra");
                } else if (resultado.getVendido() && ganador != null) {
                    log("RESULTADO: gana " + ganador.getLocalName() + " a " + resultado.getPrecio());
                    this.resultado = "PERDIDA";
                    cambiarEstado(TERMINADO);
                    pantalla("ganó " + ganador.getLocalName() + " a " + resultado.getPrecio());
                } else {
                    log("RESULTADO: no se ha vendido");
                    this.resultado = "NO VENDIDA";
                    cambiarEstado(TERMINADO);
                    pantalla("nadie la ha comprado");
                }
                //los else y else if son por si ganó otro o quedó desierta

            } else {
                throw new OntologyException("INFORM con contenido inesperado");
            }
        }

        private void atenderCFP(ACLMessage msg) throws Codec.CodecException, OntologyException {
            Puja puja = leerPuja(msg);
            

            if (estado == INSCRITO) {
                cambiarEstado(PUJANDO);   // por si el CFP llega antes que el inicio
            }

            precioRonda = puja.getPrecio();
            Integer maximo = pujas.get(titulo);   // privado; se lee en cada ronda (puede cambiar desde la ventana)

            if (maximo != null && puja.getPrecio() <= maximo) {
                // Respondo con la misma Puja; createReply copia conversationId, protocolo e inReplyTo
                ACLMessage propuesta = msg.createReply();
                propuesta.setPerformative(ACLMessage.PROPOSE);
                myAgent.getContentManager().fillContent(propuesta, puja);
                myAgent.send(propuesta);
                log("PUJO a " + puja.getPrecio());
                pantalla("he pujado a " + puja.getPrecio());
            } else {
                // No respondo: me retiro pero sigo esperando el resultado
                if (maximo == null) {
                    log("\"" + titulo + "\" ya no está en mi lista de deseos, me RETIRO");
                } else {
                    log("precio " + puja.getPrecio() + " supera mi máximo, me RETIRO");
                }
                cambiarEstado(RETIRADO);
                pantalla("retirado, espero el resultado");
            }
        }

        private void atenderCompra(ACLMessage msg) throws Codec.CodecException, OntologyException {
            ContentElement contenido = myAgent.getContentManager().extractContent(msg);
            Comprar comprar = (Comprar) ((Action) contenido).getAction();   // si no lo es -> NOT_UNDERSTOOD

            // El comprador siempre acepta la compra
            DefaultCompraConfirmada confirmacion = new DefaultCompraConfirmada();
            confirmacion.setIdSubasta(comprar.getIdSubasta());
            confirmacion.setPrecio(comprar.getPrecio());

            ACLMessage respuesta = msg.createReply();
            respuesta.setPerformative(ACLMessage.INFORM);
            myAgent.getContentManager().fillContent(respuesta, confirmacion);
            myAgent.send(respuesta);

            pujas.remove(titulo);   // ya tengo el libro: lo quito de la lista de deseos
            refrescarDeseos();
            log("COMPRA CONFIRMADA de \"" + titulo + "\" a " + comprar.getPrecio()
                    + (heGanado ? "" : " (sin haber recibido el resultado)"));
            resultado = "GANADA";
            precioRonda = comprar.getPrecio();
            cambiarEstado(TERMINADO);
            pantalla("comprado por " + comprar.getPrecio());
        }

        private Puja leerPuja(ACLMessage msg) throws Codec.CodecException, OntologyException {
            return (Puja) myAgent.getContentManager().extractContent(msg);
        }

        // Cambia el estado y mantiene actualizado el conjunto de subastas activas
        private void cambiarEstado(int nuevo) {
            estado = nuevo;
            if (nuevo == INSCRITO || nuevo == PUJANDO) {
                subastasActivas.add(idSubasta);
            } else {
                subastasActivas.remove(idSubasta);
            }
            pantalla(null);
        }

        private String textoEstado() {
            switch (estado) {
                case INSCRITO:  return "INSCRITO";
                case PUJANDO:   return heGanado ? "GANADOR (pagando)" : "PUJANDO";
                case RETIRADO:  return heGanado ? "GANADOR (pagando)" : "RETIRADO";
                default:        return resultado != null ? resultado : "TERMINADO";
            }
        }

        // Manda a la ventana el estado de esta participación (detalle null = deja el anterior)
        private void pantalla(String detalle) {
            if (gui != null) {
                gui.actualizarSubasta(idSubasta, titulo, vendedor.getLocalName(), textoEstado(), precioRonda, detalle);
            }
        }

        private void log(String texto) {
            mostrar("[" + idSubasta + "] " + texto);
        }
    }




    private void entrarSala(DFAgentDescription dfd){
        try {
            DFService.register(this, dfd);
            enSala = true;
            mostrar("estoy en la sala de subastas.");
            if (gui != null) gui.actualizarSala(true);
            revisarSubastas();   // al volver a entrar me inscribo en las abiertas que me interesen
        } catch (FIPAException e) {
            e.printStackTrace();
        }

    }


    // Solo sale de la sala si no participa activamente en ninguna subasta
    private void salirSala(){
        if (!subastasActivas.isEmpty()) {
            mostrar("no puedo salir de la sala, participo en " + subastasActivas);
            if (gui != null) gui.avisar("No puedes salir de la sala: participas en " + subastasActivas
                    + ".\nEspera a que terminen (o a quedar RETIRADO).");
            return;
        }
        darseDeBaja();
        mostrar("he salido de la sala.");
    }


    // Solo borra el anuncio del DF, sin comprobaciones
    private void darseDeBaja(){

        try {
            DFService.deregister(this);
            enSala = false;
            if (gui != null) gui.actualizarSala(false);
        } catch (FIPAException e) {
            e.printStackTrace();
        }
    }


    @Override
    protected void takeDown() {
        // Al morir el agente no se comprueba nada: si sigue en la sala, se da de baja
        if (enSala) {
            darseDeBaja();
        }
        System.out.println(getLocalName() + ": comprador finalizado.");
        if (gui != null) gui.cerrar();
    }


    // =====================================================================
    // Interfaz gráfica
    // =====================================================================

    // La ventana se construye en el hilo de Swing; invokeAndWait solo se usa aquí, en setup()
    private void crearVentana() {
        try {
            SwingUtilities.invokeAndWait(() -> gui = new Vcomprador(this));
            gui.mostrar();
        } catch (Exception e) {
            System.err.println(getLocalName() + ": no se pudo abrir la ventana, sigo sin interfaz -> " + e);
            gui = null;
        }
    }

    // Escribe en consola y, si hay ventana, también en su registro
    private void mostrar(String texto) {
        System.out.println(getLocalName() + ": " + texto);
        if (gui != null) gui.anadirLog(texto);
    }

    // Manda a la ventana una COPIA de la lista de deseos (la ventana nunca toca el mapa del agente)
    private void refrescarDeseos() {
        if (gui != null) gui.actualizarDeseos(new TreeMap<>(pujas));
    }

    // Los métodos ...DesdeGUI los llama la ventana desde el hilo de Swing. No tocan nada directamente:
    // añaden un comportamiento, que JADE ejecuta en el hilo del agente (así no hay problemas de concurrencia).

    public void anadirDeseoDesdeGUI(String titulo, int maximo) {
        addBehaviour(new OneShotBehaviour(this) {
            @Override
            public void action() {
                String clave = titulo.trim().toLowerCase();
                pujas.put(clave, maximo);
                mostrar("deseo \"" + clave + "\" con máximo " + maximo);
                refrescarDeseos();
                revisarSubastas();   // entrada dinámica: si ya hay una subasta abierta de ese libro, me inscribo
            }
        });
    }

    public void quitarDeseoDesdeGUI(String titulo) {
        addBehaviour(new OneShotBehaviour(this) {
            @Override
            public void action() {
                pujas.remove(titulo);
                mostrar("quito \"" + titulo + "\" de la lista de deseos (si estaba pujando, me retiro en la siguiente ronda)");
                refrescarDeseos();
            }
        });
    }

    public void entrarSalaDesdeGUI() {
        addBehaviour(new OneShotBehaviour(this) {
            @Override
            public void action() {
                if (!enSala) entrarSala(anuncioSala);
            }
        });
    }

    public void salirSalaDesdeGUI() {
        addBehaviour(new OneShotBehaviour(this) {
            @Override
            public void action() {
                if (enSala) salirSala();
            }
        });
    }

    // doDelete() se puede llamar desde otro hilo; takeDown() hará la baja del DF
    public void cerrarDesdeGUI() {
        doDelete();
    }




    private void cargarListaDeseos(Path rutaArchivo) {

        String separador = ";";
        try (BufferedReader lector = Files.newBufferedReader(rutaArchivo, StandardCharsets.UTF_8)) {

            String linea;

            while ((linea = lector.readLine()) != null) {

                String[] partes = linea.split(separador);       // ["La celestina "; " 20"]

                if (partes.length != 2) {                        // línea vacía o mal escrita
                    continue;
                }

                String titulo = partes[0].trim().toLowerCase();  // "la celestina"
                String precioTexto = partes[1].trim();           // "20"

                try {
                    int precioMaximo = Integer.parseInt(precioTexto);
                    pujas.put(titulo, precioMaximo);
                } catch (NumberFormatException e) {
                    mostrar("precio no válido, se ignora la línea: " + linea);
                }
            }



            System.out.println("Fin del archivo.");

        } catch (IOException e) {
            mostrar("no se pudo leer " + rutaArchivo + ", empiezo con la lista vacía.");
        }
    }
    }
