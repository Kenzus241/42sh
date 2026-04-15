/*
** EPITECH PROJECT, 2025
** width
** File description:
** the goal of this file is to manage the width
*/

#include "my.h"

int get_nbr(char *num)
{
    int n = 0;
    int power = 1;
    int len = my_strlen(num);

    for (int i = 0; i < len; i++) {
        if (num[i] > 58 && num[i] < 47)
            return -1;
    }
    for (int i = len - 1; 0 <= i; i--) {
        n += power * (num[i] - 48);
        power *= 10;
    }
    return n;
}
