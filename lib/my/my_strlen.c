/*
** EPITECH PROJECT, 2025
** cont
** File description:
** je crois que ca compte des trucs
*/
#include <unistd.h>

int my_strlen(char const *str)
{
    int i = 0;

    if (str == NULL)
        return -1;
    while (str[i] != '\0') {
        i = i + 1;
    }
    return i;
}
