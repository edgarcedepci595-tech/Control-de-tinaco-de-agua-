
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Ilib/sqlite $(shell pkg-config --cflags libcurl)
LDLIBS = $(shell pkg-config --libs libcurl)

ifeq ($(OS),Windows_NT)
    TARGET = control_agua.exe
    MKDIR = if not exist build mkdir build
    CLEAN = if exist build rmdir /S /Q build
    REMOVE = if exist $(TARGET) del /Q $(TARGET)
else
    TARGET = control_agua
    MKDIR = mkdir -p build
    CLEAN = rm -rf build
    REMOVE = rm -f $(TARGET)
endif

SRC = src/main.c src/control.c src/sensor.c src/datos.c src/analisis.c src/notas.c src/red.c src/mqtt.c

.PHONY: all run clean

all: $(TARGET)

build/sqlite3.o: lib/sqlite/sqlite3.c lib/sqlite/sqlite3.h
	$(MKDIR)
	$(CC) -std=c11 -O0 -c lib/sqlite/sqlite3.c -o build/sqlite3.o

$(TARGET): $(SRC) src/control.h src/sensor.h src/datos.h src/analisis.h src/notas.h src/red.h src/mqtt.h build/sqlite3.o
	$(CC) $(CFLAGS) $(SRC) build/sqlite3.o -o $(TARGET) $(LDLIBS)

run: all
	./$(TARGET)

clean:
	$(CLEAN)
	$(REMOVE)
