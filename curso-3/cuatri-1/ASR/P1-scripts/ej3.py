#!/usr/bin/env python3

import argparse

def main():
    print("Este es el programa para balancear paréntesis")

    parser = argparse.ArgumentParser()

    #le estoy indicando a argparse que el usuario debe escribir la ruta del archivo
    # como el primer dato justo después del nombre del script

    parser.add_argument("fichero", help="Fichero con paréntesis")


    args = parser.parse_args()


#args.fichero pq le llamamos asi cuando pusimos el add_argument
    ordenarParentesis(args.fichero)


def ordenarParentesis(txt):


    with open(txt, "r") as archivo, open("resultado_prueba.txt", "w") as salida:
        for i in archivo:
            linea_limpia = i.strip()
            
            # Si hay líneas en blanco en el fichero de entrada, las ignoramos para no generar saltos extras
            if not linea_limpia:
                continue
            contador = 0
            error = 0

            for j in linea_limpia:

                if j=="(":
                    contador+=1

                elif j==")" and contador == 0:
                    error = 1
                    break

                elif j==")":
                    contador-=1

            if contador == 0 and error==0:
                print(linea_limpia + " SI " , file=salida)
            else:
                print(linea_limpia + " NO " , file=salida)





if __name__ == "__main__":
    main()
