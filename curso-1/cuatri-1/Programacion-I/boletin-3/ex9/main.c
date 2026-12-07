/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 22 de noviembre de 2024, 15:41
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef  struct { //esta struct tiene los mismos campos que las del Dat pero a mayores tiene *numero [10] que aún no sé para que sirve
    char name_pais[4];
    char serie_pais[17];
    float *numero[10]; 
    int D_inicio;
    int D_final;
}DatosEmpregos;
DatosEmpregos *vAustria; //creamos un array de structs de tamaño dinamico aunque podría ser de 10 perfectamente porque queremos saber la info de las 10 structs que hay almacenadas en el dat 

int same_strings(char str1[], char str2[]) { //comprueba que dos cadenas sean iguales yendo elemento a elemento y es util para comparar el serie_code de entrada con los almacenados
    
    
    if(strlen(str1) != strlen(str2)) {
        return 1;
    }
    for(int i = 0; i < strlen(str1); i++) {
        if(str1[i] != str2[i]) {
            return 1;
        }
    }
    return 0;
}
void read_struct(FILE *dat) { //lee las estructuras guardadas en el dat 
    if(dat == NULL) {
        printf("No se ha encontrado el archivo binario");
        exit(1);
    }
    vAustria = (DatosEmpregos *)malloc(sizeof(DatosEmpregos)*10); //queremos manipular un total de 10 struct almacenadas en el Dat
    fread(vAustria, sizeof(*vAustria), 10, dat); //Esta linea basta para haber cargado todos los datos del .Dat en 10 structs porque está especificando que 
    //del archivo Dat, lee 10 bloques del tamaño de DatosEmpregos y transfierelos al Array de estructuras vAustria
}

double calcular_mediana(FILE *dat, char serie_mediana[]) {
    
    if (dat == NULL) {
        printf("No se ha encontrado el archivo binario");
        exit(1);
    }
    read_struct(dat);
    double mediana;
    int NumDatos = vAustria[0].D_final-vAustria[0].D_inicio+1;
    for(int i = 0; i < 10; i++) {
        if(same_strings(serie_mediana, vAustria[i].serie_pais) == 0){
            if(NumDatos % 2 == 0) {
                char dato1[17];
                sprintf(dato1, "%.13lf", vAustria[i].numero[NumDatos / 2]);
                double float1 = atof(dato1);
                char dato2[17];
                sprintf(dato2, "%.13lf", vAustria[i].numero[(NumDatos / 2) - 1]);
                double float2 = atof(dato2);
                //printf("%.13lf, %.13lf",float1, float2);
                mediana = (float1 + float2)/2;
                //printf("%.13lf", mediana);
                return mediana;
                //diferencia entre sprintf y snprintf
                //sprintf, en vez de imprimir por pantalla, guarda lo que imprimiría en un array que se suele llamar buffer
                //snprintf hace lo mismo que sprintf pero trunca los datos a imprimir si se excede la memoria de buffer preestablecida, en vez de sobrepasar la memoria  y generar problemas. Evita desbordamientos
                //para hacer el buffer mas grande tienes que hacerlo dinamico desde el principio.
            }
            if(NumDatos % 2 == 1) {
                char dato1[17];
                sprintf(dato1, "%.13lf", vAustria[i].numero[(NumDatos / 2) - 1]);
                mediana = atof(dato1);
                return mediana;
            }
        }
    }
    printf("\nValor de serie non disponible");
    exit(1);
}

typedef struct {
    float *pvalores[10]; // Por dificil que parezca, esto es un array de punteros, es decir, un array de posiciones de memoria, concretamente de 10, así que es correcto.
    //de todas formas, sabemos que siempre hay 10 float, así que no tiene sentido indicar 10 punteros, podemos hacer un array de 10 floats y ya está
    //Sin embargo, como en este programa se extraen datos de un archivo a parte, si son necesarios los punteros.
}Resultado;

Resultado datos_ano(FILE *dat, int ano) { 
    Resultado resultado;
    if(dat == NULL) {
        printf("\nError de apertura del archivo");
        exit(1);
    }
    read_struct(dat); //llamamos a la función
    if(vAustria[0].D_inicio<=ano && ano<=vAustria[0].D_final) {  //mientras sea un año valido el introducido
        
        
        for (int k=0; k<10; k++) { //guardamos en la nueva struct el float de cada linea del año introducido por el usuario
            resultado.pvalores[k] = vAustria[k].numero[ano - vAustria[k].D_inicio];
    //pvalores[0] guardará el float de la primera struct del año indicado
   //este año indicado se obtiene restandole el D_inicio, que ya venia guardado en el Dat, por eso no habia que guardarlo
            }
        }
    else {
        printf("\nAño no válido");
        exit(1);
    }
    return resultado;
    //creo que aqui no habria que hacer free resultado porque es una variable local y no le hemos hecho reserva dinamica de memoria.
}
int main() { //lee del archivo binario y te da la opcion de acceder a todos los datos de un año o consultar la mediana de un año concreto (introduciendo la serie code)
    int modo;
    Resultado datos;
    FILE *dat = fopen("AUT_jobs_2007_2016.dat", "rb");
    //read_struct(dat);
    printf("Pulse (1) para acceder aos datos gardados nun ano concreto (2007-2016) \nPulse (2) para consultar os datos dun campo en concreto (debe introducir o campo correspondente)\n ->");
    scanf("%d", &modo); //el modo 1 me da una columna, no una fila, ojo con eso.
    switch (modo) {
        case 1:
        int ano;
        printf("\nIntroduzca o ano a consultar: "); scanf("%d", &ano);
        datos = datos_ano(dat, ano);  //llamamos a la funcion y almacenamos en la struct Resultados los 10 floats del año indicado
        printf("\nOs valores obtidos son: ");
        for (int i = 0; i < 10; i++) {
            printf("\n %.13lf",datos.pvalores[i]); //imprimimos cada float almacenado en la estructura
        }
        break;
        case 2:
             printf("\nIntroduzca o codigo de serie correspondente (Exemplo: SL.EMP.WORK.MA.ZS)");
            char serie_code[17]; //leemos serie code y al llamar a la funcion calcular mediana, verificamos previamente que el codigo introducido coincide con algún codigo de serie
            scanf("%s", &serie_code);
            printf("\nEl valor de la mediana es: %.13lf",calcular_mediana(dat, serie_code));
           
            
    break;
    default: printf("Opcion no valida");
            }
                  
           
     
    free(vAustria); //libero la memoria del array de structs, aunq se podía hacer con stack este ejercicio
    return 0;   
}
//tips para memoria heap y stack.
// por cada malloc que aparezca, debemos hacer un free()cuando la dejemos de necesitar, es decir, en nuestro caso, cuando ya todos los datos estén almacenados.

//la pregunta que me queda es si es necesario escribir la struct al principio y si tiene que ser exactamente con los mismos campos porque no se como lee cada struct.
//lo más correcto sería definir exactamente la misma struct que las structs que se almacenaron el el .Dat, mismos campos en mismo orden, para que se conserve el orden al hacer el fread, pero el compilador, 
//tras haber modificado la struct ha añadido huecos para realinear la información, pero me ha safado el compilador, no está bien hecho.