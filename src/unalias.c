/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** unalias
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"

static void free_alias_node(alias_t *alias)
{
    free(alias->name);
    free(alias->value);
    free(alias);
}

static void remove_first_alias(char *name, shell_t *shell)
{
    alias_t *prev = NULL;
    alias_t *tmp = shell->alias_list;

    while (tmp != NULL && my_strcmp(tmp->name, name) != 0) {
        prev = tmp;
        tmp = tmp->next;
    }
    if (tmp == NULL)
        return;
    if (prev != NULL)
        prev->next = tmp->next;
    else
        shell->alias_list = tmp->next;
    free_alias_node(tmp);
}

shell_t *exec_unalias(char **tab, shell_t *shell)
{
    for (int i = 1; tab[i] != NULL; i++)
        remove_first_alias(tab[i], shell);
    return shell;
}
