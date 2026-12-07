package Agentes;

import GUI.Vvendedor;
import jade.content.ContentElement;
import jade.content.lang.Codec;
import jade.content.lang.sl.SLCodec;
import jade.content.onto.Ontology;
import jade.content.onto.OntologyException;
import jade.content.onto.basic.Action;
import jade.core.AID;
import jade.core.Agent;
import jade.core.behaviours.Behaviour;
import jade.core.behaviours.CyclicBehaviour;
import jade.core.behaviours.OneShotBehaviour;
import jade.core.behaviours.TickerBehaviour;
import jade.domain.DFService;
import jade.domain.FIPAAgentManagement.DFAgentDescription;
import jade.domain.FIPAAgentManagement.Property;
import jade.domain.FIPAAgentManagement.ServiceDescription;
import jade.domain.FIPAException;
import jade.domain.FIPANames;
import jade.lang.acl.ACLMessage;
import jade.lang.acl.MessageTemplate;
import ontologia.CompraConfirmada;
import ontologia.Inscribirse;
import ontologia.Puja;
import ontologia.Subasta;
import ontologia.SubastasOntologyOntology;
import ontologia.impl.DefaultComprar;
import ontologia.impl.DefaultInicioSubasta;
import ontologia.impl.DefaultLibro;
import ontologia.impl.DefaultPuja;
import ontologia.impl.DefaultResultadoSubasta;
import ontologia.impl.DefaultSubasta;

import javax.swing.*;
import java.awt.GraphicsEnvironment;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.*;

public class Vendedor extends Agent {

    private static final long PLAZO_INSCRIPCION = 10000;   // 10 s antes del inicio
    private static final long PLAZO_RONDA = 10000;         // 10 s por ronda
    private static final long PLAZO_CONFIRMACION = 30000;  // espera máxima de la confirmación de compra
    private static final long PERIODO_LANZAMIENTO = 12000; // una subasta nueva cada 12 s

    private final Codec codec = new SLCodec();
    private final Ontology ontologia = SubastasOntologyOntology.getInstance();

    // Subastas leídas del fichero (o añadidas desde la ventana) que aún no se han lanzado (sin id todavía)
    private final Queue<Subasta> pendientes = new LinkedList<>();

    // Subastas lanzadas y no cerradas: idSubasta -> estado (incluye los inscritos)
    private final Map<String, EstadoSubasta> subastasActivas = new LinkedHashMap<>();

    private int contadorSubastas = 0;   // para generar "subasta-N"

    private TickerBehaviour lanzador = null;   // ticker de lanzamientos (null si está parado)
    private long ultimoLanzamiento = 0;        // para respetar los 12 s también con subastas añadidas a mano

    private Vvendedor gui = null;              // null si se ejecuta sin interfaz ("nogui")

    // Datos de una subasta activa que comparten AtenderInscripciones y su gestor.
    // No hace falta sincronizar: todos los comportamientos se ejecutan en el mismo hilo del agente.
    private static class EstadoSubasta {
        final Subasta subasta;
        final List<AID> inscritos = new ArrayList<>();  // todos los inscritos (reciben el resultado)
        final List<AID> nuevos = new ArrayList<>();     // inscritos tras el inicio, pendientes de su primer CFP
        boolean iniciada = false;                       // ya se envió el INFORM de inicio
        boolean finalizada = false;                     // ya se envió el resultado: no se admiten inscripciones

        // Solo para mostrarlo en la ventana
        String fase = "INSCRIPCIÓN (10 s)";
        int ronda = 0;
        int precio;
        String lider = "-";

        EstadoSubasta(Subasta subasta) {
            this.subasta = subasta;
            this.precio = subasta.getPrecioInicial();
        }
    }

