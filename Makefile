CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
LDFLAGS = -lm
NAME = main

SRC_DIR = src
OBJ_DIR = obj
INC_DIR = include

# Liste des sources et transformation en objets dans le dossier obj/
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDFLAGS)

# Règle pour compiler les .o dans le dossier obj/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ_DIR)/*.o

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re