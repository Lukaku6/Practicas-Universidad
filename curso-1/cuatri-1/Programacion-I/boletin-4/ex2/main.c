/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 22 de noviembre de 2024, 15:39
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef  struct { 
    char name_pais[4];
    char serie_pais[17];
    float *numero[10]; //numero de floats que hay en cada línea
    int D_inicio;
    int D_final;
}DatosEmpregos;
DatosEmpregos *vAustria; //creamos puntero global

int same_strings(char str1[], char str2[]) { //compara dos cadenas yendo caracter a caracter
    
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
void read_struct(FILE *dat) { //leemos todo el archivo y los datos los almacenamos en el struct
    if(dat == NULL) {
        printf("No se ha encontrado el archivo binario");
        exit(1);
    }
    vAustria = (DatosEmpregos *)malloc(sizeof(DatosEmpregos)*10); 
    
    fread(vAustria, sizeof(*vAustria), 10, dat); 
    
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
    float *pvalores[10];
}Resultado;

Resultado datos_ano(FILE *dat, int ano) { 
    Resultado resultado;
    if(dat == NULL) {
        printf("\nError de apertura del archivo");
        exit(1);
    }
    read_struct(dat);
    if(vAustria[0].D_inicio<=ano && ano<=vAustria[0].D_final) { 
        
        
        for (int k=0; k<10; k++) { //guardamos en la nueva struct el valor del año introducido por el usuario
            resultado.pvalores[k] = vAustria[k].numero[ano - vAustria[k].D_inicio];
    
            }
        }
    else {
        printf("\nAño no válido");
        exit(1);
    }
    return resultado;
}
// Obtener todos los valores de una serie y mostrarlos
void Consulta_campo(FILE *file, char *campo) { //esta es la nueva funcion que hay que incluir
    read_struct(file);//siempre que llamamos a una funcion hay que llamar a la funcion que nos lee los datos del .Dat. Si hubiesemos incluido el read_struct en los case del main nos hubiera liado más mandarle los argumentos a la funcion pero no tendríamos que llamar en cada función

    for (int i = 0; i < 10; i++) { //hacemos bucle sabiendo que hay 10 serie codes
        if (same_strings(vAustria[i].serie_pais, campo)) { //si coincide el serie code de la iésima struct con la que puso el usuario,
            int numDatos = vAustria[i].D_final - vAustria[i].D_inicio + 1; //habra 10 floats pero los calculamos por quedar de putos amos

            printf("\nLos valores de la serie %s son:\n", campo);
            for (int j = 0; j < numDatos; j++) {
                printf("%.2f ", vAustria[i].numero[j]); //si es la struct adecuada, imprimimos todos y cada uno de los elementos acumulados en el campo de valores, es decir, los floats
            }
            printf("\n");
            return;
        }
    }

    // Si no se encuentra la serie
    printf("Serie no encontrada.\n");
    exit(1);
}

int main() {
    FILE *dat = fopen("AUT_jobs_2007_2016.dat", "rb");
    if (dat == NULL) {
        printf("Error al abrir el archivo.\n");
        return 1;
    }

    int modo;
    printf("Pulse (1) para acceder a los datos guardados en un año concreto (2007-2016)\n");
    printf("Pulse (2) para consultar la mediana de un campo concreto\n");
    printf("Pulse (3) para acceder a los datos de una serie\n");
    printf("-> ");
    scanf("%d", &modo);

    switch (modo) {
        case 1: {
            int ano;
            printf("\nIntroduzca el año a consultar: ");
            scanf("%d", &ano);

            Resultado datos = datos_ano(dat, ano);

            printf("\nLos valores obtenidos son: ");
            for (int i = 0; i < 10; i++) {
                printf("\n%.2f", datos.pvalores[i]);
            }

0
            break;
        }
        case 2: {
            char serie_code[17];
            printf("\nIntroduzca el código de serie correspondiente: ");
            scanf("%s", serie_code);

            double mediana = calcular_mediana(dat, serie_code);
            printf("\nEl valor de la mediana es: %.2f\n", mediana);

            break;
        }
        case 3: {
            char serie_code[17];
            printf("\nIntroduzca el código de serie correspondiente: ");
            scanf("%s", serie_code);

            Consulta_campo(dat, serie_code);
            break;
        }
        default:
            printf("Opción no válida\n");
    }

    // Liberar memoria
    for (int i = 0; i < 10; i++) {
        free(vAustria[i].numero);
    }
    free(vAustria);

    fclose(dat);
    return 0;
}
//este ej es muy parecido al 9, así que solo explicaré los cambios.
//primeramente,ofrezco 3 opciones porque ahora incluyo lo de imprimir todos los valores de una serie.