    @Override
    protected void setup() {
        // Argumentos: [fichero de libros] [nogui]  (en cualquier orden)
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

        mostrar("Agente vendedor " + getAID().getName() + " está preparado.");

        getContentManager().registerLanguage(codec);
        getContentManager().registerOntology(ontologia);

        if (fichero != null) {
            cargarListaLibros(Path.of(fichero));
        } else {
            mostrar("sin fichero de libros, la cola empieza vacía.");
        }

        // Registro en el DF con el anuncio vacío; cada subasta nueva lo modifica
        publicarAnuncio();

        // Behaviour para atender inscripciones de compradores (AtenderInscripciones)
        addBehaviour(new CyclicBehaviour(this) {

            private final MessageTemplate plantilla = MessageTemplate.and(
                    MessageTemplate.MatchPerformative(ACLMessage.REQUEST),
                    MessageTemplate.MatchProtocol(FIPANames.InteractionProtocol.FIPA_REQUEST));

            @Override
            public void action() {
                ACLMessage msg = myAgent.receive(plantilla);
                if (msg == null) {
                    block();
                    return;
                }

                ACLMessage respuesta = msg.createReply();

                try {
                    ContentElement contenido = myAgent.getContentManager().extractContent(msg);

                    if (!(contenido instanceof Action)
                            || !(((Action) contenido).getAction() instanceof Inscribirse)) {
                        respuesta.setPerformative(ACLMessage.NOT_UNDERSTOOD);
                        myAgent.send(respuesta);
                        return;
                    }

                    Inscribirse inscripcion = (Inscribirse) ((Action) contenido).getAction();
                    String idSubasta = inscripcion.getIdSubasta();
                    EstadoSubasta estado = subastasActivas.get(idSubasta);
                    AID comprador = msg.getSender();

                    if (estado == null || estado.finalizada) {
                        // No existe, ya está cerrada o ya se publicó el resultado
                        respuesta.setPerformative(ACLMessage.REFUSE);
                        mostrar("rechazo a " + comprador.getLocalName()
                                + " en " + idSubasta + " (no existe o ya ha terminado)");
                    } else {
                        boolean esNuevo = !estado.inscritos.contains(comprador);
                        if (esNuevo) {
                            estado.inscritos.add(comprador);
                        }
                        respuesta.setPerformative(ACLMessage.AGREE);
                        mostrar(comprador.getLocalName()
                                + " inscrito en " + idSubasta + " (\"" + titulo(estado) + "\")");
                        refrescarGUI(estado);

                        // Si la subasta ya empezó, se le envía solo a él el inicio y entra en el siguiente CFP
                        if (esNuevo && estado.iniciada) {
                            estado.nuevos.add(comprador);
                            myAgent.getContentManager().fillContent(respuesta, contenido);
                            myAgent.send(respuesta);     // primero el AGREE, después el inicio
                            enviarInicio(estado.subasta, Collections.singletonList(comprador));
                            mostrar(comprador.getLocalName()
                                    + " se une a " + idSubasta + " ya empezada, entra en el siguiente CFP");
                            return;
                        }
                    }

                    myAgent.getContentManager().fillContent(respuesta, contenido);
                    myAgent.send(respuesta);

                } catch (Codec.CodecException | OntologyException e) {
                    respuesta.setPerformative(ACLMessage.NOT_UNDERSTOOD);
                    myAgent.send(respuesta);
                }
            }
        });

        // Lanzamiento: la primera subasta ahora y después una cada 12 s hasta vaciar la cola
        programarLanzamientos();
    }

    // Lanza ya la siguiente si han pasado 12 s desde la última, y arranca el ticker si quedan más en cola
    private void programarLanzamientos() {
        if (lanzador != null) return;   // el ticker ya está en marcha y se encargará

        if (!pendientes.isEmpty() && System.currentTimeMillis() - ultimoLanzamiento >= PERIODO_LANZAMIENTO) {
            lanzarSiguiente();
        }
        if (!pendientes.isEmpty()) {
            lanzador = new TickerBehaviour(this, PERIODO_LANZAMIENTO) {
                @Override
                protected void onTick() {
                    lanzarSiguiente();
                    if (pendientes.isEmpty()) {
                        stop();            // no quedan subastas por lanzar
                        lanzador = null;   // si luego se añade otra desde la ventana, se vuelve a crear
                    }
                }
            };
            addBehaviour(lanzador);
        }
    }

