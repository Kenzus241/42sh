/*
** EPITECH PROJECT, 2025
** strncmp.c
** File description:
** The goal of this function is to compare string
*/

#include <stdio.h>

int my_strncmp(char const *s1, char const *s2, int n)
{
    for (int i = 0; i <= n - 1; i++) {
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
