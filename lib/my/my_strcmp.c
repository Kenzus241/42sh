/*
** EPITECH PROJECT, 2025
** String comp
** File description:
** The goal of this project is to compare 2 string
*/

#include <stdio.h>

int static my_strlen(char const *str)
{
    int i = 0;

    if (str == NULL)
        return -1;
    while (str[i] != '\0') {
        i = i + 1;
    }
    return i;
}

int condition(int n, char const *s1, char const *s2)
{
    for (int i = 0; i <= n; i++) {
        if (s2[i] == '\0') {
            return s1[i] - s2[i];
        }
        if (s1[i] == '\0') {
            return s1[i] - s2[i];
        }
        if (s1[i] > s2[i]) {
            return s1[i] - s2[i];
        }
        if (s2[i] > s1[i]) {
            return s1[i] - s2[i];
        }
    }
    return 0;
}

int my_strcmp(char const *s1, char const *s2)
{
    int i = my_strlen(s1);
    int j = my_strlen(s2);
    int n;

    if (i == -1 || j == -1)
        return -1;
    if (i > j) {
        n = i;
    } else {
        n = j;
    }
    n = condition(n, s1, s2);
    return n;
}
