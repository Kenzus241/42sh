/*
** EPITECH PROJECT, 2025
** STRING
** File description:
**  The goal is to strstr
*/

#include <stddef.h>

static int search(int i, char *str, char const *to_find)
{
    for (int j = 0; to_find[j] == str[i + j]; j++) {
        if (to_find[j + 1] == '\0') {
            return 0;
        }
        if (str[i + j] == '\0') {
            return 0;
        }
    }
    return 1;
}

char *my_strstr(char *str, char const *to_find)
{
    int s = 1;

    if (!to_find || !str)
        return str;
    for (int i = 0; str[i] != '\0'; i++) {
        if (to_find[0] == str[i]) {
            s = search(i, str, to_find);
        }
        if (s == 0) {
            return &str[i];
        }
    }
    return NULL;
}
