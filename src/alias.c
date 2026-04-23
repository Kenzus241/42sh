/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** alias
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"


char **merge_tabs(char **alias_tab, char **old_tab)
{
    int size_a = 0;
    int size_o = 0;
    char **new_tab = NULL;

    count_tab_len(alias_tab, old_tab, size_a, size_o);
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
            alias_tab = my_str_to_word_array(tmp->value, "\t");
            new_tab = merge_tabs(alias_tab, &tab[1]);
            free(tab);
            return new_tab;
        }
        tmp = tmp->next;
    }
    return tab;
}

int exec_alias(void)
{
    return 0;
}
