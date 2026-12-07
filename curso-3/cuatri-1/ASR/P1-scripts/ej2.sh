#!/bin/bash


#Pasos clave para resolver el problema:
#
# Guardar las pelis malas en un array asociativo
#
# Formatear disco1 y disco2 verificando previamente q el campo "Título" de esa linea no estén en el array "malas"
# 
# Una vez tenemos un txt con ambos, ordenamos por título
#


#FNR y NR nos permiten distinguir el contador de lineas global frente el de un único archivo, lo q nos permite distinguir cuando estamos y dejamos de estar
#en malas.txts

awk '
    FNR == NR {
        malas[toupper($1)]
        next
    }

    FNR == 1 { disco++ }   # se incrementa cada vez que empieza un fichero nuevo (disco1, luego disco2)

    {

        if (!(toupper($5) in malas))
            if(disco==1)
                print toupper($5), toupper($3), "DISCO1"
            else
                print toupper($5), toupper($3), "DISCO2"
    }
' malas.txt disco1.txt disco2.txt > Sin_ordenar.txt

sort Sin_ordenar.txt | uniq > resultado.txt

#si el contador local de lineas es 1, significa q estamos en otro fichero y por ende, q hemos cambiado de fichero
#por eso el FNR==1{disco++}