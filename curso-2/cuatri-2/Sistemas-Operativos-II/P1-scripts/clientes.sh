#!/bin/bash

# Comprobar que se pasa al menos el archivo y la acción

if [ $# -lt 2 ]; then
    echo "Uso: $0 archivo_agenda accion [parametros]" 
    exit 1
fi

AGENDA="$1"
ACCION="$2"

# Función: crear nueva agenda (vacía)

crear_agenda() {
    if [ -f "$AGENDA" ]; then #verifica la existencia del archivo la opcion -f
        echo "ERROR: La agenda $AGENDA ya existe."
        return 1
    fi
    
    > "$AGENDA" # Crear un archivo vacío (sobrescribe si ya existe pero en este caso esa opcion ya la hemos capado)
    echo "Agenda creada exitosamente: $AGENDA"
}

# Función: registrar nueva entrada

registrar() {
    # Comprobar que el archivo existe
    if [ ! -f "$AGENDA" ]; then
        echo "ERROR: La agenda no existe. Crea una primero con: $0 $AGENDA crear"
        return 1
    fi
    
    read -p "Nombre: " nombre #lee el nombre y lo almacena en la variable nombre
    read -p "Email: " email
    
    # Validar que no estén vacíos
    if [ -z "$nombre" ] || [ -z "$email" ]; then  #la opcion -z verifica si la variable esta vacia. Con que una lo este, ya salta el error
        echo "ERROR: El nombre y email no pueden estar vacíos."
        return 1
    fi
    
    # Comprobar que el nombre no existe ya
    if grep -iq "^$nombre#" "$AGENDA"; then  #la opcion -i hace q no diferencie entre mayusculas y minusculas, y la opcion -q hace que grep no muestre nada por pantalla, sino que solo devuelva un codigo de salida para indicar si se encontró o no el patrón. 
    #El patrón que buscamos es el nombre seguido de un #. El ^ es para que se busque al inicio de la linea.
        echo "ERROR: El nombre '$nombre' ya existe en la agenda."
        return 1
    fi
    
    # Comprobar que el email no existe ya
    if grep -iq "#$email$" "$AGENDA"; then
        echo "ERROR: El email $email ya existe en la agenda."
        return 1
    fi
    
    echo "$nombre#$email" >> "$AGENDA" #el >> es para añadir al final del archivo, en lugar de sobrescribirlo.
    echo "Entrada añadida correctamente: $nombre - $email"
}

# Función: buscar por nombre

buscar_nombre() {
    if [ ! -f "$AGENDA" ]; then 
        echo "ERROR: La agenda no existe."
        return 1
    fi
    
    read -p "Nombre a buscar: " nombre
    
    if [ -z "$nombre" ]; then
        echo "ERROR: Debes introducir un nombre para buscar."
        return 1
    fi
    
    resultado=$(grep -i "^$nombre#" "$AGENDA")
    
    if [ -z "$resultado" ]; then
        echo "No se encontró ninguna entrada con el nombre: $nombre"
        return 1
    else
        echo "Entrada encontrada:"
        echo "  $resultado"
    fi
}

# Función: buscar por email

buscar_email() {
    if [ ! -f "$AGENDA" ]; then
        echo "ERROR: La agenda no existe."
        return 1
    fi
    
    read -p "Email a buscar: " email #el -p es para mostrar el mensaje y esperar a que el usuario introduzca un valor, que se guarda en la variable email
    
    if [ -z "$email" ]; then
        echo "ERROR: Debes introducir un email para buscar."
        return 1
    fi
    
    resultado=$(grep -i "#$email$" "$AGENDA")
    
    if [ -z "$resultado" ]; then
        echo "No se encontró ninguna entrada con el email: $email"
        return 1
    else
        echo "Entrada encontrada:"
        echo "  $resultado"
    fi
}

# Función: modificar entrada por nombre

modificar() {
    if [ ! -f "$AGENDA" ]; then
        echo "ERROR: La agenda no existe."
        return 1
    fi
    
    read -p "Nombre a modificar: " nombre
    
    if [ -z "$nombre" ]; then
        echo "ERROR: Debes introducir un nombre para modificar."
        return 1
    fi
    
    # Buscar línea existente
    linea=$(grep -i "^$nombre#" "$AGENDA") #grep recibe como argumentos el patron a buscar y el archivo en donde buscarlo, que arriba no lo aclaré

    if [ -z "$linea" ]; then
        echo "No se encontró ninguna entrada con el nombre: $nombre"
        return 1
    fi

    echo "Entrada actual: $linea"

    read -p "Nuevo nombre: " nuevo_nombre
    read -p "Nuevo email: " nuevo_email
    
    if [ -z "$nuevo_nombre" ] || [ -z "$nuevo_email" ]; then
        echo "ERROR: El nombre y email no pueden estar vacíos."
        return 1
    fi

    # Reemplazar línea (usar comillas para evitar problemas con caracteres especiales)
    sed -i "s/^$nombre#.*/$nuevo_nombre#$nuevo_email/i" "$AGENDA"


    #el -i es para que edite el archivo directamente.

    #el formato que recibe sed es a grandes rasgos: s/viejo/nuevo/ y finalmente el archivo. 

    #esto, aplicado a este caso, es, el nombre desde el principio de la linea seguido de cualquier cosa (.*) se reemplaza por el nuevo nombre y el nuevo email. 
    
    #La i al final es para que no diferencie entre mayusculas y minusculas.

    #sed lee todo el archivo, asi que en caso de varias coincidencias, las modifica todas.


    echo "Entrada modificada correctamente: $nuevo_nombre - $nuevo_email"
}

# Función: borrar entrada por nombre

borrar() {
    if [ ! -f "$AGENDA" ]; then
        echo "ERROR: La agenda no existe."
        return 1
    fi
    
    read -p "Nombre a borrar: " nombre
    
    if [ -z "$nombre" ]; then
        echo "ERROR: Debes introducir un nombre para borrar."
        return 1
    fi

    if grep -iq "^$nombre#" "$AGENDA"; then
        linea=$(grep -i "^$nombre#" "$AGENDA")  #guarda en linea la coincidencia unicamente como msj de confirmacion de eliminacion. el Sed es el que la elimina de verdad con la opcion d
        sed -i "/^$nombre#/d" "$AGENDA"
        echo "Entrada eliminada: $linea"
    else
        echo "No se encontró ninguna entrada con el nombre: $nombre"
        return 1
    fi
}

# Selector de acciones

case "$ACCION" in
    crear)
        crear_agenda
        ;;
    registrar)
        registrar
        ;;
    buscar_nombre)
        buscar_nombre
        ;;
    buscar_email)
        buscar_email
        ;;
    modificar)
        modificar
        ;;
    borrar)
        borrar
        ;;
      *)
        echo "Acción no válida."
        echo "Acciones disponibles:"
        echo "  crear"
        echo "  registrar"
        echo "  buscar_nombre"
        echo "  buscar_email"
        echo "  modificar"
        echo "  borrar"
        exit 1
        ;;
esac


#revisar pq encuentra el email mal escrito en cuanto a mayusculas y minusculas. Es decir, si hago Pepe#pepe y hacemos buscar_email con Pepe, funciona por alguna razon

#y con PEPE pasa lo mimso, lo que significa que no hay distincion de mayusculas y minusculas


#ademas, si dos tienen el mismo nombre, los dos son substituidos cuando modificamos entrada



#Acciones disponibles:
 # crear
  #registrar
  #buscar_nombre
  #buscar_email
  #modificar
  #borrar
