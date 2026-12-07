CC=gcc -Wall

LIBS = -lm

HEADER_FILES_DIR = ./include

INCLUDES = -I $(HEADER_FILES_DIR)

OUTPUT = ejecutable

LIB_HEADERS = $(HEADER_FILES_DIR)/matriz.h

SRCS = main.c suma.c producto.c obtenerElemento.c imprimirMatriz.c destruirMatriz.c crearMatriz.c asignarElemento.c

OBJS = $(SRCS:.c=.o)

$(OUTPUT): $(OBJS)
	$(CC) -o $(OUTPUT) $(OBJS) $(LIBS)

%.o: %.c $(LIB_HEADERS)
	$(CC) -c -o $@ $< $(INCLUDES)
cleanall: clean
	rm -f $(OUTPUT)

clean:
	rm -f *.o *~
