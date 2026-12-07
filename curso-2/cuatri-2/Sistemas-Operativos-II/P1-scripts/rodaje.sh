#!/bin/bash

#./rodaje.sh ./material_P1/rodaje/ ./material_P1   para ejecutar



# -- SIGNIFICADO SÍMBOLOS --
#  -> # quita el contenido hasta el primer símbolo marcado por la izquierda
#  -> ## quita el contenido hasta el último símbolo marcado por la izquierda
#  -> % quita el contenido hasta el primer símbolo marcado por la derecha
#  -> %% quita el contenido hasta el último símbolo marcado por la derecha
#  -> * se refiere a "todo"
# --------------------------

# hacemos la comprobación de que se pasan dos parámetros
if [ $# -ne 2 ]; then
    echo "ERROR: número de argumentos inválidos"
    echo "Uso: $0 <directorio_origen> <directorio_destino>"
    exit 1
fi

origen="$1" # asignamos que el primer directorio pasado se guarde en la variable origen
destino="$2" # asignamos que el segundo directorio se guarde en la variable destino


# hacemos la comprobación de que los directorios son válidos y tienen los permisos necesarios
if [ ! -d "$origen" ] || [ ! -r "$origen" ]; then  #las opciones -d y -r comprueban si el directorio existe y si tiene permisos de lectura respectivamente
    echo "ERROR: '$origen' no es un directorio válido o no tiene permisos de lectura"
    echo "Uso: $0 <directorio_origen> <directorio_destino>"
    exit 1
fi

if [ ! -d "$destino" ] || [ ! -w "$destino" ]; then
    echo "ERROR: '$destino' no es un directorio válido o no tiene permisos de escritura"
    echo "Uso: $0 <directorio_origen> <directorio_destino>" 
    exit 1
fi

# ahora comprobamos si el destino ya tiene algún subdirectorio con ese nombre
for i in $(seq 20 50); do 
    if [ -d "$destino/escena$i" ]; then #si ya existe, error
        echo "ERROR: el directorio '$destino' ya contiene subdirectorios escena$i"
        exit 1
    fi
done


# primero creamos las carpetas donde guardaremos los archivos de las escenas
for i in $(seq 20 50); do
    mkdir -p "$destino/escena$i"
done

# extraemos las fechas de los archivos del directorio origen, para luego crear los subdirectorios correspondientes a cada fecha
for f in "$origen"/*; do
    base="${f##*/}"
    sin_extension="${base%.*}"
    sin_escena="${sin_extension#*_}"
    sin_numero="${sin_escena#*_}"
    fecha="${sin_numero%@*}"
    fechas+=("$fecha")
done

# ordenamos con sort y eliminamos duplicados con -u | es necesario imprimir con printf porque si no, el sort no funciona 
fechas_unicas=($(printf "%s\n" "${fechas[@]}" | sort -u)) # " es lo mismo que *"
# -u = unique | coge los valores únicos

# creamos los subdirectorios de CAM A CAM B Heat Noct 
# el nombre de la carpeta tiene que coincidir exactamente con las extensiones de los archivos, si no dará error
for escenaAux in $(seq 20 50); do  
    for fecha in "${fechas_unicas[@]}"; do
        mkdir -p "$destino/escena$escenaAux/$fecha/CAM A"
        mkdir -p "$destino/escena$escenaAux/$fecha/CAM B"
        mkdir -p "$destino/escena$escenaAux/$fecha/Heat"
        mkdir -p "$destino/escena$escenaAux/$fecha/Noct"
    done
done


# ahora procesamos todos los archivos que están en el directorio origen
for f in "$origen"/*; do
    base="${f##*/}"
    extension="${base##*.}" #esto significa que si teniamos un archivo llamado "rodaje_20_2024-06-01@12-00-00_CAM A.mp4", extension sería "mp4"
    sin_extension="${base%.*}"  #esto significa que si teniamos un archivo llamado "rodaje_20_2024-06-01@12-00-00_CAM A.mp4", sin_extension sería "rodaje_20_2024-06-01@12-00-00_CAM A"


#el punto es el separador. SI hago ##* significa que me quedo con lo que hay a la derecha del último punto, es decir, la extensión. SI hago %.* significa que me quedo con lo que hay a la izquierda del primer punto, es decir, el nombre sin la extensión.

#Y SI HAGO %%* significa que me quedo con lo que hay a la izquierda del último punto, es decir, el nombre sin la extensión. En este caso, como solo hay un punto, %.* y %%* darían el mismo resultado.

    # cogemos la escena
    escena="${sin_extension#*_}"
    num_escena="${escena%%_*}"

    # cogemos la fecha y la hora
    resto="${sin_extension#*_${num_escena}_}"
    fecha="${resto%@*}"
    hora="${resto#*@}"

    # creamos el nuevo nombre
    new_nombre="escena_${hora}"

    # copiamos al directorio correspondiente
    destino_archivo="$destino/escena$num_escena/$fecha/$extension"

    cp "$f" "$destino_archivo/$new_nombre"  #El cp "$f" lo que hace es copiar lo que hay en la variable f, es decir, el archivo original, y lo copia a la ruta destino_archivo con el nuevo nombre new_nombre. Es importante usar comillas alrededor de las variables para manejar correctamente los espacios en los nombres de archivos o directorios.

    #recordemos q f es cada uno de los archivos por lo que iteramos en el for

done

echo "Organización hecha" 



