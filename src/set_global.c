/*
** EPITECH PROJECT, 2026
** Set global
** File description:
** The goal is to set global function
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"

static int get_len_chain(env_t *list)
{
    env_t *tmp = list;
    int count = 0;

    while (tmp != NULL) {
        tmp = tmp->next;
        count++;
    }
    return count;
}

env_t *add_node(env_t *list, char *value)
{
    env_t *new_list = list;
    env_t *temp = 0;

    temp = malloc(sizeof(env_t));
    if (temp == NULL || new_list == 0)
        return list;
    while (new_list->next != NULL)
        new_list = new_list->next;
    temp->env = my_strdup(value);
    temp->next = NULL;
    new_list->next = temp;
    return list;
}

env_t *remove_node(env_t *list, int index)
{
    env_t *temp = list;
    env_t *previous = list;

    if (index == 0) {
        list = temp->next;
        free(temp->env);
        return list;
    }
    if (temp->next != NULL)
        temp = temp->next;
    for (int i = 1; i != index && temp->next != NULL; i++) {
        temp = temp->next;
        previous = previous->next;
    }
    if (temp == NULL)
        return list;
    previous->next = temp->next;
    free(temp->env);
    free(temp);
    return list;
}

env_t *set_chain_env(char **env)
{
    env_t *list = malloc(sizeof(env_t));

    if (list == NULL || env[0] == NULL)
        return NULL;
    list->env = my_strdup(env[0]);
    list->next = NULL;
    for (int i = 1; env[i] != NULL; i++) {
        list = add_node(list, env[i]);
    }
    return list;
}

char **get_chain_to_tab(env_t *list)
{
    int len = get_len_chain(list);
    char **tab_env = malloc(sizeof(char *) * (len + 1));
    env_t *temp = list;
    int count = 0;

    for (int i = 0; temp != NULL; i++) {
        tab_env[i] = my_strdup(temp->env);
        temp = temp->next;
        count++;
    }
    tab_env[count] = NULL;
    return tab_env;
}

shell_t *set_global(char **env)
{
    shell_t *shell = malloc(sizeof(shell_t));
    size_t size = 0;

    shell->env = my_tabdup(env);
    shell->check = 0;
    shell->last_path = my_getenv("OLDPWD", env);
    shell->return_value = 0;
    shell->env_lc = set_chain_env(env);
    shell->last_path = my_strdup(getcwd(NULL, size));
    shell->std_in_out[0] = dup(STDOUT_FILENO);
    shell->std_in_out[1] = dup(STDIN_FILENO);
    shell->history = NULL;
    shell->history = NULL;
    load_history(shell);
    return shell;
}
