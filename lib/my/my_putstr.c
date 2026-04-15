/*
** EPITECH PROJECT, 2025
** my_putstr
** File description:
** PAS POSSIBLE
*/

#include <unistd.h>

void static my_putchar_put(char c)
{
    write(1, &c, 1);
}

int my_putstr(char const *str)
{
    int i = 0;

    while (str[i] != '\0') {
        my_putchar_put(str[i]);
        i++;
    }
    return 0;
}
