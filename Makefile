#
## EPITECH PROJECT, 2025
## Makefile
## File description:
## makefile
##

SRC = main.c	\
	src/check_all_redirection.c	\
	src/env.c	\
	src/exec_command.c	\
	src/get_cd.c	\
	src/main_tree_fnct.c	\
	src/set_global.c	\
	src/token_tree.c	\
	src/write_in_file.c	\
	src/path_handling.c	\
	src/sep_command.c	\
	src/error_printf.c	\
	src/get_tab_cmd.c	\
	src/auto_comp.c	\
	src/history.c \
	src/utility.c \
	src/new_prompt.c \
	src/init_env.c	\
	src/draw_line.c	\
	src/handle_arrow_key.c	\
	src/handle_keyboard.c	\
	src/get_clipboard.c	\

CC = epiclang

NAME = 42sh

OBJ = $(SRC:.c=.o)

CFLAGS = -g -Wextra -Wall -Iinclude

LDFLAGS = -L lib/my

LDLIB =  -lmy

all : $(NAME)

$(NAME): $(OBJ)
	make -C lib/my
	$(CC) $(SRC) -o $(NAME) $(CFLAGS) $(LDFLAGS) $(LDLIB)

clean:
	rm -f $(OBJ)
	make -C lib/my clean

fclean: clean
	rm -f $(NAME)
	make -C lib/my fclean

re:	all
	rm $(OBJ)
	make -C lib/my clean
