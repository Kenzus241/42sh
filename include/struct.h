/*
** EPITECH PROJECT, 2026
** struct lib
** File description:
** THe goal
*/

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/stat.h>
#include <crypt.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>

#ifndef STRUCT
    #define STRUCT
    #define NO_PATH 125

typedef struct env {
    char *env;
    struct env *next;
}env_t;

typedef struct line_edit_s {
    char c;
    int ascii;
    struct line_edit_s *next;
    struct line_edit_s *previous;
} line_edit_t;

typedef struct history_s {
    int id;
    char *time_str;
    char *command;
    struct history_s *next;
    struct history_s *prev;
} history_t;
typedef struct shell {
    env_t *env_lc;
    char **env;
    int return_value;
    int exit;
    int fd;
    char *last_path;
    int check;
    int std_in_out[2];
    char ***all_command;
    char **list_sep;
    char *auto_comp;
    line_edit_t *line;
    struct termios *save;
    struct termios *terminal;
    pid_t pid;
    history_t *history;
}shell_t;

typedef struct keyboard_s {
    int ascii_code;
    line_edit_t *(*exec_keys)(char c, line_edit_t *current_node);
} keyboard_t;

typedef struct command_s {
    char *cmd;
    shell_t *(*exec_cmd)(char **tab, shell_t *shell);
} command_t;

typedef struct token {
    char *token;
    int (*exec_token)(char *token, shell_t **shell);
}token_t;

typedef struct auto_comp_s {
    char *cmd;
    char *dir;
    struct auto_comp_s *next;
} auto_comp_t;

shell_t *token_tree_cmd(char *cm, shell_t *shell);
#endif
