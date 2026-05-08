/*
** EPITECH PROJECT, 2026
** my_sh
** File description:
** The goal is to recreate a shell
*/

#include "include/my.h"
#include "include/libsrc.h"
#include "include/struct.h"

shell_t *check_command_return(shell_t *shell, char *line)
{
    char **tab = my_str_to_word_array(line, " \t");

    if (shell->check == 1) {
        shell->check = -1;
        return shell;
    }
    if (shell->return_value == -2) {
        error_printf("%s: Too many arguments.\n", tab[0]);
        shell->return_value = 1;
    }
    if (shell->return_value == 255) {
        error_printf("%s: Command not found.\n", tab[0]);
        shell->return_value = 1;
    }
    return shell;
}

static char *clean_cm(char *command)
{
    int nb = my_strlen(command);
    char *new_cm = malloc(nb);

    if (!new_cm)
        return NULL;
    return my_strncpy(new_cm, command, nb - 1);
}

static void display_prompt(shell_t *shell, char **env)
{
    if (isatty(0)) {
        update_jobs(shell);
        print_prompt(env);
    }
}

static void check_line(char *line, shell_t *shell)
{
    if (line == NULL)
        return;
    line = clean_cm(line);
    line = handle_bang(line, shell);
    if (line == NULL) {
        shell->return_value = 1;
        display_prompt(shell, shell->env);
        return;
    }
    if (no_command(line) == 1) {
        shell->history = add_to_history(shell->history, line);
    }
    shell = token_tree_cmd(line, shell);
    shell = check_command_return(shell, line);
}

static void shell_loop(shell_t *shell, char *line, char **env)
{
    size_t len = 0;
    int len_get = 0;

    while (1) {
        display_prompt(shell, env);
        len_get = getline(&line, &len, stdin);
        if (len_get == -1) {
            save_history(shell);
            print_exit();
            break;
        }
        if (!line || line[0] == '\n' || line[0] == '\0')
            continue;
        check_line(line, shell);
        if (shell->check == -1) {
            save_history(shell);
            break;
        }
        line = NULL;
    }
}

int my_sh(shell_t *shell, char **env)
{
    char *line = NULL;

    if (isatty(0)) {
        signal(SIGINT, handler);
        signal(SIGTSTP, SIG_IGN);
        signal(SIGTTIN, SIG_IGN);
        signal(SIGTTOU, SIG_IGN);
        setpgid(getpid(), getpid());
        tcsetpgrp(0, getpid());
    }
    shell_loop(shell, line, env);
    free(line);
    return shell->return_value;
}

int main(int ac, UNUSED char **av, char **env)
{
    shell_t *shell = set_global(env);
    int exit = 0;

    if (ac > 1)
        return 84;
    load_history(shell);
    exit = my_sh(shell, env);
    return exit;
}
