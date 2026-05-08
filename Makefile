## ----------------------------------------------------------------------------------- ##
##                                                                                     ##
## EPITECH PROJECT - Sat, May, 2026                                                    ##
## Title           - G-PSU-200-LIL-2-1-42sh-6                                          ##
## Description     -                                                                   ##
##     Makefile                                                                        ##
##                                                                                     ##
## ----------------------------------------------------------------------------------- ##
##                                                                                     ##
##       ▄▀▀█▄▄▄▄  ▄▀▀▄▀▀▀▄  ▄▀▀█▀▄    ▄▀▀▀█▀▀▄  ▄▀▀█▄▄▄▄  ▄▀▄▄▄▄   ▄▀▀▄ ▄▄            ##
##      ▐  ▄▀   ▐ █   █   █ █   █  █  █    █  ▐ ▐  ▄▀   ▐ █ █    ▌ █  █   ▄▀           ##
##        █▄▄▄▄▄  ▐  █▀▀▀▀  ▐   █  ▐  ▐   █       █▄▄▄▄▄  ▐ █      ▐  █▄▄▄█            ##
##        █    ▌     █          █        █        █    ▌    █         █   █            ##
##       ▄▀▄▄▄▄    ▄▀        ▄▀▀▀▀▀▄   ▄▀        ▄▀▄▄▄▄    ▄▀▄▄▄▄▀   ▄▀  ▄▀            ##
##       █    ▐   █         █       █ █          █    ▐   █     ▐   █   █              ##
##       ▐        ▐         ▐       ▐ ▐          ▐        ▐         ▐   ▐              ##
##                                                                                     ##
## ----------------------------------------------------------------------------------- ##

SRC_DIR = src/

HANG_DIR = $(SRC_DIR)hangman/

SRC = $(SRC_DIR)check_all_redirection.c   \
    $(SRC_DIR)env.c \
    $(SRC_DIR)exec_command.c    \
    $(SRC_DIR)get_cd.c  \
    $(SRC_DIR)main_tree_fnct.c  \
    $(SRC_DIR)alias.c \
    $(SRC_DIR)unalias.c \
    $(SRC_DIR)set_global.c  \
    $(SRC_DIR)token_tree.c  \
    $(SRC_DIR)write_in_file.c   \
    $(SRC_DIR)path_handling.c   \
    $(SRC_DIR)sep_command.c \
    $(SRC_DIR)error_printf.c    \
    $(SRC_DIR)get_tab_cmd.c \
    $(SRC_DIR)auto_comp.c   \
    $(SRC_DIR)history.c \
    $(SRC_DIR)utility.c \
    $(SRC_DIR)backticks.c   \
    $(SRC_DIR)new_prompt.c \
    $(SRC_DIR)bang.c    \
    $(SRC_DIR)job_control.c \
    $(SRC_DIR)job_builtins.c \
    $(SRC_DIR)hangman_init.c \
    $(HANG_DIR)hangman.c \
    $(HANG_DIR)asterix_word_converter.c \
    $(HANG_DIR)launch_hangman.c

MAIN_SRC = main.c

TESTS_DIR = test/
SRC_TESTS = $(TESTS_DIR)test_shell_features.c 

NAME = 42sh
NAME_TESTS = unit_tests

CC = epiclang
CFLAGS = -g -Wextra -Wall -Iinclude
LDFLAGS = -L lib/my
LDLIB = -lmy

all : $(NAME)

$(NAME): $(SRC) $(MAIN_SRC)
	make -C lib/my
	$(CC) -o $(NAME) $(SRC) $(MAIN_SRC) $(CFLAGS) $(LDFLAGS) $(LDLIB)

unit_tests:
	make -C lib/my
	$(CC) -o $(NAME_TESTS) $(SRC) $(SRC_TESTS) $(CFLAGS) $(LDFLAGS) $(LDLIB) --coverage -lcriterion

tests_run: clean $(NAME) unit_tests
	./unit_tests
	gcovr --root . --exclude test/ --search-path src/ --search-path src/hangman/
	gcovr --root . --exclude test/ --search-path src/ --search-path src/hangman/ --branches

clean:
	rm -f *.o $(SRC_DIR)*.o $(HANG_DIR)*.o
	find . -name "*.gcda" -delete
	find . -name "*.gcno" -delete
	make -C lib/my clean

fclean: clean
	rm -f $(NAME)
	rm -f $(NAME_TESTS)
	make -C lib/my fclean

re: fclean all