    private void lanzarSiguiente() {
        Subasta siguiente = pendientes.poll();
        if (siguiente != null) {
            ultimoLanzamiento = System.currentTimeMillis();
            crearSubasta(siguiente);
        }
        refrescarPendientes();
    }

    // Asigna id a la subasta, la marca como activa, la anuncia en el DF y arranca su gestor
    private void crearSubasta(Subasta subasta) {
        contadorSubastas++;
        String idSubasta = "subasta-" + contadorSubastas;
        subasta.setIdSubasta(idSubasta);

        EstadoSubasta estado = new EstadoSubasta(subasta);
        subastasActivas.put(idSubasta, estado);
        actualizarAnuncio();

        mostrar("[" + idSubasta + "] LANZADA \"" + titulo(estado)
                + "\" precio inicial " + subasta.getPrecioInicial() + ", incremento " + subasta.getIncremento()
                + ". Periodo de inscripción de " + PLAZO_INSCRIPCION / 1000 + " s");
        refrescarGUI(estado);

        addBehaviour(new GestorSubasta(this, estado));
    }

    // =====================================================================
    // Gestor de una subasta: máquina de estados con plazos mediante block(ms)
    // =====================================================================
    private class GestorSubasta extends Behaviour {

        private static final int INSCRIPCION = 0;
        private static final int RONDA = 1;
        private static final int ESPERANDO_CONFIRMACION = 2;
        private static final int CERRADA = 3;

        private final EstadoSubasta datos;
        private final String idSubasta;
        private final MessageTemplate plantilla;   // solo los mensajes de ESTA subasta

        private int estado = INSCRIPCION;
        private long finPlazo;                     // instante en que vence el plazo del estado actual

        // Datos de la ronda en curso
        private int ronda = 0;
        private int precio;
        private String replyWithRonda;
        private final List<ACLMessage> pujasRonda = new ArrayList<>();   // PROPOSE en orden de llegada
        private List<AID> pujadoresAnteriores = new ArrayList<>();       // quienes pujaron en la ronda anterior

        // Líder de la ronda anterior (por si en la siguiente no puja nadie)
        private AID liderAnterior;
        private int precioAnterior;

        // Resultado
        private AID ganador;
        private int precioFinal;

        GestorSubasta(Agent agente, EstadoSubasta datos) {
            super(agente);
            this.datos = datos;
            this.idSubasta = datos.subasta.getIdSubasta();
            this.plantilla = MessageTemplate.and(
                    MessageTemplate.MatchConversationId(idSubasta),
                    MessageTemplate.MatchProtocol(FIPANames.InteractionProtocol.FIPA_ENGLISH_AUCTION));
            this.precio = datos.subasta.getPrecioInicial();
        }

        @Override
        public void onStart() {
            finPlazo = System.currentTimeMillis() + PLAZO_INSCRIPCION;
        }

        @Override
        public void action() {
            switch (estado) {
                case INSCRIPCION:
                    accionInscripcion();
                    break;
                case RONDA:
                    accionRonda();
                    break;
                case ESPERANDO_CONFIRMACION:
                    accionConfirmacion();
                    break;
                default:
                    break;
            }
        }

        @Override
        public boolean done() {
            return estado == CERRADA;
        }

        // Devuelve true si el plazo ha vencido; si no, se bloquea el tiempo que falta.
        // block(ms) también se despierta al llegar cualquier mensaje, por eso se recalcula siempre.
        private boolean plazoVencido() {
            long resto = finPlazo - System.currentTimeMillis();
            if (resto > 0) {
                block(resto);
                return false;
            }
            return true;
        }

        private void log(String texto) {
            mostrar("[" + idSubasta + "] " + texto);
        }

        // Actualiza los datos de pantalla de esta subasta y refresca su fila
        private void pantalla(String fase, String lider) {
            datos.fase = fase;
            datos.ronda = ronda;
            datos.precio = precio;
            if (lider != null) datos.lider = lider;
            refrescarGUI(datos);
        }

