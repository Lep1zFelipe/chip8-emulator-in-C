CC=gcc
CFLAGS=-Wall -Wextra -Werror -Wno-unused-function $(shell sdl2-config --cflags)
LDLIBS=$(shell sdl2-config --libs)
SRC=src/main.c src/display.c src/chip8.c src/audio.c
INCLUDES=src/includes/display.h src/includes/chip8.h src/includes/audio.h
BIN=main

all: $(BIN)
	./$(BIN)

$(BIN): $(SRC) $(INCLUDES)
	$(CC) $(CFLAGS) $(SRC) -o $(BIN) $(LDLIBS)

clean:
	rm -f $(BIN)

.PHONY: santi clean