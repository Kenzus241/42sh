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

#ifndef SRC
    #define SRC
    #define ERROR 1
    #define INVALID_ARG -2
    #define NO_ERROR 0
    #define UNFOUND_COMMAND 256
    #define COMMAND_NOT_FOUND 127
    #define PERMISSION_DENIED 126
shell_t *set_global(char **env);

env_t *remove_node(env_t *list, int index);

char **get_chain_to_tab(env_t *list);

shell_t *show_env(char **tab, shell_t *shell);

shell_t *set_env(char **tab, shell_t *shell);

char *my_getenv(char *search, char **env);

shell_t *get_cd(char **tab, shell_t *shell);

shell_t *unset_env(char **tab, shell_t *shell);

env_t *add_node(env_t *list, char *value);

shell_t *parc_command(char *cm, shell_t *shell);

shell_t *write_in_file(char **tab, shell_t *shell, int index, int is_double);

char ***get_all_command(char **tab);

int no_command(char *command);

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

auto_comp_t *get_tab_command(char *cmd, shell_t *shell);

auto_comp_t *add_cmd_to_list(auto_comp_t *list, char *name, char *dir);

auto_comp_t *add_to_chain(auto_comp_t *full_list, auto_comp_t *chain_to_add);

shell_t *auto_comp(char *line, shell_t *shell);

shell_t *my_built_in_history(char **tab, shell_t *shell);

void save_history(shell_t *shell);

void load_history(shell_t *shell);

history_t *add_to_history(history_t *history, char *command);
#endif
