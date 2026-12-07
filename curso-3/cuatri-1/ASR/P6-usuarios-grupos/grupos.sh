#!/bin/bash

DEPARTAMENTOS="gerencia administracion programacion sistemas comercial rrhh contabilidad"

ROLES="jefes empleados"

for i in $DEPARTAMENTOS; do
    groupadd $i
done

for i in $ROLES; do
    groupadd $i
done

for i in $DEPARTAMENTOS; do 
    mkdir -p -m 750 /home/$i/  #para q un usuario del departamento no pueda modificar las entradas de ese departamento pero si leerlas
    chown root:$i /home/$i
    mkdir -p -m 770 /home/$i/work
    chown root:$i /home/$i/work
done

#un permiso 740, por ejemplo, permitiria hacer ls sobre el contenido de la carpeta pero no entrar en ella con cd.

#777 otorga permisos totales de lectura (r), escritura (w) y ejecución/acceso (x) a todos los usuarios del sistema (propietario, grupo y otros).
#Esto permite que cualquier usuario de cualquier departamento pueda entrar y crear ficheros

#el 1 como sticky bit evitar que un usuario borre o renombre archivos que no le pertenecen. Aunque la carpeta sea totalmente pública,
#solo el propietario de un fichero  (o root) podrá eliminarlo

mkdir -p -m 1777 /home/comun 


#lo mismo q antes pero limitamos q los randoms puedan acceder, es decir, limitamos el acceso a los q tienen el grupo jefes

mkdir -p -m 1770 /home/comun/comunJefes
chown root:jefes /home/comun/comunJefes