/*
** EPITECH PROJECT, 2026
** my_sh
** File description:
** The goal is to recreate a shell
*/

#include "include/my.h"
#include "include/libsrc.h"
#include "include/struct.h"

shell_t *check_command_return(shell_t *shell, char *line, char **env)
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
    update_jobs(shell);
    if (isatty(0))
        print_prompt(env);
    return shell;
}

static char *clean_cm(char *command)
{
    int nb = my_strlen(command);
    char *new_cm = malloc(nb);

    return my_strncpy(new_cm, command, nb - 1);
}

static void check_line(char *line, char **env, shell_t *shell)
{
    if (line != NULL) {
        line = clean_cm(line);
        if (no_command(line) == 1) {
            shell->history = add_to_history(shell->history, line);
        }
        shell = token_tree_cmd(line, shell);
        shell = check_command_return(shell, line, env);
    }
}

int my_sh(shell_t *shell, char **env)
{
    char *line = NULL;
    size_t len = 0;

    if (isatty(0)) {
        signal(SIGINT, handler);
        signal(SIGTSTP, SIG_IGN);
        signal(SIGTTIN, SIG_IGN);
        signal(SIGTTOU, SIG_IGN);
    }
    while (getline(&line, &len, stdin) != -1) {
        check_line(line, env, shell);
        if (shell->check == -1)
            break;
        line = NULL;
    }
    save_history(shell);
    if (shell->check != -1)
        print_exit();
    free(line);
    return shell->return_value;
}

int main(int ac, char **av UNUSED, char **env)
{
    shell_t *shell = set_global(env);
    int exit = 0;

    if (ac > 1)
        return 84;
    update_jobs(shell);
    if (isatty(0))
        print_prompt(env);
    load_history(shell);
    exit = my_sh(shell, env);
    return exit;
}
