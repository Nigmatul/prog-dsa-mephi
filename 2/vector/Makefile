TARGET = lab2
CC = gcc

CFLAGS = -Werror -Wall -Wextra -pedantic -DVECTOR -DCAPACITY=10
CFLAGS_R = -O2
CFLAGS_D = -g

SRC_DIR = src
OBJ_DIR = obj

RELEASE_DIR = release
DEBUG_DIR = debug

R_OBJ_DIR = $(RELEASE_DIR)/obj
D_OBJ_DIR = $(DEBUG_DIR)/obj

HDR = $(wildcard $(SRC_DIR)/*.h)
SRC = $(wildcard $(SRC_DIR)/*.c)
RELEASE_OBJ = $(patsubst $(SRC_DIR)/%.c, $(R_OBJ_DIR)/%.o, $(SRC))
DEBUG_OBJ = $(patsubst $(SRC_DIR)/%.c, $(D_OBJ_DIR)/%.o, $(SRC))

.PHONY: all release debug clean

all: release debug


# Release build
release: CFLAGS += -O2
release: $(RELEASE_OBJ)
release: $(RELEASE_DIR)/$(TARGET)

# Debug build
debug: CFLAGS += -g
debug: $(DEBUG_OBJ)
debug: $(DEBUG_DIR)/$(TARGET)


$(RELEASE_DIR)/$(TARGET) : $(RELEASE_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(DEBUG_DIR)/$(TARGET) : $(DEBUG_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(R_OBJ_DIR)/%.o : $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(D_OBJ_DIR)/%.o : $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -r ./$(RELEASE_DIR)/* ./$(DEBUG_DIR)/*  
