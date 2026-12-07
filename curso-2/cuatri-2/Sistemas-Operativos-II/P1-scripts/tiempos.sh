#!/bin/bash

# comprobamos que se pasa exactamente un parámetro
if [ $# -ne 1 ]; then
    echo "Uso: $0 dd/mm/yyyy   (día/mes/año)"
    exit 1
fi

# separamos día, mes y año usando / como delimitador
IFS=/ read d m y <<< "$1"  #IFS es una variable de entorno que define el delimitador de campos para la lectura

# comprobamos que la fecha existe convirtiéndola con date
# si la fecha no existe, date devuelve error
if ! date -d "$m/$d/$y" >/dev/null 2>&1; then # con >/dev/null 2>&1 redirigimos la salida estándar y la de error a /dev/null, para que no se muestre nada en la consola.
    echo "Fecha introducida inválida. Formato correcto: día/mes/año"  #de esta forma solo imprimimos el mensaje de error sin mostrar el error de date
    exit 1
fi

#en el bloque condicional, con el date ya hemos almacenado la fecha en las variables d, m y y

# guardamos la fecha actual y la fecha dada en formato estándar
fechaActual=$(date +%Y-%m-%d) # con +%Y-%m-%d obtenemos la fecha en formato año-mes-día, por lo que la podemos usar para comparaciones
fechaEscrita=$(date -d "$m/$d/$y" +%Y-%m-%d) #date -d  convierte la fecha que le pasamos a formato estándar, y con +%Y-%m-%d la formatea para que sea comparable con la fecha actual


#en la primera linea formateamos la fecha acual, en la segunda formateamos la fecha que le pasamos nosotros y que se almaceno en el bloque condiconal

# comprobamos que la fecha dada no es futura
if [ $(date -d "$fechaEscrita" +%s) -gt $(date -d "$fechaActual" +%s) ]; then # -gt significa "greater than", y con +%s obtenemos la fecha en segundos desde 1970
    echo "La fecha $d/$m/$y es futura respecto a hoy ($(date +%d/%m/%Y))"
    exit 1
fi

#la comprobacion lleva +%s para convertir una cadena de texto con formato de fecha a un número entero: los segundos

#el $() es para comparar la salida del comando en lugar del comando y las comillas son para que si falla el comando, al menos hacer gt respecto a algo

#las comillas de "$fechaEscrita" y "$fechaActual" son para que si alguna de las variables está vacía, no se produzca un error de sintaxis en el comando date

# calculamos la diferencia bruta de años. El +%Y nos da el año de la fecha
years=$(( $(date -d "$fechaActual" +%Y) - $(date -d "$fechaEscrita" +%Y) ))

# si no se llegó al dia/mes de la fechaActual, entonces no ha llegado al "cumpleaños" de este año, por lo que restamos 1 
if [ "$(date -d "$fechaActual" +%m%d)" -lt "$(date -d "$fechaEscrita" +%m%d)" ]; then
    years=$((years - 1)) #+%m nos da el mes y +%d nos da el día
fi

# calculamos la fecha del último "cumpleaños" que se ha celebrado, sumando los años a la fecha escrita
fechaCumple=$(date -d "$fechaEscrita +$years years" +%Y-%m-%d)
# ./tiempos.sh 29/02/2020  -> cuando se suman años que no son bisiestos, se ajusta automaticamente a 1 de marzo SOLO para hacer las sumas para que no de error 


# diferencia en días entre hoy y ese cumpleaños, dividiendo la diferencia en segundos entre 86400 (número de segundos en un día)
days=$(( ( $(date -d "$fechaActual" +%s) - $(date -d "$fechaCumple" +%s) ) / 86400 ))

# convertimos las horas y minutos DE HOY a minutos, multiplicando las horas por 60 y sumando los minutos
horas=$(date +%H)
minutos=$(date +%M)
minutes=$(( horas*60 + minutos ))

# imprimimos los resultados
echo "Años = $years"
echo "Días = $days"
echo "Minutos = $minutes"
