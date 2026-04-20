/*
** EPITECH PROJECT, 2026
** token tree
** File description:
** The goal is to parc the cmd line
*/

#include "../include/struct.h"
#include "../include/libsrc.h"
#include "my.h"

int exec_semi_colon(char *token, shell_t **shell)
{
    int index = 0;
    char *left = 0;
    char *right = 0;

    for (int i = 0; token[i] != ';'; i++)
        index = i + 1;
    left = dstrndup(token, 0, index);
    right = dstrndup(token, index + 1, my_strlen(token));
    token_tree_cmd(left, *shell);
    token_tree_cmd(right, *shell);
    free(right);
    free(left);
    return (*shell)->return_value;
}

static void handle_right_part(int exit_status, char *right, shell_t **shell,
    int *fd)
{
    dup2(fd[0], STDIN_FILENO);
    close(fd[1]);
    close(fd[0]);
    token_tree_cmd(right, *shell);
}

static int create_pipe(shell_t **shell, char *left, char *right)
{
    int fd[2];
    pid_t pid;
    int exit_status = 0;

    pipe(fd);
    pid = fork();
    if (pid == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        token_tree_cmd(left, *shell);
        exit((*shell)->return_value);
    }
    if (pid > 0)
        handle_right_part(exit_status, right, shell, fd);
    waitpid(pid, NULL, 0);
    dup2((*shell)->std_in_out[1], STDIN_FILENO);
    return 0;
}

int exec_pipe(char *token, shell_t **shell)
{
    int index = 0;
    char *right = 0;
    char *left = 0;

    for (int i = 0; token[i] != '|'; i++)
        index = i + 1;
    right = dstrndup(token, 0, index);
    left = dstrndup(token, index + 1, my_strlen(token));
    if (no_command(right) == 0 || no_command(left) == 0) {
        error_printf("Invalid null command.\n");
        (*shell)->return_value = 1;
        return 1;
    }
    create_pipe(shell, right, left);
    return (*shell)->return_value;
}

int exec_stdout(char *token, shell_t **shell)
{
    int verif = 0;
    int index = 0;

    if (my_strstr(token, ">>") != NULL)
        verif = output_in_file(my_strdup(my_strstr(token, ">>")), 1);
    else
        verif = output_in_file(my_strdup(my_strstr(token, ">")), 0);
    for (int i = 0; token[i] != '\0'; i++) {
        if (token[i] == '>') {
            index = i;
            break;
        }
    }
    if (verif == -1)
        return 1;
    token_tree_cmd(dstrndup(token, 0, index), *shell);
    dup2((*shell)->std_in_out[0], STDOUT_FILENO);
    close(verif);
    return (*shell)->return_value;
}

static int read_shell_input(char *r_part, shell_t *shell)
{
    char *input = dstrndup(r_part, 2, my_strlen(r_part) - 1);

    dup2(STDIN_FILENO, STDOUT_FILENO);
    mini_printf("%s", input);
    dup2(shell->std_in_out[0], STDOUT_FILENO);
    return 2;
}

static int read_file_input(char *r_part)
{
    char *filepath = 0;
    int pos[2] = {-1, -1};
    int fd = 0;

    for (int i = 0; r_part[i] != '\0'; i++) {
        if (is_alphanum(r_part[i]) == 1 && pos[0] == -1)
            pos[0] = i;
        if (is_alphanum(r_part[i]) == 0 && pos[0] != -1)
            pos[1] = i;
    }
    if (pos[0] != -1 && pos[1] == -1)
        pos[1] = my_strlen(r_part);
    filepath = dstrndup(r_part, pos[0], pos[1]);
    fd = open(filepath, O_RDONLY);
    if (fd == -1)
        return fd;
    dup2(fd, STDIN_FILENO);
    return 0;
}

int exec_stdin(char *token, shell_t **shell)
{
    char **tab = sep_command_in_tab(token, "<");

    if (!tab)
        (*shell)->return_value = 1;
    else
        (*shell)->return_value = 0;
    return 0;
}
