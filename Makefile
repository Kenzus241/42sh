#
## EPITECH PROJECT, 2025
## Makefile
## File description:
## makefile
##

SRC_DIR = src/

HANG_DIR = $(SRC_DIR)hangman/

SRC = main.c	\
	$(SRC_DIR)check_all_redirection.c	\
	$(SRC_DIR)env.c	\
	$(SRC_DIR)exec_command.c	\
	$(SRC_DIR)get_cd.c	\
	$(SRC_DIR)main_tree_fnct.c	\
	$(SRC_DIR)alias.c \
	$(SRC_DIR)unalias.c \
	$(SRC_DIR)set_global.c	\
	$(SRC_DIR)token_tree.c	\
	$(SRC_DIR)write_in_file.c	\
	$(SRC_DIR)path_handling.c	\
	$(SRC_DIR)sep_command.c	\
	$(SRC_DIR)error_printf.c	\
	$(SRC_DIR)get_tab_cmd.c	\
	$(SRC_DIR)auto_comp.c	\
	$(SRC_DIR)history.c \
	$(SRC_DIR)utility.c \
	$(SRC_DIR)backticks.c	\
	$(SRC_DIR)new_prompt.c \
	$(SRC_DIR)bang.c	\
	$(SRC_DIR)job_control.c \
	$(SRC_DIR)job_builtins.c \
	$(SRC_DIR)hangman_init.c\
	$(HANG_DIR)hangman.c\
	$(HANG_DIR)asterix_word_converter.c\
	$(HANG_DIR)launch_hangman.c\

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
