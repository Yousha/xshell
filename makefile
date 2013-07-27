CC = gcc
CFLAGS = -Wall -Wextra -g -pedantic -std=c99

all: xshell

xshell: main.c
	$(CC) $(CFLAGS) main.c -o xshell

clean:
	rm -f xshell

.PHONY: all clean
