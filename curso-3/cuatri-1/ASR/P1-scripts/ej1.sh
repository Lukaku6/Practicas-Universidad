#!/bin/bash

# 
# PIPELINE DE EJECUCIÓN:
#  ls *.epub | ./ej1.sh | bash
#
# 1. ls *.epub genera la lista de archivos (un archivo por línea al usar pipe).
# 2. sed, lo q le entra por stdin, lo procesa línea a línea y da como salida texto plano transformado
# 3. | bash ejecuta esas cadenas de texto plano como comandos
# 

sed -E 's/([a-zA-Z_]+)([0-9]+)([a-zA-Z_]+)\.epub/mv \1\2\3.epub \3-\1-\2.epub/'

# Flag -E: Activa: permite unicamente en los siguientes simbolos solucionar la molestia 
# de tener que escribir barras invertidas): (), {}, + y ? . Por eso para el punto tenemos q seguir haciendo \.
#
# Paréntesis: Asociación directa 1:1 con las referencias numéricas:(los guiones aparecen de escribirlos yo manualmente)
#     \1 -> Título ([a-zA-Z]+ : una o más letras)
#     \2 -> Número ([0-9]+   : uno o más dígitos)
#     \3 -> Autor  ([a-zA-Z]+ : una o más letras)
#
# El simbolo 
#más es precisamente para especificar q pueden ser uno o mas de los caracteres q está entre corchetes
# Cada grupo creado con paréntesis puede llevar en su interior varios corchetes (ver ejemplo docs)

# 's/PATRÓN/REEMPLAZO/': La 's' indica sustitución. La barra '/' central
#   separa la zona de búsqueda de la zona de escritura (texto plano).
#   Por eso en la segunda parte '.epub' se escribe sin barra invertida, pq solo es texto plano
# &: copia el patrón como texto en la parte de texto plano