CC = gcc
CFLAGS = -Wall -I.
LIBS = -lm

OUTPUT = ejecutable

SRCS = main.c \
       abin.c \
       cola.c \
       funcionesArboles.c \
       pila.c \
       recorridos.c

OBJS = $(SRCS:.c=.o)

$(OUTPUT): $(OBJS)
	$(CC) -o $(OUTPUT) $(OBJS) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

cleanall: clean
	rm -f $(OUTPUT)

clean:
	rm -f *.o *~
