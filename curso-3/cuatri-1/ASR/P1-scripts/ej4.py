#!/usr/bin/env python3

import argparse

import random

import string
#opciones:

#-c num  --> leer num contraseñas y ver si son o no seguras

#-g num --> generar num contraseñas aleatorias

#sin argumentos --> generar 1 contraseña aleatoria

#-c -f num (el orden de las opciones con guion no importa) --> leer num contraseñas de un fichero y ver si son o no seguras

#-g -f num (el orden de las opciones con guion no importa) --> generar num contraseñas aleatorias y escribirlas en un fichero


def main():

    print("Este es el programa para generar y chequear contraseñas")

    parser = argparse.ArgumentParser()

    # Grupo mutuamente exclusivo para -g y -c

    group = parser.add_mutually_exclusive_group()
    group.add_argument('-g', type=int)
    group.add_argument('-c', type=int)

    # Opción opcional para el fichero
    parser.add_argument('-f', type=str)

    args = parser.parse_args()

    if args.c:

        if args.f:
            print(f"Se leerán las {args.c} contraseñas del fichero")
            with open(args.f, "r") as archivo, open("contrasenas_revisadas.txt", "w") as salida:

                #lee todas las líneas de un archivo de texto y devuelve una lista donde cada elemento 
                # de la lista es una línea del archivo

                lineas = archivo.readlines()

                #de todas formas, existe una alternativa para hacerlo como en el ej3, recorriendo el archvio
                #y creanduo una variable contador q rompa el bucle cuando sea mayor a args.c
                #mas documentación de este ej en el docs

                if args.c <= len(lineas):
                    for i in range(args.c):
                        linea_limpia = lineas[i].strip()
                        es_segura = comprobarContrasena(linea_limpia)
                        if es_segura:
                            print(f"{linea_limpia} SI", file=salida)
                        else:
                            print(f"{linea_limpia} NO", file=salida)

                else:
                    print("No fue posible analizar el fichero pq contiene menos líneas de contraseñas de las que se pide verificar")
                    return 0


        else:
            print(f"A continuación, introduzca las {args.c} contraseñas a comprobar")
            for i in range(args.c):
                contrasena = input(f"Contraseña {i + 1}: ").strip()
                es_segura = comprobarContrasena(contrasena)
    
                if es_segura:
                    print(f"Contraseña {i+1} ({contrasena}): -> SI.")
                else:
                    print(f"Contraseña {i+1} ({contrasena}): -> NO.")
               

    elif args.g:

        if args.f:
            print(f"Se escribirán {args.g} contraseñas aleatorias en el fichero")
            with open(args.f, "w") as archivo:
                    for i in range(args.g):
                        contrasena = generarContrasenaAleatoria()
                        archivo.write(f"{contrasena}\n")

        else:
            print(f"A continuación, se generarán las {args.g} contraseñas aleatorias")
            for i in range(args.g):
                contrasena = generarContrasenaAleatoria()
                print(f"{contrasena}")
    else:
        print("Debido a los argumentos recibidos, se generará una única contraseña aleatoria")
        contrasena = generarContrasenaAleatoria()
        print(f"{contrasena}")




def generarContrasenaAleatoria(): #q devuelva la cadena de la contrasena
    longitud = random.randint(8, 12)

    letras = string.ascii_letters

    digitos = string.digits 

    simbolos = string.punctuation.replace('"', '').replace("'", '')

    alfabeto_valido =  digitos + simbolos + letras


    while True:
        candidata = "".join(random.choices(alfabeto_valido, k=longitud))

        if comprobarContrasena(candidata):
            return candidata

def comprobarContrasena(password): #q devuelva booleano

    simbolos = string.punctuation.replace('"', '').replace("'", '')


    if len(password) < 8:
        return 0

    tieneMayus = 0
    tieneSimbolo = 0
    tieneMinus = 0 
    tieneNum = 0
    numLetras = 0

    for i in password:
        if i.isupper():
            tieneMayus = 1

        if i.islower():
            tieneMinus = 1

        if i.isdigit():
            tieneNum = 1

        if i in simbolos:
            tieneSimbolo = 1

        if i.isalpha():
            numLetras += 1

    if tieneMayus == 1 and tieneSimbolo == 1 and tieneMinus == 1 and tieneNum == 1 and numLetras >= 4 and max_dos_letras(password) == 1: 
        return True
    else:
        return False

def max_dos_letras(cadena):
    contador = {}

    for caracter in cadena:
        if caracter.isalpha():
            contador[caracter] = contador.get(caracter, 0) + 1

            if contador[caracter] > 2:
                return 0

    return 1

if __name__ == "__main__":
    main()