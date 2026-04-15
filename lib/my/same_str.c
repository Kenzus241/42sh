/*
** EPITECH PROJECT, 2025
** same str
** File description:
** ha
*/

#include "my.h"

int is_same_str(char *str1, char *str2)
{
    int len = my_strlen(str1);
    int len_b = my_strlen(str2);

    if (len != len_b)
        return 1;
    for (int i = 0; i < len; i++) {
        if (str1[i] - str2[i] != 0)
            return 1;
    }
    return 0;
}
