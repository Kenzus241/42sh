/*
** EPITECH PROJECT, 2025
** is_same
** File description:
** The goal is to compare 2 element
*/

#include <stdio.h>

int is_same(void *a, void *b, int precision)
{
    if (*(int *)a == *(int *)b)
        return 1;
    if (*(char *)a == *(char *)b)
        return 1;
    return 0;
}
