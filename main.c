/*
** EPITECH PROJECT, 2026
** my_sh
** File description:
** The goal is to recreate a shell
*/

#include "include/my.h"
#include "include/libsrc.h"
#include "include/struct.h"

static void free_my_tab(char **tab)
{
    if (!tab)
        return;
    for (int i = 0; tab[i] != NULL; i++)
        free(tab[i]);
    free(tab);
}

shell_t *check_command_return(shell_t *shell, char *line, char **env)
{
    char **tab = my_str_to_word_array(line, " \t");

    if (shell->check == 1) {
        shell->check = -1;
        free_my_tab(tab);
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
    free_my_tab(tab);
    return shell;
}

static char *clean_cm(char *command)
{
    int nb = my_strlen(command);
    char *new_cm;

    if (nb <= 0)
        return NULL;
    new_cm = malloc(nb + 1);
    if (!new_cm)
        return NULL;
    my_strncpy(new_cm, command, nb - 1);
    new_cm[nb - 1] = '\0';
    return new_cm;
}

static void check_line(char *line, char **env, shell_t *shell)
{
    char *cleaned;

    if (line != NULL) {
        cleaned = clean_cm(line);
        if (!cleaned)
            return;
        if (cleaned[0] == '\0') {
            free(cleaned);
            return;
        }
        if (no_command(cleaned) == 1) {
            shell->history = add_to_history(shell->history, cleaned);
        }
        shell = token_tree_cmd(cleaned, shell);
        shell = check_command_return(shell, cleaned, env);
        free(cleaned);
    }
}

int my_sh(shell_t *shell, char **env)
{
    char *line = NULL;
    size_t len = 0;

    if (isatty(0)) {
        signal(SIGINT, handler);
    while (1 != 2) {
        len_get = getline(&line, &len, stdin);
        if (len_get == -1) {
            save_history(shell);
            print_exit();
            break;
        }
        check_line(line, env, shell);
        if (shell->check == -1)
            break;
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
