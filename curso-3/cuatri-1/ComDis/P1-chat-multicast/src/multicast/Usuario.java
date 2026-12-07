/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Main.java to edit this template
 */
package multicast;

import java.io.IOException;
import java.net.DatagramPacket;
import java.net.MulticastSocket;
import java.net.InetAddress;
import java.net.InetSocketAddress;
import java.net.NetworkInterface;
import java.nio.charset.StandardCharsets;
import javax.swing.JTextArea;
import javax.swing.SwingUtilities;

/**
 *
 * @author lukas
 */
public class Usuario {

    /**
     * @param args the command line arguments
     */
    
    private String nickname;
    VUsuario vusr;
    HiloReceptor thr;
    MulticastSocket socket = null;
    
    public Usuario() {
        this.nickname = "";
    }
    
    public Usuario(String nickname){
        this.nickname = nickname;
        this.vusr = new VUsuario(this); /////////////////////////////
    }
    
    
    public void iniciaInterfazUsuario(){
    
        vusr.setVisible(true); //funcion q no tenemos q definir nosotros pq la hereda de JFrame
    }
    
    public void iniciarMulticast(){
        
        //crear el socket con los valores hardcodeados de IP  239.1.2.3 y puerto 6000
        String ipMulticast = "239.1.2.3";
        int puerto = 6000;
        
        try {
        // 1. Crear el socket en el puerto correspondiente
        socket = new MulticastSocket(puerto);

        // 2. Definir la dirección del grupo
        InetAddress grupo = InetAddress.getByName(ipMulticast);
        
        //en el socket ya teniamos el puerto, ahora, gracias al joinGroup(grupo), tmb tenemos la ip.
        //no necesitamos nada mas
        
        socket.joinGroup(grupo); // salta aviso pq funciona pero es una forma obsoleta de hacerlo
        
        System.out.println("Conectado con éxito a " + ipMulticast + ":" + puerto);
        
        /* ALTERNATIVA MODERNA:
        
        // 3. Unimos el puerto y la direccion en una misma variable, q será la direccion del socket.
        
            InetSocketAddress grupoAddress = new InetSocketAddress(grupo, puerto);
        
        // 4. Obtener la interfaz de red por defecto
        
            NetworkInterface netIf = NetworkInterface.getByInetAddress(InetAddress.getLocalHost());

        // 5. Unirse al grupo
        
            socket.joinGroup(grupoAddress, netIf);
        
        */
        
        
        }catch (IOException e) {
        System.err.println("Error al iniciar el socket Multicast: " + e.getMessage());
        }
        
        this.thr = new HiloReceptor(this.socket, this.nickname, this);
        this.thr.start();
        
    }
    
    public void enviarMsj(String msj){
    
        if (msj == null || msj.isBlank()) {
        return; // No enviamos mensajes vacíos
        }
     
        try {
            
        // 1. Formatear el mensaje según el protocolo obligatorio: NICKNAME: MENSAJE
        String textoFormateado =this.nickname + ":" + msj + "\n";
        byte[] buffer = textoFormateado.getBytes(StandardCharsets.UTF_8); //contenedor en formato de bytes del mensaje recibido (en lugar de formato string) -> es lo q permite enviar la red
        
        InetAddress ipGrupo = InetAddress.getByName("239.1.2.3");
        int puerto = 6000;
        DatagramPacket paquete = new DatagramPacket(buffer, buffer.length, ipGrupo, puerto);
        this.socket.send(paquete);
        System.out.println(textoFormateado); //esto para imprimir por terminal los msj propios. No es obligatorio pero no está de mas
        
        }catch (IOException e) {
        System.err.println("Error al enviar el mensaje por Multicast: " + e.getMessage());
    }
    }
    
    public String getNombre(){
        return this.nickname;
    }
}
