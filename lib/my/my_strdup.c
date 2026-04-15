/*
** EPITECH PROJECT, 2025
** my_strdup
** File description:
** my_strdup
*/

#include <stdio.h>
#include <stdlib.h>
#include "my.h"

char *my_strdup(char const *src)
{
    int n = my_strlen(src);
    char *str;

    if (n == -1) {
        str = malloc(1);
        return str;
    }
    str = malloc(n + 1);
    if (str == NULL)
        return NULL;
    my_strcpy(str, src);
    return str;
}
