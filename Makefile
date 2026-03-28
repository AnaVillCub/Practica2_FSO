# Variables de compilación
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

# Objetos necesarios para cada ejecutable
OBJ_SALA = $(OBJ_DIR)/sala.o
OBJ_SHELL = $(OBJ_DIR)/mini_shell.o $(OBJ_SALA)
OBJ_MAIN = $(OBJ_DIR)/main.o $(OBJ_DIR)/sucursal.o

# Ejecutables finales
TARGET_SHELL = $(BIN_DIR)/mini_shell
TARGET_MAIN = $(BIN_DIR)/main

# Regla por defecto: compila todo
all: setup $(TARGET_SHELL) $(TARGET_MAIN)

# Crear directorios necesarios
setup:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Compilación del ejecutable mini_shell
$(TARGET_SHELL): $(OBJ_SHELL)
	$(CC) $(CFLAGS) -o $@ $^

# Compilación del ejecutable main
$(TARGET_MAIN): $(OBJ_MAIN)
	$(CC) $(CFLAGS) -o $@ $^

# Regla genérica para archivos objeto (.o)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpieza de archivos temporales y binarios
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all setup clean
