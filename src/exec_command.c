/*
** EPITECH PROJECT, 2026
** execute command
** File description:
** The goal is to exec command
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"

int no_command(char *command)
{
    int v = 0;

    for (int i = 0; command[i] != '\0'; i++) {
        if (command[i] == ' ')
            v++;
        if (command[i] == '\n')
            v++;
        if (command[i] == '\t')
            v++;
        if (v == 0)
            return 1;
        v = 0;
    }
    return 0;
}

static int check_command(char *cm)
{
    if (my_strcmp(cm, "exit") == 0)
        return 1;
    if (no_command(cm) == 0)
        return 2;
    return 0;
}

static hangman_t *init_hangman_struct(void)
{
    hangman_t *hm = malloc(sizeof(hangman_t));

    if (!hm)
        return NULL;
    hm->tries = 10;
    return hm;
}

static int validate_hangman_args(char **tab, shell_t *shell)
{
    int ac = get_len_tab(tab);

    if (ac < 2) {
        write(2, "hangman: missing file operand\n", 30);
        shell->return_value = 84;
        return 84;
    }
    return ac;
}

static int run_hangman_game(hangman_t *hm, char **av)
{
    hm->filepath = av[1];
    hm->word = hm->file_content[(random() % 3) - 1];
    return launch_hangman(hm);
}

shell_t *exec_hangman(char **tab, shell_t *shell)
{
    hangman_t *hm = init_hangman_struct();
    int ac = 0;

    if (!hm) {
        shell->return_value = 84;
        return shell;
    }
    ac = validate_hangman_args(tab, shell);
    if (ac == 84) {
        free(hm);
        return shell;
    }
    if (handle_error(ac, tab, hm) == 84) {
        shell->return_value = 84;
        free_all(hm);
        return shell;
    }
    shell->return_value = run_hangman_game(hm, tab);
    free_all(hm);
    return shell;
}

shell_t *execute_command(shell_t *shell, char **tab)
{
    command_t tab_f[] = {
        {"cd", get_cd}, {"env", show_env}, {"setenv", set_env},
        {"unsetenv", unset_env}, {"alias", exec_alias},
        {"unalias", exec_unalias}, {"history", my_built_in_history},
        {"hangman", exec_hangman},
        {NULL, NULL}};

    for (int i = 0; tab_f[i].cmd != NULL; i++) {
        if (my_strcmp(tab_f[i].cmd, tab[0]) == 0)
            return tab_f[i].exec_cmd(tab, shell);
    }
    return found_path(tab, shell);
}

shell_t *parc_command(char *cm, shell_t *shell)
{
    char **tab = 0;

    shell->check = check_command(cm);
    shell->return_value = 0;
    if (shell->check != 0)
        return shell;
    tab = my_str_to_word_array_sh(cm);
    if (!tab)
        return shell;
    tab = check_alias(tab, shell->alias_list);
    shell = execute_command(shell, tab);
    shell->env = get_chain_to_tab(shell->env_lc);
    return shell;
}
