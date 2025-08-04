SRC_DIR = src
BUILD_DIR = build
INCLUDE_DIR = include
BIN_DIR = bin

CC = gcc
CFLAGS = -Wall -I$(INCLUDE_DIR)

CLIENT_SRC = $(SRC_DIR)/client.c
SERVER_SRC = $(SRC_DIR)/server.c

COMMON_SRC = $(SRC_DIR)/common.c
CLIENT_ACTIONS_SRC = $(SRC_DIR)/client_actions.c
SERVER_ACTIONS_SRC = $(SRC_DIR)/server_actions.c

CLIENT_OBJ = $(BUILD_DIR)/client.o $(BUILD_DIR)/client_actions.o $(BUILD_DIR)/common.o
SERVER_OBJ = $(BUILD_DIR)/server.o $(BUILD_DIR)/server_actions.o $(BUILD_DIR)/common.o

CLIENT_BIN = $(BIN_DIR)/client
SERVER_BIN = $(BIN_DIR)/server

all: $(CLIENT_BIN) $(SERVER_BIN)

$(CLIENT_BIN): $(CLIENT_OBJ)
	mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(SERVER_BIN): $(SERVER_OBJ)
	mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/client.o: $(CLIENT_SRC) $(INCLUDE_DIR)/common.h $(INCLUDE_DIR)/client_actions.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/server.o: $(SERVER_SRC) $(INCLUDE_DIR)/common.h $(INCLUDE_DIR)/server_actions.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/common.o: $(COMMON_SRC) $(INCLUDE_DIR)/common.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/client_actions.o: $(CLIENT_ACTIONS_SRC) $(INCLUDE_DIR)/client_actions.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/server_actions.o: $(SERVER_ACTIONS_SRC) $(INCLUDE_DIR)/server_actions.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all clean

