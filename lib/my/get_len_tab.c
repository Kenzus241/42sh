/*
** EPITECH PROJECT, 2026
** get len tab
** File description:
** The goal is to get the len of a tab
*/

#include <stddef.h>

int get_len_tab(char **tab)
{
    int counteur = 0;

    if (!tab)
        return 0;
    for (int i = 0; tab[i] != NULL; i++)
        counteur++;
    return counteur;
}
