##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Fixed makefile
##

SRC = main.c    \
    src/check_all_redirection.c \
    src/env.c   \
    src/exec_command.c  \
    src/get_cd.c    \
    src/main_tree_fnct.c    \
    src/set_global.c    \
    src/token_tree.c    \
    src/write_in_file.c \
    src/path_handling.c \
    src/sep_command.c   \
    src/error_printf.c  \
    src/history.c

CC = epiclang

NAME = mysh

OBJ = $(SRC:.c=.o)

CFLAGS = -g -Wextra -Wall -Iinclude

LDFLAGS = -L lib/my

LDLIB = -lmy

all : $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ)
	make -C lib/my
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIB)

clean:
	rm -f $(OBJ)
	make -C lib/my clean

fclean: clean
	rm -f $(NAME)
	make -C lib/my fclean

re: fclean all

.PHONY: all clean fclean re