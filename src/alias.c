/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** alias
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"


alias_t *find_alias(alias_t *alias_list, char *name)
{
    alias_t *tmp = alias_list;

    while (tmp != NULL) {
        if (my_strcmp(tmp->name, name) == 0) {
            return tmp;
        }
        tmp = tmp->next;
    }
    return NULL;
}

void free_alias_list(alias_t *alias_list)
{
    alias_t *tmp = {0};

    while (alias_list != NULL) {
        tmp = alias_list;
        alias_list = alias_list->next;
        if (tmp->name)
            free(tmp->name);
        if (tmp->value)
            free(tmp->value);
        free(tmp);
    }

}

static void count_tabs_len(char **tab1, char **tab2,
    int *i, int *y)
{
    while (tab1 && tab1[*i])
        (*i)++;
    while (tab2 && tab2[*y])
        (*y)++;
}

char **merge_tabs(char **alias_tab, char **old_tab)
{
    int size_a = 0;
    int size_o = 0;
    char **new_tab = NULL;

    count_tabs_len(alias_tab, old_tab, &size_a, &size_o);
    new_tab = malloc(sizeof(char *) * (size_a + size_o + 1));
    if (!new_tab)
        return NULL;
    for (int i = 0; i < size_a; i++)
        new_tab[i] = my_strdup(alias_tab[i]);
    for (int i = 0; i < size_o; i++)
        new_tab[size_a + i] = my_strdup(old_tab[i]);
    new_tab[size_a + size_o] = NULL;
    return new_tab;
}

char **check_alias(char **tab, alias_t *alias_list)
{
    alias_t *tmp = alias_list;
    char **alias_tab = 0;
    char **new_tab = 0;

    while (tmp != NULL) {
        if (my_strcmp(tab[0], tmp->name) == 0) {
            alias_tab = my_str_to_word_array(tmp->value, " \t");
            new_tab = merge_tabs(alias_tab, &tab[1]);
            free(tab);
            free(alias_tab);
            return new_tab;
        }
        tmp = tmp->next;
    }
    return tab;
}

static void add_or_update_alias(char *name, char *value, shell_t *shell)
{
    alias_t *existing = find_alias(shell->alias_list, name);
    alias_t *new_node = {0};

    if (existing) {
        free(existing->value);
        existing->value = my_strdup(value);
    } else {
        new_node = malloc(sizeof(alias_t));
        if (!new_node)
            return;
        new_node->name = my_strdup(name);
        new_node->value = my_strdup(value);
        new_node->next = shell->alias_list;
        shell->alias_list = new_node;
    }
}

shell_t *exec_alias(char **tab, shell_t *shell)
{
    if (tab[1] == NULL) {
        for (alias_t *tmp = shell->alias_list; tmp; tmp = tmp->next) {
            mini_printf("%s\t%s\n", tmp->name, tmp->value);
        }
        return shell;
    }
    if (tab[1] && tab[2]) {
        add_or_update_alias(tab[1], tab[2], shell);
    }
    return shell;
}
