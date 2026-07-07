CC = gcc
CXX = clang++

CFLAGS = -Wall -Wextra -std=c17 \
          -Iinclude \
          -I/opt/homebrew/opt/qpdf/include

# Homebrew prefixes for qpdf's own dependencies
OPENSSL_PREFIX = $(shell brew --prefix openssl)
JPEG_PREFIX = $(shell brew --prefix jpeg-turbo)

LDFLAGS = -L/opt/homebrew/opt/qpdf/lib \
          -L$(OPENSSL_PREFIX)/lib \
          -L$(JPEG_PREFIX)/lib

# Order matters: qpdf first, then the things IT depends on
LDLIBS = /opt/homebrew/opt/qpdf/lib/libqpdf.a \
         /opt/homebrew/opt/openssl@3/lib/libcrypto.a \
         /opt/homebrew/opt/jpeg-turbo/lib/libjpeg.a \
         -lz

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,obj/%.o,$(SRC))
TARGET = obj/manualduplex

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) $(LDFLAGS) $(LDLIBS) -o $(TARGET)

obj/%.o: src/%.c | obj
	$(CC) $(CFLAGS) -c $< -o $@

obj:
	mkdir -p obj

install: $(TARGET)
	sudo cp $(TARGET) /usr/libexec/cups/filter/manualduplex
	sudo chmod 755 /usr/libexec/cups/filter/manualduplex

clean:
	rm -rf obj
