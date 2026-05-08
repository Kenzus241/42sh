##
## EPITECH PROJECT, 2025
## makefile
## File description:
## make file
##

CC = epiclang

SRC = set_global.c	\
		get_cd.c	\
		env.c	\
		exec_command.c	\
		write_in_file.c	\
		check_all_redirection.c	\
		main_tree_fnct.c	\
		token_tree.c	\
		path_handeling.c	\
		utility.c \
		new_prompt.c \
		error_printf.c	\
		auto_comp.c	\
		get_tab_cmd.c	\
		history.c\
		bang.c \
		job_control.c \
		job_builtins.c \
		hangman/hangman.c\
	    hangman/asterix_word_converter.c\
		hangman/launch_hangman.c\

OBJ =	$(SRC:.c=.o)

LIB = libsrc.a

all : $(NAME)

$(NAME) : $(OBJ)
	ar rc libsrc.a $(OBJ)
	cp struct.h ../../include
	cp libsrc.a ..
	cp libsrc.h ../../include

clean :
	rm -f $(OBJ)
fclean : clean
	rm -f $(NAME)

re : fclean all
