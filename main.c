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
    if (isatty(0))
        mini_printf("$> ");
    return shell;
}

static char *clean_cm(char *command)
{
    int nb = my_strlen(command);
    char *new_cm = malloc(nb);

    return my_strncpy(new_cm, command, nb - 1);
}

int my_sh(shell_t *shell)
{
    char *line = NULL;
    size_t len = 0;
    int len_get = 0;

    while (1 != 2) {
        len_get = getline(&line, &len, stdin);
        if (len_get == -1) {
            save_history(shell);
            return shell->return_value;
        }
        if (line != NULL) {
            line = clean_cm(line);
            if (no_command(line) == 1) {
                shell->history = add_to_history(shell->history, line);
            }
            shell = token_tree_cmd(line, shell);
            shell = check_command_return(shell, line);
        }
        if (shell->check == -1) {
            mini_printf("exit\n");
            save_history(shell);
            return shell->return_value;
        }
        line = NULL;
    }
}

int main(int ac, char **av, char **env)
{
    shell_t *shell = set_global(env);
    int exit = 0;

    if (isatty(0))
        mini_printf("$> ");
    load_history(shell);
    exit = my_sh(shell);
    return exit;
}