        // ---------- INSCRIPCION: solo se espera a que pasen los 10 s ----------
        private void accionInscripcion() {
            if (!plazoVencido()) return;

            if (datos.inscritos.isEmpty()) {
                log("fin del periodo de inscripción sin inscritos -> se cierra sin vender");
                pantalla("CERRADA: sin inscritos", "-");
                cerrar();
                return;
            }

            log("INICIO de la subasta con " + nombres(datos.inscritos));
            datos.iniciada = true;
            enviarInicio(datos.subasta, datos.inscritos);
            datos.nuevos.clear();   // ya van todos en el primer CFP
            ronda = 1;
            enviarCFP(new ArrayList<>(datos.inscritos));
            estado = RONDA;
        }

        // ---------- RONDA: recoger los PROPOSE durante 10 s ----------
        private void accionRonda() {
            ACLMessage msg;
            while ((msg = myAgent.receive(plantilla)) != null) {
                procesarMensajeRonda(msg);
            }
            if (!plazoVencido()) return;
            finRonda();
        }

        private void procesarMensajeRonda(ACLMessage msg) {
            String emisor = msg.getSender().getLocalName();

            if (msg.getPerformative() == ACLMessage.NOT_UNDERSTOOD) {
                log(emisor + " no ha entendido el mensaje");
                return;
            }
            if (msg.getPerformative() != ACLMessage.PROPOSE) {
                log("mensaje inesperado de " + emisor + " (" + ACLMessage.getPerformative(msg.getPerformative()) + "), se ignora");
                return;
            }
            // Solo cuentan las pujas que responden al CFP de ESTA ronda
            if (!replyWithRonda.equals(msg.getInReplyTo())) {
                log("puja de " + emisor + " de otra ronda (" + msg.getInReplyTo() + "), se ignora");
                return;
            }
            for (ACLMessage anterior : pujasRonda) {
                if (anterior.getSender().equals(msg.getSender())) {
                    log("puja duplicada de " + emisor + ", se ignora");
                    return;
                }
            }
            try {
                ContentElement contenido = myAgent.getContentManager().extractContent(msg);
                if (!(contenido instanceof Puja) || ((Puja) contenido).getPrecio() != precio) {
                    log("puja de " + emisor + " con contenido no válido, se ignora");
                    return;
                }
            } catch (Codec.CodecException | OntologyException e) {
                log("no se puede leer la puja de " + emisor + ", se ignora");
                return;
            }
            pujasRonda.add(msg);
            log("ronda " + ronda + ": puja de " + emisor + " a " + precio + " (" + pujasRonda.size() + "ª)");
            // El primero que puja es el líder provisional de la ronda
            pantalla("RONDA " + ronda + ": " + pujasRonda.size() + " puja(s)",
                    pujasRonda.get(0).getSender().getLocalName());
        }

        // Pasados los 10 s: ACCEPT al primero, REJECT al resto y comprobar la condición de fin
        private void finRonda() {
            List<AID> pujadores = new ArrayList<>();
            for (ACLMessage puja : pujasRonda) {
                pujadores.add(puja.getSender());
            }
            log("FIN ronda " + ronda + " a " + precio + ": " + pujasRonda.size() + " puja(s) " + nombres(pujadores));

            for (int i = 0; i < pujasRonda.size(); i++) {
                ACLMessage respuesta = pujasRonda.get(i).createReply();
                respuesta.setPerformative(i == 0 ? ACLMessage.ACCEPT_PROPOSAL : ACLMessage.REJECT_PROPOSAL);
                rellenar(respuesta, crearPuja(precio));
                myAgent.send(respuesta);
            }

            if (pujadores.size() >= 2) {
                // Sigue la subasta: se recuerda el líder por si en la siguiente nadie puja
                liderAnterior = pujadores.get(0);
                precioAnterior = precio;
                log("líder provisional " + liderAnterior.getLocalName() + " a " + precio);
                pujadoresAnteriores = pujadores;
                precio += datos.subasta.getIncremento();
                ronda++;
                enviarCFP(pujadoresAnteriores);
            } else if (pujadores.size() == 1) {
                // Un solo pujador: gana al precio de esta ronda (no se sigue subiendo)
                terminar(pujadores.get(0), precio);
            } else if (ronda == 1) {
                log("nadie puja en la primera ronda -> no se vende");
                terminar(null, 0);
            } else {
                // Nadie puja: gana el primero de la ronda anterior al precio anterior
                terminar(liderAnterior, precioAnterior);
            }
        }

