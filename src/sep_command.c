/*
** EPITECH PROJECT, 2026
** sep cm
** File description:
** The goal is to sep cm
*/

#include "struct.h"
#include "libsrc.h"
#include "my.h"

static int is_sep(char *cm)
{
    char *tab_sep[] = {";", "|", ">>", ">", "<", "<<", NULL};
    int verif = 0;

    for (int i = 0; tab_sep[i] != NULL; i++) {
        verif = my_strcmp(cm, tab_sep[i]);
        if (verif == 0)
            return 0;
    }
    return 1;
}

static char *check_part_line(char *part)
{
    char **tab = my_str_to_word_array(part, " \t");

    for (int i = 0; tab[i] != NULL; i++) {
        if (i % 2 == 0 && is_sep(tab[i]) == 0) {
            error_printf("Missing name for redirect.\n");
            return NULL;
        }
    }
    return part;
}

char **sep_command_in_tab(char *cm, char *sep)
{
    int index = 0;
    char **tab = malloc(sizeof(char *) * 3);

    for (int i = 0; cm[i] != '\0'; i++) {
        if (sep[0] == cm[i]) {
            index = i;
            break;
        }
    }
    tab[0] = dstrndup(cm, 0, index - 1);
    tab[1] = dstrndup(cm, index + 1, my_strlen(cm));
    if (!tab[0] || !tab[1])
        return 0;
    tab[0] = check_part_line(tab[0]);
    tab[1] = check_part_line(tab[1]);
    if (!tab[0] || !tab[1])
        return NULL;
    tab[2] = NULL;
    return tab;
}
