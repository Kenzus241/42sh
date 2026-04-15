/*
** EPITECH PROJECT, 2026
** tab cpy
** File description:
** The goal is to cpy a tab
*/

#include "my.h"
#include <stdlib.h>
#include <stddef.h>

char **my_tabdup(char **src)
{
    char **tab = malloc(sizeof(char *) * (get_len_tab(src) + 1));
    int n = 0;

    if (tab == NULL)
        return NULL;
    for (int i = 0; src[i] != NULL; i++) {
        tab[i] = my_strdup(src[i]);
        n = i;
    }
    n++;
    tab[n] = NULL;
    return tab;
}
