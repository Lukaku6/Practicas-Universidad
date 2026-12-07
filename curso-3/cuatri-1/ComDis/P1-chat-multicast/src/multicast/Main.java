package multicast;
import java.util.Scanner;

/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */

/**
 *
 * @author lukas
 */

//para ejecutar: java -jar Multicast.jar


public class Main {
    public static void main(String[] args) {
    Scanner scanner = new Scanner(System.in);
    
        
    
        System.out.print("Introduce tu nickname: ");
        String nickname = scanner.nextLine();
        scanner.close();
        System.out.println("Preparando todo para " + nickname);
        
        Usuario usr = new Usuario(nickname);
        
        usr.iniciaInterfazUsuario();
        usr.iniciarMulticast();
        
        
        
        
}
}
