/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 8 de diciembre de 2024, 16:26
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROVINCIAS 63
#define MAX_TRIMESTRES 16

// Estructura para almacenar los datos de una provincia
typedef struct {
    char provincia[50];
    double precios[MAX_TRIMESTRES];
} ProvinciaData;

// Función para leer el archivo CSV
int leerArchivoCSV(const char *nombreArchivo, ProvinciaData provincias[], int *totalProvincias) {
    FILE *archivo = fopen(nombreArchivo, "r");
    if (!archivo) {
        perror("Error al abrir el archivo");
        return -1;
    }

    char linea[1024];
    int fila = 0;

    // Leer línea a línea
    while (fgets(linea, sizeof(linea), archivo)) {
        if (fila < 2) { // Saltar las primeras dos líneas de encabezado
            fila++;
            continue;
        }

        // Procesar línea
        char *token = strtok(linea, ",");
        if (!token) continue;

        ProvinciaData *provincia = &provincias[*totalProvincias];
        strncpy(provincia->provincia, token, sizeof(provincia->provincia));
        provincia->provincia[sizeof(provincia->provincia) - 1] = '\0';

        for (int i = 0; i < MAX_TRIMESTRES && (token = strtok(NULL, ",")); i++) {
            provincia->precios[i] = atof(token);
        }

        (*totalProvincias)++;
    }

    fclose(archivo);
    return 0;
}

// Función para validar si la provincia existe en los datos cargados
int validarProvincia(const char *provincia, ProvinciaData provincias[], int totalProvincias) {
    for (int i = 0; i < totalProvincias; i++) {
        if (strcasecmp(provincia, provincias[i].provincia) == 0) {
            return 1; // Provincia encontrada
        }
    }
    return 0; // Provincia no encontrada
}

// Función para solicitar datos al usuario con validación de entrada
void solicitarDatos(char *provincia, int *anio, int *trimestre, ProvinciaData provincias[], int totalProvincias) {
    char entrada[10]; // Buffer para almacenar la entrada del usuario

    // Solicitar la provincia y validar
    do {
        printf("Ingrese el nombre de la provincia: ");
        fgets(provincia, 50, stdin);
        provincia[strcspn(provincia, "\n")] = '\0'; // Eliminar salto de línea
        if (!validarProvincia(provincia, provincias, totalProvincias)) {
            printf("Provincia no encontrada. Inténtelo de nuevo.\n");
        } else {
            break;
        }
    } while (1);

    // Solicitar el año y validar
    do {
        printf("Ingrese el año (2020-2023): ");
        fgets(entrada, sizeof(entrada), stdin);
        if (sscanf(entrada, "%d", anio) == 1 && *anio >= 2020 && *anio <= 2023) {
            break; // Entrada válida
        }
        printf("Entrada inválida. Por favor, ingrese un año entre 2020 y 2023.\n");
    } while (1);

    // Solicitar el trimestre y validar
    do {
        printf("Ingrese el trimestre (1-4): ");
        fgets(entrada, sizeof(entrada), stdin);
        if (sscanf(entrada, "%d", trimestre) == 1 && *trimestre >= 1 && *trimestre <= 4) {
            break; // Entrada válida
        }
        printf("Entrada inválida. Por favor, ingrese un trimestre entre 1 y 4.\n");
    } while (1);
}

// Función para calcular la variación porcentual del precio en los 16 trimestres
double calcularVariacion(const ProvinciaData *provincia) {
    double precioInicial = provincia->precios[0];  // Trimestre 1 de 2020
    double precioFinal = provincia->precios[15];  // Trimestre 4 de 2023

    if (precioInicial == 0 || precioFinal == 0) {
        printf("No hay datos suficientes para calcular la variación de precios en la provincia %s.\n",
               provincia->provincia);
        return 0.0;
    }

    return ((precioFinal - precioInicial) / precioInicial) * 100;
}

// Función para buscar el precio promedio
void buscarPrecio(const char *provincia, int anio, int trimestre, ProvinciaData *provincias, int totalProvincias) {
    int baseAnio = 2020;
    int indiceTrimestre = (anio - baseAnio) * 4 + (trimestre - 1);

    for (ProvinciaData *p = provincias; p < provincias + totalProvincias; p++) {
        if (strcasecmp(provincia, p->provincia) == 0) {
            double precio = p->precios[indiceTrimestre];
            if (precio > 0) {
                printf("El precio promedio de la vivienda en %s durante el año %d, trimestre %d es: %.2f\n",
                       provincia, anio, trimestre, precio);
                double variacion = calcularVariacion(p);
                printf("La variación porcentual del precio en los 16 trimestres es: %.2f%%\n", variacion);
            } else {
                printf("No hay datos disponibles para %s en el año %d, trimestre %d.\n", provincia, anio, trimestre);
            }
            return;
        }
    }
    printf("No se encontraron datos para la provincia %s.\n", provincia);
}

// Función para escribir el CSV con la columna de variación porcentual
// Función para escribir el CSV con la columna de variación porcentual en el archivo original
void escribirCSVConVariacion(const char *nombreArchivo, ProvinciaData *provincias, int totalProvincias) {
    FILE *archivoSalida = fopen(nombreArchivo, "w");
    if (!archivoSalida) {
        perror("Error al abrir el archivo original para escribir");
        return;
    }

    // Escribir encabezados
    fprintf(archivoSalida, ",Año 2020,,,,Año 2021,,,,Año 2022,,,,Año 2023,,,Variación (%%)\n");
    fprintf(archivoSalida, "Trimestre,1,2,3,4,1,2,3,4,1,2,3,4,1,2,3,4\n");

    double maxVariacion = -1.0;
    char provinciaMax[50] = "";

    for (int i = 0; i < totalProvincias; i++) {
        double variacion = calcularVariacion(&provincias[i]);

        // Identificar la provincia con mayor variación
        if (variacion > maxVariacion) {
            maxVariacion = variacion;
            strncpy(provinciaMax, provincias[i].provincia, sizeof(provinciaMax));
            provinciaMax[sizeof(provinciaMax) - 1] = '\0';
        }

        // Escribir los datos de la provincia
        fprintf(archivoSalida, "%s", provincias[i].provincia);
        for (int j = 0; j < MAX_TRIMESTRES; j++) {
            fprintf(archivoSalida, ",%.2f", provincias[i].precios[j]);
        }
        fprintf(archivoSalida, ",%.2f\n", variacion);
    }

    fclose(archivoSalida);

    // Informar sobre la provincia con mayor aumento de precio
    if (maxVariacion >= 0) {
        printf("La provincia con mayor aumento de precio es %s con una variación de %.2f%%.\n",
               provinciaMax, maxVariacion);
    } else {
        printf("No se pudo calcular la provincia con mayor aumento de precio debido a datos insuficientes.\n");
    }
}

int main() {
    ProvinciaData provincias[MAX_PROVINCIAS];
    int totalProvincias = 0;

    if (leerArchivoCSV("AvgValueRealEstateTransactionsSpain.csv", provincias, &totalProvincias) != 0) {
        printf("No se pudo leer el archivo.\n");
        return 1;
    }

    char provincia[50];
    int anio, trimestre;
    solicitarDatos(provincia, &anio, &trimestre, provincias, totalProvincias);
    buscarPrecio(provincia, anio, trimestre, provincias, totalProvincias);
    escribirCSVConVariacion("AvgValueRealEstateTransactionsSpain.csv", provincias, totalProvincias);

    return 0;
}
