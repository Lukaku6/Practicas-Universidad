#!/bin/bash

if [ $# -ne 2 ]
 then
    echo "Error: número incorrecto de parámetros."
    echo "Uso: $0 [-c | GET | POST | -s | -t | -o | IP] ruta/al/access.log"
    exit 1
fi

if [ ! -f "$2" ] || [ ! -r "$2" ]
 then 
    echo "Uso: $0 [-c | GET | POST | -s | -t | -o | IP] ruta/al/access.log"
    exit 1
fi

accion=$1
log=$2   

case "$accion" in
    "-c")
        echo "Códigos de respuesta encontrados:"
        cut -d' ' -f9 "$log" | sort | uniq -c  #divido cada linea mediante espaciones en campos, y me quedo con el noveno campo, que es el codigo de respuesta. 
        #Luego ordeno y cuento las ocurrencias de cada codigo
        ;;

    "GET" | "POST")
        total=$(grep "\"$accion " "$log" | cut -d' ' -f9 | grep -c "^200$")
        echo "$(date '+%b %d %H:%M:%S'). Registrados $total accesos tipo $accion con respuesta 200."


        #grep busca sobre todo el archivo, por eso no hace falta iterar.

        # en "\"$accion " el espacio es importante porque si no, por ejemplo, para GET, también contaría GETTING o GETS. A mayores le quitamos la comilla, pq en el archivolog

        #aparece "GET

        
        # El grep -c cuenta el numero de lineas que cumplen la condicion, que en este caso es que el codigo de respuesta sea exactamente 200. 
        
        #Para eso usamos ^200$ para indicar que tiene que ser exactamente 200, sin nada antes ni despues.
    ;;

    "-t")
        # Extraer fechas: campo 4 tiene formato [31/Jan/2024:10:15:32
        # Separamos por [ y : -> quedamos con la parte 31/Jan/2024
        dias_con_acceso=$(cut -d'[' -f2 "$log" | cut -d':' -f1 | sort -u | wc -l) #-f2 es para borrar lo de antes, y -f1 es para borrar lo de despues.

        fecha_inicio=$(cut -d'[' -f2 "$log" | cut -d':' -f1 | head -n 1)
        fecha_final=$(cut -d'[' -f2  "$log" | cut -d':' -f1 | tail -n 1)

        inicio_seg=$(date -d "${fecha_inicio//\// }" +%s)
        final_seg=$(date -d "${fecha_final//\// }" +%s)

        total_dias_rango=$(( (final_seg - inicio_seg) / 86400 + 1 ))
        dias_sin_acceso=$(( total_dias_rango - dias_con_acceso ))

        echo "Días sin accesos: $dias_sin_acceso"


        #el cut -d lo que hace es dividir cada linea del log en campos usando el delimitador que le indiquemos, en este caso el [ Luego con -f le decimos que nos quedemos con el campo que deseamos.   

        #lo que hacemos con | es encadenar para que corte de nuevo, esta vez por los :, obteniendo la parte de la fecha que nos interesa, sin la hora    
        
        #head y tail se usan para obtener la primera y la ultima fecha del archivo log (sin evitar duplicados esta vez). Esto sirve para marcar los limites de las fechas a comparar

        #date -d convierte un texto a fecha, y con +%s lo que hace es convertir esa fecha a segundos desde el 1 de enero de 1970. Esto es necesario para poder hacer operaciones aritmeticas con las fechas

        #el //\// es para reemplazar las barras por espacios, ya que el formato de fecha del log es dia/mes/año y date -d no lo reconoce, pero si lo convertimos a dia mes año con espacios, entonces date -d si lo reconoce
        #por eso el espacio dps de la barra es fundamental

        #hacemos 86400 para convertir los segundos a dias. Sumamos uno porque si el rango es de 1 de enero a 3 de enero, eso son 3 dias, no 2, aunque la diferencia en segundos sea de 2 dias. Es decir, el rango es inclusivo

        ;;

    "-s")
        #Para sacar los meses
        for month in Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec; do
            numEntradas="$(awk "/\/$month\//" $2 | wc -l)" #Contar el número de líneas que tiene el archivo con cada mes
            resultadoMes="$(awk "/\/$month\// {s+=\$10} END {print int(s/1024)}" $2)" 
            #Sumar cada cada columna de datos de cada fila de cada mes
            echo "$resultadoMes KiB sent in $month by $numEntradas accesses"
         done

        #usamos awk en lugar de 
        #while IFS= read -r linea; do
        #campo10=$(echo "$linea" | cut -d' ' -f10)
        #pq va mas rapido y tardaba demasiado la ejecucion, pero el codigo alternativo lo dejo comentado abajo:

         #


         #


    ;;

    "-o")
        sort -k1,1 -k10,10nr "$log" > access_ord.log
        echo "Archivo access_ord.log generado."

