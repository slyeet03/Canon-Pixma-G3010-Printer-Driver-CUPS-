CC = gcc

CFLAGS = -Wall -Wextra -std=c17 \
          -Iinclude \
          -I/opt/homebrew/opt/qpdf/include

LDFLAGS = -L/opt/homebrew/opt/qpdf/lib

LDLIBS = -lqpdf

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,obj/%.o,$(SRC))

TARGET = obj/manualduplex

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) $(LDLIBS) -o $(TARGET)

obj/%.o: src/%.c | obj
	$(CC) $(CFLAGS) -c $< -o $@

obj:
	mkdir -p obj

install: $(TARGET)
	sudo cp $(TARGET) /usr/libexec/cups/filter/manualduplex
	sudo chmod 755 /usr/libexec/cups/filter/manualduplex

clean:
	rm -rf obj
