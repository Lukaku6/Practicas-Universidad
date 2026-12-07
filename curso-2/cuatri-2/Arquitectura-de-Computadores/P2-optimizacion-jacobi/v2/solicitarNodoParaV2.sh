#!/bin/bash
#SBATCH -J jacobi_versions
#SBATCH -t 04:00:00
#SBATCH -N 1
#SBATCH --cpus-per-task=1
#SBATCH --mem=4G
#SBATCH -o salida_v2.out
#SBATCH -e salida_v2.err

make

echo "version,n,iteraciones,norm2,ciclos" > resultados_v2.csv

versions=("v2Bloques" "v2DivisionLazo" "v2Reduccion" "v2Unroll")

for version in "${versions[@]}"
do
    for n in 1250 2000 3200
    do
        for i in {1..10}
        do
            echo "Ejecutando $version con n=$n repeticion=$i"
            ./$version $n
        done
    done
done