        // CFP a los que pujaron en la ronda anterior (o a todos en la primera) + los recién inscritos
        private void enviarCFP(List<AID> base) {
            List<AID> destinatarios = new ArrayList<>(base);
            for (AID nuevo : datos.nuevos) {
                if (!destinatarios.contains(nuevo)) destinatarios.add(nuevo);
            }
            datos.nuevos.clear();

            replyWithRonda = idSubasta + "-ronda-" + ronda;
            pujasRonda.clear();

            ACLMessage cfp = crearMensaje(ACLMessage.CFP, destinatarios);
            cfp.setReplyWith(replyWithRonda);
            rellenar(cfp, crearPuja(precio));
            myAgent.send(cfp);

            finPlazo = System.currentTimeMillis() + PLAZO_RONDA;
            log("RONDA " + ronda + ": CFP a " + precio + " para " + nombres(destinatarios));
            pantalla("RONDA " + ronda + ": esperando pujas", null);
        }

        // Envía el resultado a todos los inscritos y, si hay ganador, le pide la compra
        private void terminar(AID ganadorSubasta, int precioSubasta) {
            ganador = ganadorSubasta;
            precioFinal = precioSubasta;
            datos.finalizada = true;   // desde aquí se rechazan inscripciones

            DefaultResultadoSubasta resultado = new DefaultResultadoSubasta();
            resultado.setSubasta(datos.subasta);
            // Si no se vende, ganador debería ir vacío (es opcional), pero SL codifica los predicados por
            // posición y en la ontología "ganador" va antes que "vendido": un hueco vacío en medio no se
            // puede codificar. Por eso se pone el propio vendedor y lo que manda es vendido = false.
            resultado.setGanador(ganador != null ? ganador : getAID());
            resultado.setPrecio(precioFinal);
            resultado.setVendido(ganador != null);

            ACLMessage inform = crearMensaje(ACLMessage.INFORM, datos.inscritos);
            rellenar(inform, resultado);
            myAgent.send(inform);

            if (ganador == null) {
                log("RESULTADO: no se vende. Enviado a " + nombres(datos.inscritos));
                pantalla("CERRADA: no vendida", "-");
                cerrar();
                return;
            }

            log("RESULTADO: gana " + ganador.getLocalName() + " a " + precioFinal
                    + ". Enviado a " + nombres(datos.inscritos));

            DefaultComprar comprar = new DefaultComprar();
            comprar.setIdSubasta(idSubasta);
            comprar.setPrecio(precioFinal);
            ACLMessage request = crearMensaje(ACLMessage.REQUEST, Collections.singletonList(ganador));
            request.setReplyWith(idSubasta + "-compra");
            rellenar(request, new Action(ganador, comprar));
            myAgent.send(request);
            log("REQUEST Comprar enviado a " + ganador.getLocalName() + ", espero confirmación");

            precio = precioFinal;
            pantalla("ESPERANDO CONFIRMACIÓN", ganador.getLocalName());

            finPlazo = System.currentTimeMillis() + PLAZO_CONFIRMACION;
            estado = ESPERANDO_CONFIRMACION;
        }

