/*
** EPITECH PROJECT, 2026
** execute command
** File description:
** The goal is to exec command
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"

static int update_quote_state(char c, bool *in_sq, bool *in_dq)
{
    if (c == '\'' && !(*in_dq)) {
        *in_sq = !(*in_sq);
        return 1;
    }
    if (c == '\"' && !(*in_sq)) {
        *in_dq = !(*in_dq);
        return 1;
    }
    return 0;
}

static void assign_new_values(int *i, int *j, char *str)
{
    (*i)++;
    str[(*j)] = str[(*i)];
    (*j)++;
    (*i)++;
}

static void remove_argument(char *str)
{
    int i = 0;
    int j = 0;
    bool in_sq = false;
    bool in_dq = false;

    while (str[i]) {
        if (str[i] == '\\' && !in_sq && str[i + 1] != '\0') {
            assign_new_values(&i, &j, str);
            continue;
        }
        if (update_quote_state(str[i], &in_sq, &in_dq)) {
            i++;
            continue;
        }
        str[j] = str[i];
        j++;
        i++;
    }
    str[j] = '\0';
}

static char *get_var_name(char *str)
{
    int i = 0;
    char *name = NULL;

    while (str[i] && ((str[i] >= 'A' && str[i] <= 'Z') ||
            (str[i] >= 'a' && str[i] <= 'z') ||
            (str[i] >= '0' && str[i] <= '9')))
        i++;
    name = malloc(sizeof(char) * (i + 1));
    if (!name)
        return NULL;
    for (int j = 0; j < i; j++)
        name[j] = str[j];
    name[i] = '\0';
    return name;
}

static char *get_var_if_allowed(char *arg, int i, bool in_sq, shell_t *shell)
{
    char *name = NULL;
    char *val = NULL;

    if (arg[i] == '$' && !in_sq && arg[i + 1] != '\0') {
        name = get_var_name(&arg[i + 1]);
        val = get_env_value(shell->env, name);
        free(name);
        return val;
    }
    return NULL;
}

static char *handle_variables(char *arg, shell_t *shell)
{
    bool in_sq = false;
    bool in_dq = false;
    char *val = NULL;

    for (int i = 0; arg[i]; i++) {
        if (arg[i] == '\'' && !in_dq)
            in_sq = !in_sq;
        if (arg[i] == '\"' && !in_sq)
            in_dq = !in_dq;
        val = get_var_if_allowed(arg, i, in_sq, shell);
        if (val) {
            free(arg);
            return my_strdup(val);
        }
    }
    return arg;
}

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
        {"hangman", exec_hangman},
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
    for (int i = 0; tab[i]; i++) {
        tab[i] = handle_variables(tab[i], shell);
        remove_argument(tab[i]);
    }
    tab = check_alias(tab, shell->alias_list);
    shell = execute_command(shell, tab);
    shell->env = get_chain_to_tab(shell->env_lc);
    return shell;
}
