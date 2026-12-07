CC = gcc
CFLAGS = -Wall -I.
LIBS = -lm

OUTPUT = ejecutable

SRCS = $(wildcard *.c)


OBJS = $(SRCS:.c=.o)

$(OUTPUT): $(OBJS)
	$(CC) -o $(OUTPUT) $(OBJS) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

cleanall: clean
	rm -f $(OUTPUT)

clean:
	rm -f *.o *~