        // ---------- ESPERANDO_CONFIRMACION: INFORM CompraConfirmada, REFUSE o plazo ----------
        private void accionConfirmacion() {
            ACLMessage msg;
            while ((msg = myAgent.receive(plantilla)) != null) {
                if (!msg.getSender().equals(ganador)) continue;   // solo interesa el ganador

                if (msg.getPerformative() == ACLMessage.INFORM) {
                    try {
                        ContentElement contenido = myAgent.getContentManager().extractContent(msg);
                        if (contenido instanceof CompraConfirmada) {
                            log("VENDIDO: " + ganador.getLocalName() + " confirma la compra a "
                                    + ((CompraConfirmada) contenido).getPrecio());
                            pantalla("CERRADA: VENDIDA", ganador.getLocalName());
                            cerrar();
                            return;
                        }
                    } catch (Codec.CodecException | OntologyException e) {
                        log("no se puede leer la confirmación de " + ganador.getLocalName());
                    }
                } else if (msg.getPerformative() == ACLMessage.REFUSE
                        || msg.getPerformative() == ACLMessage.NOT_UNDERSTOOD) {
                    log(ganador.getLocalName() + " rechaza la compra -> NO VENDIDA");
                    pantalla("CERRADA: compra rechazada", ganador.getLocalName());
                    cerrar();
                    return;
                }
            }
            if (!plazoVencido()) return;
            log("sin confirmación de " + ganador.getLocalName() + " en " + PLAZO_CONFIRMACION / 1000
                    + " s -> NO VENDIDA");
            pantalla("CERRADA: sin confirmación", ganador.getLocalName());
            cerrar();
        }

        // Quita la subasta de las estructuras y del anuncio del DF
        private void cerrar() {
            estado = CERRADA;
            subastasActivas.remove(idSubasta);
            actualizarAnuncio();
            log("CERRADA y retirada del DF");
        }

        private ACLMessage crearMensaje(int performativa, List<AID> destinatarios) {
            ACLMessage msg = new ACLMessage(performativa);
            for (AID aid : destinatarios) {
                msg.addReceiver(aid);
            }
            msg.setProtocol(FIPANames.InteractionProtocol.FIPA_ENGLISH_AUCTION);
            msg.setConversationId(idSubasta);
            msg.setLanguage(codec.getName());
            msg.setOntology(ontologia.getName());
            return msg;
        }

        private Puja crearPuja(int precioPuja) {
            DefaultPuja puja = new DefaultPuja();
            puja.setIdSubasta(idSubasta);
            puja.setPrecio(precioPuja);
            return puja;
        }
    }

    // INFORM InicioSubasta (lo usan el gestor al empezar y AtenderInscripciones con los que llegan tarde)
    private void enviarInicio(Subasta subasta, List<AID> destinatarios) {
        ACLMessage inform = new ACLMessage(ACLMessage.INFORM);
        for (AID aid : destinatarios) {
            inform.addReceiver(aid);
        }
        inform.setProtocol(FIPANames.InteractionProtocol.FIPA_ENGLISH_AUCTION);
        inform.setConversationId(subasta.getIdSubasta());
        inform.setLanguage(codec.getName());
        inform.setOntology(ontologia.getName());

        DefaultInicioSubasta inicio = new DefaultInicioSubasta();
        inicio.setSubasta(subasta);
        rellenar(inform, inicio);
        send(inform);
    }

    private void rellenar(ACLMessage msg, ContentElement contenido) {
        try {
            getContentManager().fillContent(msg, contenido);
        } catch (Codec.CodecException | OntologyException e) {
            e.printStackTrace();
        }
    }

    private static String titulo(EstadoSubasta estado) {
        return estado.subasta.getLibro().getTitulo();
    }

    private static String nombres(List<AID> aids) {
        List<String> lista = new ArrayList<>();
        for (AID aid : aids) {
            lista.add(aid.getLocalName());
        }
        return lista.toString();
    }

    // =====================================================================
    // Interfaz gráfica
    // =====================================================================

