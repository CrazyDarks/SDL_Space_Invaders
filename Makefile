CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -O2 $(shell sdl2-config --cflags)
LDFLAGS = $(shell sdl2-config --libs) -lSDL2_image -lSDL2_ttf

SRC     = $(wildcard src/*.c)
TARGET  = space_invaders

.PHONY: all asan run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

asan:
	$(CC) -Wall -Wextra -std=c11 -g -fsanitize=address,undefined $(shell sdl2-config --cflags) $(SRC) -o $(TARGET)_asan $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET)_asan
