/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 10 de octubre de 2024, 10:28
 */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char Pais_code[4];      // Código del país
    char Serie_code[17];    // Código de la serie
    double numero[10];      // Array de valores para los años
    int D_inicio;           // Año de inicio
    int D_final;            // Año de finalización
} DatosEmpregos;

DatosEmpregos *vAustria; // Puntero global para las estructuras

// Función para leer el archivo TXT y guardar los datos en una estructura
void save_struct(FILE *txt) {
    if (txt == NULL) {
        printf("Error al abrir el archivo TXT.\n");
        exit(1);
    }

    int numLines = 0;
    char linea[250];

    // Contar el número de líneas en el archivo TXT
    while (fgets(linea, sizeof(linea), txt)) {
        numLines++;
    }

    // Reservar memoria para las estructuras
    vAustria = (DatosEmpregos *)malloc(sizeof(DatosEmpregos) * numLines);
    if (vAustria == NULL) {
        printf("Error al asignar memoria.\n");
        fclose(txt);
        exit(1);
    }

    // Reiniciar el puntero del archivo al principio
    rewind(txt);

    // Leer las líneas del archivo TXT y almacenar en la estructura
    int k = 0; // Índice de registro
    while (fgets(linea, sizeof(linea), txt) != NULL) {
        char *plinea = linea;
        int n = 0;

        // Leer código de país y código de serie
        sscanf(plinea, "%s %s %n", vAustria[k].Pais_code, vAustria[k].Serie_code, &n);
        plinea += n;

        // Establecer valores iniciales para los años
        vAustria[k].D_inicio = 2007; // Ejemplo de año de inicio
        vAustria[k].D_final = 2016; // Ejemplo de año de finalización

        // Leer los valores asociados a cada año
        int numYears = vAustria[k].D_final - vAustria[k].D_inicio + 1;
        for (int i = 0; i < numYears; i++) {
            sscanf(plinea, "%lf %n", &vAustria[k].numero[i], &n);
            plinea += n;
        }
        k++;
    }

    fclose(txt);
}

// Función para crear el archivo .dat con los registros
void create_dat(int numRecords) {
    FILE *dat = fopen("AUT_jobs_2007_2016.dat", "wb");
    if (dat == NULL) {
        printf("Error al crear el archivo .dat.\n");
        exit(1);
    }

    // Escribir los registros en el archivo .dat
    fwrite(vAustria, sizeof(DatosEmpregos), numRecords, dat);
    fclose(dat);

    printf("Archivo .dat creado exitosamente con %d registros.\n", numRecords);
}

int main() {
    // Abrir el archivo TXT
    FILE *txt = fopen("AUT_jobs_2007_2016.txt", "r");
    if (txt == NULL) {
        printf("Error al abrir el archivo TXT.\n");
        return 1;
    }

    // Guardar los datos en estructuras
    save_struct(txt);

    // Crear el archivo .dat
    create_dat(10); // Número de registros (ajustar según sea necesario)

    // Liberar memoria asignada
    free(vAustria);

    return 0;
}
//mirar la modificacion de TEO al ej 8 para corregir la creación del DAT

