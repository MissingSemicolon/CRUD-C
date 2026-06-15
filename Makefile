CC=gcc
# Linux / Docker paths for PostgreSQL headers and libraries
CFLAGS=-I/usr/include/postgresql
LDFLAGS=-lpq
SRC_DIR=src
OBJ_DIR=obj
BIN=crud_docs.exe

# Ensure the obj directory exists, then compile everything
all: dirs $(BIN)

dirs:
	mkdir -p $(OBJ_DIR)

$(BIN): $(OBJ_DIR)/database.o $(OBJ_DIR)/document.o $(OBJ_DIR)/main.o
	$(CC) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/database.o: $(SRC_DIR)/database.c $(SRC_DIR)/database.h
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/document.o: $(SRC_DIR)/document.c $(SRC_DIR)/document.h
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/main.o: $(SRC_DIR)/main.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)
	rm -f $(BIN)
