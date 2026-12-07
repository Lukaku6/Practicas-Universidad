# Compilación principal
all: v1

# Regla para v1
v2: v1.c
	$(CC) $(CFLAGS) -Wall -o v1 v1.c -lm

# Ejecutar 10 veces
run_v2: v1
	for i in 1 2 3 4 5 6 7 8 9 10; do ./v1 $(ARGS); done

# Limpiar ejecutables
clean:
	rm -f v1

############################################
# Este de abajo es el definitivo, el de arriba es solo para guardar los resultados de las versiones que vayamos teniendo

#all: v1 v2 v3 v4

#v1: v1.c
#	$(CC) $(CFLAGS) -Wall -o v1 v1.c -lm
	
#v2: v2.c
#	$(CC) $(CFLAGS) -Wall -o v2 v2.c -lm
	
#v3: v3.c
#	$(CC) $(CFLAGS) -mavx2 -mfma -Wall -o v3 v3.c -lm
	
#v4: v4.c
#	$(CC) $(CFLAGS) -fopenmp -Wall -o v4 v4.c -lm

#run: v1 v2 v3 v4
#	for i in 1 2 3 4 5 6 7 8 9 10; do ./v1 $(ARGS); done
#	for i in 1 2 3 4 5 6 7 8 9 10; do ./v2 $(ARGS); done
#	for i in 1 2 3 4 5 6 7 8 9 10; do ./v3 $(ARGS); done
#	for i in 1 2 3 4 5 6 7 8 9 10; do ./v4 $(ARGS); done

#clean:
#	rm -f v1 v2 v3 v4
