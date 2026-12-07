/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 6 de diciembre de 2024, 20:42
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Estructura de un contacto
typedef struct {
    char nombre[50];
    char telefono[15];
    char email[50];
} Contacto;

// Prototipos de funciones
Contacto** agregarContacto(Contacto **agenda, int *tamano, int *capacidad);
Contacto** eliminarContacto(Contacto **agenda, int *tamano);
void buscarContacto(Contacto **agenda, int tamano);
void mostrarContactos(Contacto **agenda, int tamano);

// Función para validar un número de teléfono (solo números)
int esNumeroTelefonoValido(const char *telefono) {
    for (int i = 0; telefono[i] != '\0'; i++) {
        if (!isdigit(telefono[i])) {
            return 0;
        }
    }
    return 1;
}

// Función para validar un correo electrónico
int esCorreoValido(const char *correo) {
    return (strchr(correo, '@') != NULL && strchr(correo, '.') != NULL);
}

// Función para limpiar el búfer de entrada
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    Contacto **agenda = NULL; // Puntero al array dinámico
    int tamano = 0, capacidad = 2; // Estado inicial
    agenda = (Contacto **)malloc(capacidad * sizeof(Contacto *));
    if (!agenda) {
        printf("Error al asignar memoria.\n");
        return 1;
    }

    int opcion;

    do {
        printf("\n=== Agenda de Contactos ===\n");
        printf("1. Añadir contacto\n");
        printf("2. Buscar contacto\n");
        printf("3. Eliminar contacto\n");
        printf("4. Mostrar todos los contactos\n");
        printf("5. Salir\n");
        printf("Seleccione una opción: ");
        if (scanf("%d", &opcion) != 1) {
            printf("Opción no válida. Por favor, intente de nuevo.\n");
            limpiarBuffer(); // Limpiar el búfer si la entrada no es un número
            continue;
        }

        switch (opcion) {
            case 1:
                agenda = agregarContacto(agenda, &tamano, &capacidad);
                break;

            case 2:
                if (tamano == 0) {
                    printf("No es posible buscar el contacto porque la agenda está vacía.\n");
                } else {
                    buscarContacto(agenda, tamano);
                }
                break;

            case 3:
                if (tamano == 0) {
                    printf("No es posible eliminar el contacto porque la agenda está vacía.\n");
                } else {
                    agenda = eliminarContacto(agenda, &tamano);
                }
                break;

            case 4:
                if (tamano == 0) {
                    printf("La agenda está vacía. No hay contactos para mostrar.\n");
                } else {
                    mostrarContactos(agenda, tamano);
                }
                break;

            case 5:
                printf("Saliendo del programa...\n");
                break;

            default:
                printf("Opción no válida. Por favor, intente de nuevo.\n");
        }
    } while (opcion != 5);

    // Liberar la memoria asignada a la agenda
    for (int i = 0; i < tamano; i++) {
        free(agenda[i]);
    }
    free(agenda);

    return 0;
}

Contacto** agregarContacto(Contacto **agenda, int *tamano, int *capacidad) {
    if (*tamano == *capacidad) {
        *capacidad *= 2;
        Contacto **nuevoArray = (Contacto **)realloc(agenda, (*capacidad) * sizeof(Contacto *));
        if (!nuevoArray) {
            printf("Error al redimensionar la memoria.\n");
            return agenda;
        }
        agenda = nuevoArray;
    }

    Contacto *nuevoContacto = (Contacto *)malloc(sizeof(Contacto));
    if (!nuevoContacto) {
        printf("Error al asignar memoria para el contacto.\n");
        return agenda;
    }

    printf("Ingrese el nombre del contacto: ");
    limpiarBuffer();
    fgets(nuevoContacto->nombre, 50, stdin);
    nuevoContacto->nombre[strcspn(nuevoContacto->nombre, "\n")] = '\0';

    do {
        printf("Ingrese el teléfono del contacto (solo números): ");
        fgets(nuevoContacto->telefono, 15, stdin);
        nuevoContacto->telefono[strcspn(nuevoContacto->telefono, "\n")] = '\0';
        if (!esNumeroTelefonoValido(nuevoContacto->telefono)) {
            printf("Teléfono inválido. Intente de nuevo.\n");
        }
    } while (!esNumeroTelefonoValido(nuevoContacto->telefono));

    do {
        printf("Ingrese el correo electrónico del contacto: ");
        fgets(nuevoContacto->email, 50, stdin);
        nuevoContacto->email[strcspn(nuevoContacto->email, "\n")] = '\0';
        if (!esCorreoValido(nuevoContacto->email)) {
            printf("Correo electrónico inválido. Intente de nuevo.\n");
        }
    } while (!esCorreoValido(nuevoContacto->email));

    agenda[*tamano] = nuevoContacto;
    (*tamano)++;

    printf("Contacto añadido con éxito.\n");
    return agenda;
}

