#!/bin/bash

#antes se hizo cat /etc/services > $HOME/services_copia y cat /etc/services >> $HOME/services_copia


#y se verificó que se duplicasen las lineas del fichero con wc -l /etc/services y wc -l $HOME/services_copia, que mostraban que el segundo tenia el doble del original.

# Ordenar y eliminar duplicadas de /etc/services
sort ~/services_copia | uniq > /tmp/services_original

# sort ordena las lineas de forma alfabetica y uniq elimina las lineas duplicadas consecutivas. Al usar ambos comandos juntos, 
# obtenemos un archivo sin duplicados y ordenado.
# el > es para redirigir la salida del comando a un nuevo archivo llamado /tmp/services_original.
# el | es para encadenar los comandos, de forma que la salida de sort se convierta en la entrada de uniq.

# Contar líneas antes y después
original=$(wc -l < ~/services_copia) # la sintaxis es asi porque wc -l devuelve el número de líneas seguido del nombre del 
# archivo, y al usar < redirigimos solo el número de líneas a la variable original. Eso pq es la entrada estandar de la funcion.
# Explicado mejor en el docs
filtrado=$(wc -l < /tmp/services_original)

eliminadas=$((original - filtrado))

echo "Líneas eliminadas: $eliminadas"

# Comprobar si /tmp/services_original coincide con /etc/services sin duplicados (por eso primero normalizamos el /etc/services)
sort /etc/services | uniq > /tmp/services_ordenado

echo "Comprobamos diferencias entre /tmp/services_original y /etc/services sin duplicados y ordenado"

if diff /tmp/services_original /tmp/services_ordenado >/dev/null ; then #el dev null significa que no se muestra la salida del comando diff, que normalmente mostraría las diferencias entre los archivos. En este caso, solo nos interesa el código de salida para saber si son iguales o no.
    echo "Ambos ficheros coinciden."
else
    echo "Los ficheros NO coinciden."
fi