CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS = -lm

SRC_DIR = src
OBJ_DIR = test
INC_DIR = include

# Sources communes (tout sauf les deux main)
COMMON_SRC = $(filter-out $(SRC_DIR)/main.c $(SRC_DIR)/tas_main.c, $(wildcard $(SRC_DIR)/*.c))
COMMON_OBJ = $(COMMON_SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Objets spécifiques à chaque exécutable
MAIN_OBJ     = $(OBJ_DIR)/main.o
TAS_MAIN_OBJ = $(OBJ_DIR)/tas_main.o

all: main tas_main

# Exécutable classique
main: $(COMMON_OBJ) $(MAIN_OBJ)
	$(CC) $^ -o $@ $(LDFLAGS)

# Exécutable version tas
tas_main: $(COMMON_OBJ) $(TAS_MAIN_OBJ)
	$(CC) $^ -o $@ $(LDFLAGS)

# Règle générique pour les .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ_DIR)/*.o

fclean: clean
	rm -f main tas_main

re: fclean all

.PHONY: all clean fclean re