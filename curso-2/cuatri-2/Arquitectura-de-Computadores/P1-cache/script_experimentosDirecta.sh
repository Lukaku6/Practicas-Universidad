#!/bin/bash
# Solicitamos un nodo con 64 cores y 1 GB de memoria durante 2 horas
#SBATCH -n 1 -c 64 -t 00:10:00 --mem=1G
# Ponemos nombre a nuestro trabajo para poder identificarlo.
# ATENCIÓN - Debes sustituir el NN por el número de equipo.
#SBATCH --job-name p1acg99

# Sustituir los valores de Di y Li por los calculados para la realización de la práctica.

gcc mainDirecta.c -o mainDirecta -O0

for i in {1..10}
do
	for D in {1,8,64,128,256}
	do
		for L in {384,1152,10240,15360,40960,81920,163840}
		do
			./mainDirecta $D $L
		done
	done
done


