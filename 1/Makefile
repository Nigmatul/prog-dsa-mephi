TARGET = lab1
CC = gcc
CFLAGS = -Werror -Wall -Wextra -pedantic

PATH_SRC = src
PATH_OBJ = obj
PATH_BIN = bin

HDR = $(wildcard $(PATH_SRC)/*.h)
SRC = $(wildcard $(PATH_SRC)/*.c)
OBJ = $(patsubst $(PATH_SRC)/%.c, $(PATH_OBJ)/%.o, $(SRC))

$(TARGET) : $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(PATH_BIN)/$(TARGET)

$(PATH_OBJ)/%.o : $(PATH_SRC)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm ./$(PATH_BIN)/* ./$(PATH_OBJ)/*.o

