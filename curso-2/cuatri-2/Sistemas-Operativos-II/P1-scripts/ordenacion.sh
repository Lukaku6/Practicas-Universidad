#!/bin/bash

# los inodos es un struct de datos de Linux que almacenan metadatos sobre un archivo o directorio, menos su nombre y su contenido

# ./ordenacion.sh -a ./    para ejecutar




# hacemos la comprobación de que se pasan dos parámetros
if [ $# -ne 2 ]; then
    echo "ERROR: número de argumentos inválidos"
    echo "Uso: $0 <opcion> <directorio>"
    exit 1
fi

opcion="$1"
directorio="$2"

# comprobamos que el segundo parámetro es un directorio
if [ ! -d "$directorio" ]; then 
    echo "ERROR: '$directorio' no es un directorio" 
    exit 1 
fi

# hacemos una función para contar y ordenar por números de caracteres (-a)
ordenar_numCaracteres() {
    temporal=$(mktemp) # mktemp es un comando que crea un archivo/directorio temporal

    for f in "$directorio"/*; do    #hacemos "$directorio"/* porque  especificamos que vamos a recorrer todos los archivos del directorio. La /* es el comodin que indica TODOS LOS ARCHIVOS del directorio
        nombre=$(basename "$f") # basename es un comando que devuelve el nombre del archivo sin la ruta
        num_caracteres=$(echo -n "$nombre" | wc -c) # wc -c cuenta el número de caracteres, y con -n evitamos que cuente el salto de línea
        echo "$num_caracteres $nombre" >> "$temporal" # imprimimos el número de caracteres y el nombre del archivo en el archivo temporal
    done

    # ahora ordenamos con sort -n, que ordena por el número de caracteres
    # con cut eliminamos el número de caracteres, y dejamos solo el nombre del archivo, -d indica el delimitador, y -f2- indica que queremos imprimir desde el segundo campo hasta el final
    sort -n "$temporal" | cut -d" " -f2- 
    rm "$temporal"

#el cut, al no estar redirigido a un archivo, imprime el resultado por pantalla

}

# es una función auxiliar para la función de ordenar un nombre alfabéticamente al revés
invertir() {
    palabra="$*" # es la palabra que vamos a invertir
    invertida=""
    longitud=${#palabra} #esto es para obtener la longitud de la palabra, para luego recorrerla desde el último carácter hasta el primero
    
    for (( i=longitud-1; i>=0; i-- )); do # recorremos la palabra desde el último carácter hasta el primero
        invertida="$invertida${palabra:$i:1}" 
        # ${palabra:$i:1} es una forma de extraer un carácter específico de la palabra, en este caso, el carácter en la posición $i
    done

    echo "$invertida"
}

# hacemos una función para ordenar alfabéticamente un nombre al revés (-b)
ordenar_alfabetico_invertido() {
    temporal=$(mktemp)

    for f in "$directorio"/*; do # recorremos cada archivo del directorio
        nombre=$(basename "$f") # obtenemos el nombre del archivo 
        alreves=$(invertir "$nombre") # llamamos a la función invertir para obtener el nombre al revés
        echo "$alreves|$nombre" >> "$temporal" # esto es porque si habia archivos con espacio se imprimia mal, entonces con | separamos el nombre 
        #al revés del nombre original
    done

    sort "$temporal" | cut -d"|" -f2- # ordenamos alfabéticamente el nombre al revés, y luego imprimimos el nombre original. Recordemos que el segundo campo es el nombre original
    rm "$temporal"
}

# hacemos una funciṕn que según los ultimos 4 digitos del inode ordena de mayor a menor (-c)
ordenar_inode_digitos()  {
    temporal=$(mktemp)

    while read inode nombre; do # leemos el número de inodo y el nombre del archivo, separados por un espacio, y los guardamos en las variables inode y nombre respectivamente
        # con ${variable: -n} se obtiene los últimos n caracteres de la variable
        dig4ult=${inode: -4} # extraemos los últimos 4 dígitos del inode, 
        echo "$dig4ult $nombre" >> "$temporal"
    done < <(ls -i "$directorio") 
    # ls -i muestra el número de inodo junto con el nombre del archivo, y con < <() redirigimos la salida del comando a la entrada del while

    sort -nr "$temporal" | cut -d" " -f2- # ordenamos numéricamente de mayor a menor con -nr, y luego imprimimos el nombre del archivo
    rm "$temporal"
}

# hacemos una función que ordena según el tamaño, y los organiza en 8 grupos asociados a los valores rwx (-d)
ordenar_tamano_permiso() {
    temporal=$(mktemp)

    # con ls -l obtenemos los permisos, el tamaño y el nombre del archivo, y con tail -n +2 eliminamos la  primera linea que es el total
    # es asi pq tail -n +2 (con el más): Empieza a mostrar desde la línea número 2 hasta el final. Tail de normal, sin la opcion + funciona distinto

    ls -l "$directorio" | tail -n +2 | while read -r permisos links propietario grupo size mes dia hora resto; do 
        nombre=$(echo "$resto" | cut -d" " -f1-) # Cogemos el resto, donde esta el nombre del archivo, y guardamos unicamente el nombre del archivo eliminando espacios
        permisos=${permisos:1:3} # cogemos los permisos del propietario, que son los caracteres 1 a 3
        echo "$permisos $size $nombre" >> "$temporal" # imprimimos los permisos, el tamaño y el nombre del archivo en el archivo temporal
    done

    sort -k1,1 -k2,2n "$temporal" | cut -d" " -f3- 
    # ordenamos primero por el primer campo (permisos) con -k1,1, y luego por el segundo campo (tamaño) numéricamente con -k2,2n, 
    #es decir, desde el campo 1 al 1 ordena, y desde el campo 2 al 2 ordena numéricamente, en ese orden

    # imprimimos el nombre del archivo eliminando los permisos y el tamaño (-f3-)
    rm "$temporal"
}

# hacemos una función que ordena según su inode y los organiza en grupos según el mes de último acceso  (-e)
ordenar_inode_mes() {
    temporal=$(mktemp)
    inodos=$(mktemp) 
    meses=$(mktemp)

    # guardamos los inodos y los nombres de los archivos en un archivo temporal, eliminando la primera línea que es total
    # mandamos el while a leer ls -li

    #ls -li muestra el siguiente formato: INODO, permisos links propietario grupo size mes dia hora resto
    ls -li "$directorio" | tail -n +2 | while read -r inode p1 p2 p3 p4 p5 p6 p7 p8 resto; do
        nombre=$(echo "$resto" ) 
        echo "$nombre|$inode" >> "$inodos" #redirigimos la informacion de nombre (dentro de resto) y de inode al archivo de inodos (temporal)
    done

    # aquí hacemos lo mismo pero con ls -lu pq esta opcion devuelve en los campos de fecha los de ultimo acceso en lugar de los de ultima modificacion.
    ls -lu "$directorio" | tail -n +2 | while read -r p1 p2 p3 p4 p5 mes dia hora resto; do
        nombre=$(echo "$resto")
        
        # hacemos este case porque, al ordenarlos por fecha, si usabamos date daba error porque date usa los nombres en inglés
        # entonces al detecetarlos en español (abr en vez de apr) daba error


        case "$mes" in  #variable obtenida de ls -lu
            "ene") mesnum=01 ;;
            "feb") mesnum=02 ;;
            "mar") mesnum=03 ;; 
            "abr") mesnum=04 ;; 
            "may") mesnum=05 ;; 
            "jun") mesnum=06 ;; 
            "jul") mesnum=07 ;; 
            "ago") mesnum=08 ;; 
            "sep") mesnum=09 ;; 
            "oct") mesnum=10 ;; 
            "nov") mesnum=11 ;; 
            "dic") mesnum=12 ;;
        esac

        echo "$nombre|$mesnum" >> "$meses"
    done

    # IFS es una variable que define el delimitador, en este caso, el |, para que el read sepa cómo separar los campos
    while IFS="|" read -r nombre inode; do
        mesnum=$(grep "^$nombre|" "$meses" | cut -d"|" -f2-) # buscamos el nombre del archivo en el archivo de meses, y obtenemos el número del mes
        echo "$mesnum|$inode|$nombre" >> "$temporal"
    done < "$inodos"   #usamos un solo < en lugar de < <() porque ya hemos guardado la información de los inodos en el archivo temporal de inodos, entonces ahora leemos ese archivo

#le mando el directorio inodos que tiene nombre e inode y con el while leemos sobre el archivo inode, y creamos las variables nombre inode en el primer argumento.

#el grep busca en el archivo meses el nombre que obtuvo en la linea del archivo de inodos



    sort -t"|" -k1,1 -k2,2n "$temporal" | cut -d"|" -f3-  #sort -t"|" indica que el delimitador es |, -k1,1 ordena por el primer campo (mes), y -k2,2n ordena por el segundo campo (inode) numéricamente, en ese orden.
    
    # Luego con cut imprimimos el nombre del archivo eliminando el mes y el inode

    rm "$temporal" "$meses" "$inodos"
}


# hacemos un case para ejecutar la opcion elegida por el usuario
case "$opcion" in
    "-a") ordenar_numCaracteres ;;
    "-b") ordenar_alfabetico_invertido ;;
    "-c") ordenar_inode_digitos ;;
    "-d") ordenar_tamano_permiso ;;
    "-e") ordenar_inode_mes ;;
    *) echo "Opción incorrecta. Opciones: '-a', '-b', '-c', '-d', '-e'"
        exit 1 ;;
esac
        