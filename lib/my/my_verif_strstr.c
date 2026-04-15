/*
** EPITECH PROJECT, 2025
** STRING
** File description:
** RAMENEZ LA COUPE A LA MAISON
*/

#include <stddef.h>

int static check_char(char c, char const *to_find)
{
    for (int j = 0; to_find[j] != '\0'; j++) {
        if (c == to_find[j])
            return 1;
    }
    return 0;
}

int my_verif_strstr(char *str, char const *to_find)
{
    int s = 0;

    if (!str || !to_find)
        return 1;
    for (int i = 0; str[i] != '\0'; i++) {
        s = check_char(str[i], to_find);
        if (s == 1)
            return 1;
    }
    return 0;
}
