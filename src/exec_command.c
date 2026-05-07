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

shell_t *execute_command(shell_t *shell, char **tab)
{
    command_t tab_f[] = {
        {"cd", get_cd}, {"env", show_env}, {"setenv", set_env},
        {"unsetenv", unset_env}, {"alias", exec_alias},
        {"unalias", exec_unalias}, {"history", my_built_in_history},
        {"bg", my_bg}, {"fg", my_fg},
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
