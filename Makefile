CC = gcc

CFLAGS = -Wall -Wextra -std=c17 -Iinclude

SRC = $(wildcard src/*.c)

OBJ = $(SRC:.c=.o)

TARGET = pdf

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)
