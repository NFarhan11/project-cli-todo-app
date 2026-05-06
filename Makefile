CC=gcc
CFLAGS=-Wall -Wextra -std=c11

all:
	$(CC) main.c todo.c storage.c cli.c -o todo $(CFLAGS)

clean:
	rm -f todo