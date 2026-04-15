/*
** EPITECH PROJECT, 2025
** Copy
** File description:
** KAARIS SEVRAN
*/

#include <stdio.h>

char *my_strcpy(char *dest, char const *src)
{
    int j = 0;

    for (int i = 0; src[i] != '\0'; i++) {
        dest[i] = src[i];
        j = i;
    }
    j++;
    dest[j] = '\0';
    return dest;
}

char *my_strncpy(char *dest, char const *src, int len)
{
    int n = 0;

    for (int i = 0; i != len; i++) {
        dest[i] = src[i];
        n = i;
    }
    n++;
    dest[n] = '\0';
    return dest;
}
