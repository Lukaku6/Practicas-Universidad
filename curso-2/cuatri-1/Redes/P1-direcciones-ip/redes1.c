#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <inttypes.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(void) {
    // IPv4
    struct in_addr binario4;
    char *IP = "193.110.128.200";

    // a binario v4
    if (inet_pton(AF_INET, IP, &binario4) != 1) {
        fprintf(stderr, "Formato de dirección IPv4 incorrecto\n");
        exit(EXIT_FAILURE);
    }

    // Extraer bytes

    printf("IPv4 original: %s\n", IP);
    unsigned char bytes[4]; 
    bytes[0]=(binario4.s_addr);//desplazamiento a la derecha >> 
    bytes[1]=(binario4.s_addr>>8); 
    bytes[2]=(binario4.s_addr>>16); 
    bytes[3]=(binario4.s_addr>>24); 
    printf("IP adress (separado en bytes) hexadecimal %X , %X, %X. %X. \n", bytes[0],bytes[1],bytes[2],bytes[3]);

    printf("IP adress (separado en bytes) binario %d , %d, %d. %d. \n", bytes[0],bytes[1],bytes[2],bytes[3]);



//a textual v4
char texto[INET_ADDRSTRLEN];
    if (inet_ntop(AF_INET, &binario4, texto, INET_ADDRSTRLEN) == NULL) {
        fprintf(stderr, "Error al convertir IPv4 a texto\n");
        exit(EXIT_FAILURE);
    }
    printf("IPv4 textual reconvertida: %s\n", texto);




// IPv6
struct in6_addr binario6;
char *IPv6 = "1080:0:0:0:8:800:200C:417A";

// a binario v6
if (inet_pton(AF_INET6, IPv6, &binario6) != 1) {
    fprintf(stderr, "Formato de dirección IPv6 incorrecto\n");
    exit(EXIT_FAILURE);
}

printf("IPv6 original: %s\n", IPv6);

// Extraer bytes (IPv6 son 16 bytes = 128 bits)
unsigned char bytes6[16];
for (int i = 0; i < 16; i++) {
    bytes6[i] = binario6.s6_addr[i];
    printf("Byte %2d: %3u (0x%02X)\n", i, bytes6[i], bytes6[i]);
}

// a textual v6
char texto2[INET6_ADDRSTRLEN];
if (inet_ntop(AF_INET6, &binario6, texto2, INET6_ADDRSTRLEN) == NULL) {
    fprintf(stderr, "Error al convertir IPv6 a texto\n");
    exit(EXIT_FAILURE);
}
printf("IPv6 textual reconvertida: %s\n", texto2);

//2

unsigned int puerto= 80;

unsigned short port_net= htons(puerto);

unsigned short port_back=ntohs(port_net) ;

printf("Puerto inicial:  %04X\n", puerto);

printf("Puerto convertido: %04X\n",  port_net);

printf("Puerto convertido inverso: %04X\n", port_back);

const char *ip_text = "193.110.128.200";
    struct in_addr ip_bin;

    // Convertir de string textual a binario (network order)
    if (inet_pton(AF_INET, ip_text, &ip_bin) != 1) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // ip_bin.s_addr está en orden de red
    unsigned int ip_net  = ip_bin.s_addr;      // network order
    unsigned int ip_host = ntohl(ip_net);      // convertir a host order
    unsigned int ip_back = htonl(ip_host);     // reconvertir a network order

    // Mostrar resultados
    printf("IP textual inicial   : %s\n", ip_text);
    printf("IP convertido(host)  : 0x%08X\n", ip_host);
    printf("IP convertido inverso (red)   : 0x%08X\n", ip_net);
    

    // Convertir otra vez a textual desde network order
    char ip_out[INET_ADDRSTRLEN];
    if (inet_ntop(AF_INET, &ip_host, ip_out, sizeof(ip_out)) == NULL) {
        perror("inet_ntop");
        exit(EXIT_FAILURE);
    }
    printf("IP textual desde binario (host): %s\n", ip_out);




    //3 en la terminal

    /*
    dig www.youtube.es A +short

    dig -x <IP> +short

    dig www.youtube.es AAAA +short

    dig -x <IPv6> +short

    dig usc.es NS +short
    dig <uno_de_los_NS> A +short
    dig <uno_de_los_NS> AAAA +short

    dig google.com MX +short
    dig aspmx.l.google.com A +short
    dig aspmx.l.google.com AAAA +short

    */

}