/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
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



//si hay dos nicknames iguales, tal y como se ha diseñado esta practica, el programa no funciona bn, es lo q hay (culpa del enunciado) --> se debe a q son procesos
//independientes, por tanto, no puedo en el main, impedir q pongan nicknames repetidos, pq no tengo acceso a los nicknames de los otros procesos.

//Puedo enviar el texto al jTextAreaChat sin matarme pq el constructor obligaba a recibir la referencia

public class HiloReceptor extends Thread {
    
    private final MulticastSocket socket;
    private final String nickname;
    private final Usuario usr;
    
    
    public HiloReceptor(MulticastSocket socket, String nickname, Usuario usr) {
        super();
        this.socket = socket;
        this.nickname = nickname;
        this.usr = usr;
    }
    
    @Override
    public void run(){
    
        String msjString;
        
        try {
            
        byte[] buffer = new byte[1000];
        DatagramPacket msjIn = new DatagramPacket(buffer, buffer.length);

        while (true) {
            
                socket.receive(msjIn);

                msjString = new String(msjIn.getData(),0,msjIn.getLength(),StandardCharsets.UTF_8);

                int sepIndex = msjString.indexOf(":");

                if (sepIndex != -1) {

                    String emisor = msjString.substring(0, sepIndex);

                    if (!emisor.equals(this.nickname)) {
                        this.usr.vusr.printearMensaje(msjString);
                    }
                }
            }
        
        }catch (IOException e) {
        System.err.println("Error al enviar el mensaje por Multicast: " + e.getMessage());
        }
    }
    
}