    // La ventana se construye en el hilo de Swing; invokeAndWait solo se usa aquí, en setup()
    private void crearVentana() {
        try {
            SwingUtilities.invokeAndWait(() -> gui = new Vvendedor(this));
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

    // Manda a la ventana una COPIA de los datos de la subasta (la ventana nunca toca las estructuras del agente)
    private void refrescarGUI(EstadoSubasta estado) {
        if (gui == null) return;
        gui.actualizarSubasta(estado.subasta.getIdSubasta(), titulo(estado), estado.fase, estado.ronda,
                estado.precio, nombres(estado.inscritos), estado.lider);
    }

    private void refrescarPendientes() {
        if (gui == null) return;
        List<String> titulos = new ArrayList<>();
        for (Subasta s : pendientes) {
            titulos.add(s.getLibro().getTitulo() + " (" + s.getPrecioInicial() + " +" + s.getIncremento() + ")");
        }
        gui.actualizarPendientes(titulos);
    }

    // Lo llama la ventana (hilo de Swing): el trabajo se hace en un comportamiento, en el hilo del agente
    public void anadirSubastaDesdeGUI(String tituloLibro, int precioInicial, int incremento) {
        addBehaviour(new OneShotBehaviour(this) {
            @Override
            public void action() {
                pendientes.add(nuevaSubasta(tituloLibro, precioInicial, incremento));
                mostrar("añadida a la cola \"" + tituloLibro + "\" (" + precioInicial + " +" + incremento + ")");
                refrescarPendientes();
                programarLanzamientos();
            }
        });
    }

    // Lo llama la ventana al cerrarse: doDelete() se puede llamar desde otro hilo
    public void cerrarDesdeGUI() {
        doDelete();
    }

    // =====================================================================
    // DF
    // =====================================================================

    // Registro inicial en el DF con el anuncio vacío (una sola vez)
    private void publicarAnuncio() {
        DFAgentDescription dfd = new DFAgentDescription();
        dfd.setName(getAID());
        try {
            DFService.register(this, dfd);
        } catch (FIPAException e) {
            e.printStackTrace();
        }
    }

    // Reconstruye el anuncio con un servicio "subasta" por cada subasta activa
    private void actualizarAnuncio() {
        DFAgentDescription dfd = new DFAgentDescription();
        dfd.setName(getAID());

        for (EstadoSubasta estado : subastasActivas.values()) {
            ServiceDescription sd = new ServiceDescription();
            sd.setType("subasta");
            sd.setName(titulo(estado));
            sd.addProperties(new Property("idSubasta", estado.subasta.getIdSubasta()));
            dfd.addServices(sd);
        }

        try {
            DFService.modify(this, dfd);
        } catch (FIPAException e) {
            e.printStackTrace();
        }
    }

    private void retirarAnuncio() {
        try {
            DFService.deregister(this);
        } catch (FIPAException e) {
            e.printStackTrace();
        }
    }

    @Override
    protected void takeDown() {
        retirarAnuncio();
        System.out.println(getLocalName() + ": vendedor finalizado.");
        if (gui != null) gui.cerrar();
    }

    private Subasta nuevaSubasta(String tituloLibro, int precioInicial, int incremento) {
        DefaultLibro libro = new DefaultLibro();
        libro.setTitulo(tituloLibro);

        DefaultSubasta subasta = new DefaultSubasta();
        subasta.setLibro(libro);
        subasta.setPrecioInicial(precioInicial);
        subasta.setIncremento(incremento);
        return subasta;   // el id se asigna al lanzarla
    }

    // Cada línea: titulo;precioInicial;incremento -> una Subasta de la ontología en la cola de pendientes
    private void cargarListaLibros(Path rutaArchivo) {
        try {
            List<String> lineas = Files.readAllLines(rutaArchivo, StandardCharsets.UTF_8);

            for (String linea : lineas) {
                if (linea.trim().isEmpty()) continue;

                String[] campos = linea.split(";");
                if (campos.length != 3) {
                    mostrar("línea mal escrita (titulo;precioInicial;incremento), se ignora: " + linea);
                    continue;
                }

                try {
                    pendientes.add(nuevaSubasta(campos[0].trim(),
                            Integer.parseInt(campos[1].trim()), Integer.parseInt(campos[2].trim())));
                } catch (NumberFormatException e) {
                    mostrar("precio o incremento no válido, se ignora: " + linea);
                }
            }
            mostrar(pendientes.size() + " subasta(s) cargada(s).");
            refrescarPendientes();
        } catch (IOException e) {
            mostrar("error al leer el fichero -> " + e.getMessage());
        }
    }
}