Contacto** eliminarContacto(Contacto **agenda, int *tamano) {
    char nombre[50];
    int encontrado = -1;

    printf("Ingrese el nombre del contacto a eliminar: ");
    limpiarBuffer();
    fgets(nombre, 50, stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    for (int i = 0; i < *tamano; i++) {
        if (strcmp(agenda[i]->nombre, nombre) == 0) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        printf("Contacto no encontrado.\n");
        return agenda;
    }

    free(agenda[encontrado]);
    for (int i = encontrado; i < *tamano - 1; i++) {
        agenda[i] = agenda[i + 1];
    }

    (*tamano)--;
    printf("Contacto eliminado con éxito.\n");
    return agenda;
}

void buscarContacto(Contacto **agenda, int tamano) {
    int opcion;
    printf("Buscar contacto por:\n");
    printf("1. Nombre\n");
    printf("2. Correo electrónico\n");
    printf("Seleccione una opción: ");
    if (scanf("%d", &opcion) != 1) {
        printf("Opción no válida. Intente de nuevo.\n");
        limpiarBuffer();
        return;
    }

    char criterio[50];
    int encontrado = 0;

    switch (opcion) {
        case 1:
            printf("Ingrese el nombre del contacto: ");
            limpiarBuffer();
            fgets(criterio, 50, stdin);
            criterio[strcspn(criterio, "\n")] = '\0';
            for (int i = 0; i < tamano; i++) {
                if (strcmp(agenda[i]->nombre, criterio) == 0) {
                    printf("\nContacto encontrado:\n");
                    printf("Nombre: %s\n", agenda[i]->nombre);
                    printf("Teléfono: %s\n", agenda[i]->telefono);
                    printf("Correo: %s\n", agenda[i]->email);
                    encontrado = 1;
                    break;
                }
            }
            break;

        case 2:
            printf("Ingrese el correo electrónico del contacto: ");
            limpiarBuffer();
            fgets(criterio, 50, stdin);
            criterio[strcspn(criterio, "\n")] = '\0';
            for (int i = 0; i < tamano; i++) {
                if (strcmp(agenda[i]->email, criterio) == 0) {
                    printf("\nContacto encontrado:\n");
                    printf("Nombre: %s\n", agenda[i]->nombre);
                    printf("Teléfono: %s\n", agenda[i]->telefono);
                    printf("Correo: %s\n", agenda[i]->email);
                    encontrado = 1;
                    break;
                }
            }
            break;

        default:
            printf("Opción no válida.\n");
            return;
    }

    if (!encontrado) {
        printf("El contacto no se encuentra en la agenda.\n");
    }
}

void mostrarContactos(Contacto **agenda, int tamano) {
    printf("\n=== Lista de contactos ===\n");
    for (int i = 0; i < tamano; i++) {
        printf("Contacto %d:\n", i + 1);
        printf("Nombre: %s\n", agenda[i]->nombre);
        printf("Teléfono: %s\n", agenda[i]->telefono);
        printf("Correo: %s\n", agenda[i]->email);
        printf("-----------------------------\n");
    }
}
