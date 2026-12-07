/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 7 de diciembre de 2024, 17:21
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_EMAIL 256

// Estructura para almacenar los datos dinámicamente
typedef struct {
    char *email;
    char *firstName;
    char *lastName;
    long position;
} EmailIndex;

// Función para validar un correo electrónico
int isValidEmail(const char *email) {
    const char *at = strchr(email, '@');
    const char *dot = strrchr(email, '.');
    return at && dot && at < dot;
}

// Función para leer un campo con posibles comillas
char *readField(char **line) {
    char *start = *line;
    char *field;

    if (*start == '\"') {
        start++;
        char *end = strchr(start, '\"');
        if (!end) return NULL;

        field = strndup(start, end - start);
        *line = end + 2; // Saltar la coma después de las comillas
    } else {
        char *end = strchr(start, ',');
        if (end) {
            field = strndup(start, end - start);
            *line = end + 1;
        } else {
            field = strdup(start);
            *line += strlen(start);
        }
    }

    return field;
}

// Función para procesar una línea CSV
int parseCSVLine(char *line, char **email, char **firstName, char **lastName) {
    char *cursor = line;

    // Leer los campos necesarios
    for (int i = 0; i < 10; i++) {
        char *field = readField(&cursor);
        if (!field) return 0;

        if (i == 2) *firstName = field;          // Nombre
        else if (i == 3) *lastName = field;     // Apellido
        else if (i == 9) *email = field;        // Email
        else free(field);                       // Liberar campos innecesarios
    }

    return 1;
}

// Función principal
int main() {
    FILE *csvFile = fopen("customers-1000.csv", "r");
    FILE *binFile = fopen("customers.dat", "wb");
    if (!csvFile || !binFile) {
        perror("Error abriendo los archivos");
        if (csvFile) fclose(csvFile);
        if (binFile) fclose(binFile);
        return 1;
    }

    char line[MAX_LINE];
    EmailIndex *indexTable = NULL;
    int indexCount = 0;

    // Saltar la cabecera
    if (!fgets(line, MAX_LINE, csvFile)) {
        fprintf(stderr, "Error: El archivo CSV está vacío.\n");
        fclose(csvFile);
        fclose(binFile);
        return 1;
    }

    while (fgets(line, MAX_LINE, csvFile)) {
        char *email = NULL, *firstName = NULL, *lastName = NULL;

        if (!parseCSVLine(line, &email, &firstName, &lastName)) {
            fprintf(stderr, "Advertencia: Línea malformada ignorada.\n");
            continue;
        }

        // Guardar en el archivo binario
        long position = ftell(binFile);
        size_t firstNameLen = strlen(firstName) + 1;
        size_t lastNameLen = strlen(lastName) + 1;
        size_t emailLen = strlen(email) + 1;

        fwrite(&firstNameLen, sizeof(size_t), 1, binFile);
        fwrite(firstName, firstNameLen, 1, binFile);
        fwrite(&lastNameLen, sizeof(size_t), 1, binFile);
        fwrite(lastName, lastNameLen, 1, binFile);
        fwrite(&emailLen, sizeof(size_t), 1, binFile);
        fwrite(email, emailLen, 1, binFile);

        // Actualizar el índice
        indexTable = realloc(indexTable, (indexCount + 1) * sizeof(EmailIndex));
        if (!indexTable) {
            perror("Error asignando memoria para el índice");
            free(email);
            free(firstName);
            free(lastName);
            fclose(csvFile);
            fclose(binFile);
            return 1;
        }
        indexTable[indexCount].email = email;
        indexTable[indexCount].position = position;
        indexCount++;

        free(firstName);
        free(lastName);
    }

    fclose(csvFile);
    fclose(binFile);

    // Búsqueda interactiva
    char searchEmail[MAX_EMAIL];
    printf("Introduce el correo a buscar: ");
    scanf("%255s", searchEmail);

    if (!isValidEmail(searchEmail)) {
        printf("El correo ingresado no es válido.\n");
        for (int i = 0; i < indexCount; i++) free(indexTable[i].email);
        free(indexTable);
        return 1;
    }

    // Buscar en el índice
    binFile = fopen("customers.dat", "rb");
    if (!binFile) {
        perror("Error abriendo el archivo binario");
        for (int i = 0; i < indexCount; i++) free(indexTable[i].email);
        free(indexTable);
        return 1;
    }

    for (int i = 0; i < indexCount; i++) {
        if (strcmp(indexTable[i].email, searchEmail) == 0) {
            fseek(binFile, indexTable[i].position, SEEK_SET);

            size_t firstNameLen, lastNameLen, emailLen;
            fread(&firstNameLen, sizeof(size_t), 1, binFile);
            char *firstName = malloc(firstNameLen);
            fread(firstName, firstNameLen, 1, binFile);

            fread(&lastNameLen, sizeof(size_t), 1, binFile);
            char *lastName = malloc(lastNameLen);
            fread(lastName, lastNameLen, 1, binFile);

            printf("Correo encontrado: Nombre=%s, Apellido=%s\n", firstName, lastName);

            free(firstName);
            free(lastName);
            fclose(binFile);
            for (int i = 0; i < indexCount; i++) free(indexTable[i].email);
            free(indexTable);
            return 0;
        }
    }

    printf("Correo no encontrado.\n");
    fclose(binFile);
    for (int i = 0; i < indexCount; i++) free(indexTable[i].email);
    free(indexTable);
    return 0;
}
