##
## EPITECH PROJECT, 2025
## makefile
## File description:
## make file
##

CC = epiclang

SRC = my_getnbr.c     \
		my_putchar.c    \
		my_put_nbr.c    \
		my_putstr.c     \
		my_strcmp.c     \
		my_strncmp.c     \
		my_strcpy.c     \
		my_strlen.c     \
		is_same.c	\
		my_verif_strstr.c	\
		my_strcat.c	\
		get_nbr.c	\
		my_verif_strchar.c	\
		my_strdup.c	\
		same_str.c	\
		mini_printf.c	\
		get_len_tab.c	\
		my_str_to_word_array.c	\
		my_str_to_word_array_sh.c	\
		my_tabdup.c	\
		is_digits.c \
		my_dstrncpy.c	\
		is_alphanum.c	\
		my_strstr.c	\

OBJ =	$(SRC:.c=.o)

NAME = libmy.a

all : $(NAME)

$(NAME) : $(OBJ)
	ar rc $(NAME) $(OBJ)
	cp $(NAME) ..
	cp my.h ../../include

clean :
	rm -f $(OBJ)
fclean : clean
	rm -f $(NAME)
	rm -f ../$(NAME)

re : fclean all
