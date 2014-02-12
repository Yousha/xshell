CC = gcc
CFLAGS = -Wall -Wextra -g -pedantic -std=c99

TARGET = xshell
OBJS = main.o

all: $(TARGET)

$(TARGET): main.c main.h
    $(CC) $(CFLAGS) main.c -o $(TARGET)

run: $(TARGET)
    ./$(TARGET)

clean:
    rm -f $(TARGET)

.PHONY: all run clean
