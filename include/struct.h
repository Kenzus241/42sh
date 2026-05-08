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
#include <fcntl.h>

#ifndef STRUCT
    #define STRUCT
    #define NO_PATH 125

typedef struct env {
    char *env;
    struct env *next;
}env_t;

typedef struct alias_s {
    char *name;
    char *value;
    struct alias_s *next;
} alias_t;

typedef struct history_s {
    int id;
    char *time_str;
    char *command;
    struct history_s *next;
    struct history_s *prev;
} history_t;
typedef enum job_state_e {
    RUNNING,
    STOPPED,
    DONE
} job_state_t;

typedef struct job_s {
    pid_t pid;
    pid_t pgid;
    int id;
    job_state_t state;
    struct job_s *next;
} job_t;
typedef struct shell {
    env_t *env_lc;
    alias_t *alias_list;
    char **env;
    int return_value;
    int exit;
    int fd;
    char *last_path;
    int check;
    int std_in_out[2];
    char ***all_command;
    char **list_sep;

    pid_t pid;
    history_t *history;
    job_t *jobs;
}shell_t;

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

typedef struct hangman_s {
    char *filepath;
    char **file_content;
    char *word;
    int tries;
} hangman_t;

shell_t *token_tree_cmd(char *cm, shell_t *shell);
#endif
