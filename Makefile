CC      = cc
CFLAGS  = -Wall -Wextra -std=c11 -g -MMD -MP -Iinclude

SRC_DIR   = src
BUILD_DIR = build

NAME    = $(BUILD_DIR)/smartpuck
SRC     = $(wildcard $(SRC_DIR)/*.c)
OBJ     = $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEP     = $(OBJ:.o=.d)

.PHONY: all run clean re

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

run: $(NAME)
	./$(NAME)

clean:
	rm -rf $(BUILD_DIR)

re: clean
	$(MAKE) all
	./$(NAME)

-include $(DEP)
