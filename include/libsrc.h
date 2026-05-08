/*
** EPITECH PROJECT, 2026
** lib src
** File description:
** This is the lib src
*/

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/stat.h>
#include <crypt.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>
#include "struct.h"
#include <signal.h>
#include <sys/types.h>
#include <stdarg.h>
#include <termios.h>

#ifndef SRC
    #define SRC
    #define ERROR 1
    #define INVALID_ARG -2
    #define NO_ERROR 0
    #define UNFOUND_COMMAND 256
    #define COMMAND_NOT_FOUND 127
    #define PERMISSION_DENIED 126
    #define UNUSED __attribute__((unused))
    #define MAX_PATH 256
    #define RED "\033[31m"
    #define GRN "\033[32m"
    #define YEL "\033[33m"
    #define CYAN "\033[1;36m"
    #define BOLD "\033[1m"
    #define BLUE "\033[1;34m"
    #define RESET "\033[0m"
    #define CURSOR_LEFT "\033[D"
    #define CURSOR_RIGHT "\033[C"

shell_t *set_global(char **env);

env_t *remove_node(env_t *list, int index);

char **get_chain_to_tab(env_t *list);

shell_t *show_env(char **tab, shell_t *shell);

shell_t *set_env(char **tab, shell_t *shell);

char *my_getenv(char *search, char **env);

int no_command(char *command);

shell_t *get_cd(char **tab, shell_t *shell);

shell_t *unset_env(char **tab, shell_t *shell);

env_t *add_node(env_t *list, char *value);

shell_t *parc_command(char *cm, shell_t *shell);

shell_t *write_in_file(char **tab, shell_t *shell, int index, int is_double);

char ***get_all_command(char **tab);

char **get_all_sep(char **tab);

int is_redirection(char *c);

int exec_semi_colon(char *token, shell_t **shell);

int exec_pipe(char *token, shell_t **shell);

int exec_stdout(char *token, shell_t **shell);

int exec_stdin(char *token, shell_t **shell);

int output_in_file(char *filepath, int is_double);

shell_t *found_path(char **tab, shell_t *shell);

char **sep_command_in_tab(char *cm, char *sep);

int error_printf(const char *format, ...);

char *get_current_path(char **env_copy);

void print_prompt(char **env_copy);

char *get_env_value(char **env, char *arg);

void print_exit(void);

line_edit_t *insert_char_to_list(char c, line_edit_t *list);

line_edit_t *remove_border(line_edit_t *start, line_edit_t *end);

line_edit_t *empty_line(line_edit_t *current);

void print_line_ter(line_edit_t *head, line_edit_t *current);

char *get_line_from_list(char c, shell_t **shell);

env_t *set_chain_env(char **env);

char *get_line_from_list(char c, shell_t **shell);

line_edit_t *key_backspace(char c UNUSED, line_edit_t *list);

line_edit_t *key_enter(char c UNUSED, line_edit_t *list);

line_edit_t *key_eof(char c UNUSED, line_edit_t *list);

line_edit_t *key_start_end(char c UNUSED, line_edit_t *list);

line_edit_t *key_delete_side(char c, line_edit_t *list);

line_edit_t *key_cancel(char c UNUSED, line_edit_t *list);

void handler(int num UNUSED);

auto_comp_t *get_tab_command(char *cmd, shell_t *shell);

auto_comp_t *add_cmd_to_list(auto_comp_t *list, char *name, char *dir);

auto_comp_t *add_to_chain(auto_comp_t *full_list, auto_comp_t *chain_to_add);

shell_t *auto_comp(char *line, shell_t *shell);

shell_t *my_built_in_history(char **tab, shell_t *shell);

void save_history(shell_t *shell);

void load_history(shell_t *shell);

history_t *add_to_history(history_t *history, char *command);
#endif
