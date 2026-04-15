/*
** EPITECH PROJECT, 2025
** is digits
** File description:
** The goal is to verify digits
*/

int is_digits(char c)
{
    if (c >= '0' && c <= '9')
        return 0;
    return 1;
}
