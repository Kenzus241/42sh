/*
** EPITECH PROJECT, 2026
** check all redirection
** File description:
** The goal is to get the stdout
*/

#include "struct.h"
#include "libsrc.h"
#include "my.h"

int is_redirection(char *c)
{
    if (my_strcmp(c, ">") == 0)
        return 10;
    if (my_strcmp(c, "<") == 0)
        return 11;
    if (my_strcmp(c, "<<") == 0)
        return 12;
    if (my_strcmp(c, ">>") == 0)
        return 12;
    if (my_strcmp(c, "|") == 0)
        return 14;
    if (my_strcmp(c, ";") == 0)
        return 15;
    return 0;
}

static int is_good_command(char **tab)
{
    for (int i = 0; tab[i] != NULL; i++) {
        if ((is_redirection(tab[i]) != 0 && is_redirection(tab[i]) != 15)
            && tab[i + 1] == NULL) {
            write(2, "Missing name for redirect.\n", 28);
            return 1;
        }
    }
    return 0;
}

static char ***fill_matrix_all(int t_len, int *list_len, char **tab)
{
    char ***all = malloc(sizeof(char **) * (t_len + 1));
    int index = 0;
    int s_index = 0;

    if (all == NULL)
        return NULL;
    all[0] = malloc(sizeof(char *) * list_len[0]);
    for (int i = 0; tab[i] != NULL; i++) {
        if (is_redirection(tab[i]) != 0) {
            all[index][s_index] = NULL;
            s_index = 0;
            index++;
            all[index] = malloc(sizeof(char *) * (list_len[index] + 1));
        } else {
            all[index][s_index] = my_strdup(tab[i]);
            s_index++;
        }
    }
    all[index + 1] = NULL;
    return all;
}

char ***get_all_command(char **tab)
{
    int len = 1;
    int verif = is_good_command(tab);
    int last_index = 0;
    int *list_index = malloc(sizeof(int) * get_len_tab(tab));

    if (verif == 1 || list_index == NULL)
        return NULL;
    list_index[0] = -1;
    for (int i = 0; tab[i] != NULL; i++) {
        if (is_redirection(tab[i]) != 0) {
            list_index[len - 1] = i - last_index;
            list_index[len] = -1;
            last_index = i;
            len++;
        }
    }
    if (list_index[0] == -1)
        list_index[0] = get_len_tab(tab);
    return fill_matrix_all(len, list_index, tab);
}

char **get_all_sep(char **tab)
{
    char **sep = 0;
    int len = 1;
    int index = 0;

    for (int i = 0; tab[i] != NULL; i++) {
        if (is_redirection(tab[i]) != 0) {
            len++;
        }
    }
    sep = malloc(len * sizeof(char *));
    if (sep == NULL)
        return NULL;
    for (int i = 0; tab[i] != NULL; i++) {
        if (is_redirection(tab[i]) != 0) {
            sep[index] = my_strdup(tab[i]);
            index++;
        }
    }
    sep[index] = NULL;
    return sep;
}
