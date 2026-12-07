#!/bin/bash
#SBATCH -J jacobi_v1
#SBATCH -t 01:00:00
#SBATCH -N 1
#SBATCH --cpus-per-task=1
#SBATCH --mem=4G
#SBATCH -o salida_v1.out
#SBATCH -e salida_v1.err

make v2

echo "version,n,iteraciones,norm2,ciclos" > resultados_v2.csv

for n in 1250 2000 3200
do
    for i in 1 2 3 4 5 6 7 8 9 10
    do
        echo "Ejecutando v1 con n=$n repeticion=$i"
        ./v1 $n
    done
done
