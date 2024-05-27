TARGET = lab4a
CC = gcc

CFLAGS = -Werror -Wall -Wextra -pedantic -g

SRC_DIR = src
OBJ_DIR = obj

HDR = $(wildcard $(SRC_DIR)/*.h)
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))

.PHONY: all clean

all: $(OBJ) $(TARGET)

$(TARGET) : $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(OBJ_DIR)/%.o : $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -r ./$(OBJ_DIR)/* 