#ordeno el texto usando la clave (key, por eso la k), desde el campo uno al campo 1, y luego por el campo 10 de forma numérica (por eso la n)y en orden inverso (por eso la r).
# El resultado se redirige a un archivo llamado access_ord.log 

        ;;

*)
    declare -A accesos_ip 
    declare -A bytes_ip

    # Primero filtramos solo las líneas de esa IP con grep
    while IFS=' ' read -r campo1 campo2 campo3 campo4 campo5 campo6 campo7 campo8 campo9 campo10 resto; do
        # Extraemos fecha directamente con bash, sin subprocesos
        # campo4 tiene formato [dd/Mon/yyyy:hh:mm:ss
        fecha="${campo4#[}"        # quitamos el [ del principio con la almohadilla, indicando el [ como delimitador
        fecha="${fecha%%:*}"       # quitamos todo desde el primer : por eso hace falta el &%% doble. indicamos el * pq antes solo queriamos borrar un corchete, pero ahora queremos borrar los : y todo lo que venga

        if [[ "$campo10" =~ ^[0-9]+$ ]]; then
            accesos_ip[$fecha]=$(( ${accesos_ip[$fecha]:-0} + 1 )) #si no hay nada, asume que es un cero, por eso esta el :-0
            bytes_ip[$fecha]=$(( ${bytes_ip[$fecha]:-0} + campo10 ))
        fi

    done < <(grep "^$accion " "$log")  # done acaba el bucle while, y el < <(grep ...) es para redirigir la salida del grep como entrada al while. El grep busca solo las lineas que empiezan con la IP dada por el usuario

    for d in "${!accesos_ip[*]}"; do #para que me de tanto claves como valores del array, uso !, y el * es para que me de todas las claves del array
        printf "%s: %d accesos, %d bytes\n" "$d" "${accesos_ip[$d]}" "${bytes_ip[$d]}"
    done
    ;;

#con declare hacemos arrays asociativos para almacenar los accesos y bytes por fecha. La clave del array es la fecha, y el valor es el numero de accesos o bytes.

#el while se ejecuta para cada linea, dividida en campos por espacios directamente


#si el campo 10 es un numero, entonces sumamos 1 al contador de accesos para esa fecha, y sumamos el valor del campo 10 a los bytes para esa fecha. El ${accesos_ip[$fecha]:-0} es para manejar el caso en el que la clave no exista aun, devolviendo 0 en ese caso.



esac

exit 0


#for month in Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec; do
        # Filtramos las líneas del mes con grep
        #lineas_mes=$(grep "/$month/" "$log")

        # Contamos entradas
        #numEntradas=$(echo "$lineas_mes" | grep -c "/$month/")

        # Sumamos bytes (campo 10) con un while read
        #totalBytes=0
        #while IFS= read -r linea; do
         #   campo10=$(echo "$linea" | cut -d' ' -f10)   #aqui el -f10 indica que queremos el campo 10 y la -d indica que el delimitador es el espacio
          #  if [[ "$campo10" =~ ^[0-9]+$ ]]; then   #si el campo 10 es un numero, entonces lo sumamos a totalBytes. Esto es para evitar errores si el campo 10 no es un numero, por ejemplo si es un guion o algo asi.
           #     totalBytes=$((totalBytes + campo10))
            #fi
        #done <<< "$lineas_mes"

        #resultadoMes=$((totalBytes / 1024))

        # Solo mostramos meses que tengan entradas
        #if [ "$numEntradas" -gt 0 ]; then
         #   echo "$resultadoMes KiB sent in $month by $numEntradas accesses."
        #fi
    #done

    #el done <<< lo que hace es meter las lineas obtenidas en el grep de arriba como entrada al while read.