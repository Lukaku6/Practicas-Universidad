#!/usr/bin/env python3

import grp
from html import parser
import pwd

import sys

import subprocess

from passlib.hash import md5_crypt

import argparse

import random

import string

DEPARTAMENTOS = ["gerencia", "administracion", "programacion", "sistemas",
                 "comercial", "rrhh", "contabilidad"]

def main():
    print("Este es el programa para crear usuarios")

    parser = argparse.ArgumentParser()

    #obligatorios:
    parser.add_argument('-u',required=True, type=str)
    parser.add_argument('-d', required=True, type=str)



    #opcional mutuamente exclusivo q, de no recibirse ninguno, asumimos empleado por defecto
    group = parser.add_mutually_exclusive_group()
    group.add_argument('-j',action="store_true" )
    group.add_argument('-e',action="store_true")

    #opcional
    parser.add_argument('-p', type=str)


    #creamos la variable args(q se comporta como clase) para almacenar los argumentos recibidos
    args = parser.parse_args()

    es_jefe = args.j
    es_empleado = args.e

    if not es_jefe and not es_empleado:
        es_empleado = True


    if usuario_existe(args.u):
        print(f"Error: el usuario {args.u} ya existe")
        sys.exit(1)

    if args.d not in DEPARTAMENTOS or grupo_existe(args.d) == False:
        print(f"Error: el grupo {args.d} no existe")
        sys.exit(1)


#si los argumentos recibidos son correctos: (hay usuario, directorio y sabemos el rol jefe/empleado), ejecutamos

    #el rol esta garantizado, por eso ponemos or. Si no ponemos nada, es empleado, si ponemos algo, es el unico q tiene true (el otro no llega a llevar a cabo la action store_true)
    # y si ponemos los dos la ejecucion termina antes de llegar aquí

    if args.u and args.d and (es_jefe or es_empleado):
        nombre_usuario = args.u
        directorio = args.d

        GECOS = f"{args.u},{args.d}"


        if args.p:
            contrasena = args.p
        else:
            print("Se generará una contraseña aleatoria para el usuario")
            contrasena = generarContrasenaAleatoria()

            #printeo la contraseña por si acaso por si la necesito dps
            print(f"La contraseña generada es: {contrasena}")

        contrasena_hash = md5_crypt.hash(contrasena)

#en el sh habiamos creado DEPARTAMENTOS y ROLES. Pues el rol q le asignamos al usuario es, interpretado en el SO como un grupo secundario
#A partir de el, podemos acceder a los permisos del grupo principal y los del secundario

#importante q las cadenas se llamen exactamente igual q los grupos q creamos en el sh, pq si no, el comando useradd no va a funcionar

        rol = "jefes" if es_jefe else "empleados"

        carpeta = f"/home/{args.d}/{args.u}"

        #lista en la q cada elemento q equivalga a los campos del comando useradd q queremos ejecutar --> lo hacemos asi pq sino los $ del hash
        # de la contraseña se interpretan como variables de bash 

        # -m da la orden de crear el directorio, -d indica la ruta del directorio con el nombre ya incluido,--c para indicar el GECOS,
        # -s indica el shell, -g indica el grupo principal (en este caso, el departamento)
        # -G indica el grupo secundario (en este caso el rol), -p indica la contraseña y finalmente el nombre de usuario


        crear_usuario = ["useradd", "-m", "-d", carpeta, "-c", GECOS, "-s", "/bin/bash", "-g", args.d, "-G", rol, "-p", contrasena_hash, args.u]

        try:
            subprocess.run(crear_usuario, check=True)
            print(f"Usuario {args.u} creado correctamente en el directorio {carpeta} con el rol de {rol}.")
        except subprocess.CalledProcessError as e:
            print(f"Error al crear el usuario: {e}")
            sys.exit(1)


    #ahora establecemos la caducidad de la contraseña y la notificación de la misma:

        cambio_contrasena = f"chage -M 30 -W 10 {args.u}"

        try:
            subprocess.run(cambio_contrasena, shell=True, check=True)
            print(f"Se ha establecido la caducidad de la contraseña y la notificación para el usuario {args.u}.")
        except subprocess.CalledProcessError as e:
            print(f"Error al establecer la caducidad de la contraseña: {e}")
            sys.exit(1)


        #comenzamos con la creacion de enlaces simbólicos

        creacion_enlace_work = f"ln -s /home/{args.d}/work /home/{args.d}/{args.u}/work"
        creacion_enlace_comun = f"ln -s /home/comun /home/{args.d}/{args.u}/comun"

        try:
            subprocess.run(creacion_enlace_work, shell=True, check=True)
            subprocess.run(creacion_enlace_comun, shell=True, check=True)
            print(f"Se ha creado el enlace simbólico para el usuario {args.u}. Ahora puede acceder a work y a comun")
        except subprocess.CalledProcessError as e:
            print(f"Error al crear el enlace simbólico: {e}")
            sys.exit(1)

        if es_jefe:
            creacion_enlace_comun_jefes = f"ln -s /home/comun/comunJefes /home/{args.d}/{args.u}/comunJefes"
            try:
                subprocess.run(creacion_enlace_comun_jefes, shell=True, check=True)
                print(f"Se ha creado el enlace simbólico para el usuario {args.u}. Ahora, por ser jefe, puede acceder a comunJefes")
            except subprocess.CalledProcessError as e:
                print(f"Error al crear el enlace simbólico: {e}")
                sys.exit(1)

        
        print(f"Usuario creado correctamente y enlaces simbólicos establecidos. Nombre de usuario: {args.u} Contraseña: {contrasena}")


    else:
        print("Error: Debe proporcionar un nombre de usuario y un directorio. A mayores, no puedes utilizar -j y -e a la vez.")
        return 0







def usuario_existe(nombre):
    try:
        pwd.getpwnam(nombre)
        return True
    except KeyError:
        return False

def grupo_existe(nombre):
    try:
        grp.getgrnam(nombre)
        return True
    except KeyError:
        return False


def generarContrasenaAleatoria(): #q devuelva la cadena de la contrasena
    longitud = random.randint(8, 12)

    letras = string.ascii_letters

    digitos = string.digits

    simbolos = string.punctuation.replace('"', '').replace("'", '').replace("$", '')

    alfabeto_valido =  digitos + simbolos + letras


    while True:
        candidata = "".join(random.choices(alfabeto_valido, k=longitud))

        if comprobarContrasena(candidata):
            return candidata

def comprobarContrasena(password): #q devuelva booleano

    simbolos = string.punctuation.replace('"', '').replace("'", '').replace("$", '')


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