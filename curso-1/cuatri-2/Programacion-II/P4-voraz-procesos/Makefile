# Opciones de compilación, muestra todos los warnings (-Wall)
CC = gcc
CFLAGS = -Wall -I.

# Nombre del ejecutable
OUTPUT = ejecutable

# Fuentes: todos los archivos .c necesarios
SRCS = main.c

# Ficheros .o: todos los .o con un análogo .c en SRCS
OBJS = $(SRCS:.c=.o)

# Regla principal: genera el ejecutable
$(OUTPUT): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# Regla para generar los .o
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Limpiar todo (ejecutable y objetos)
cleanall: clean
	rm -f $(OUTPUT)

# Limpiar objetos y archivos temporales
clean:
	rm -f *.o *~
