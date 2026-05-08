/*
** EPITECH PROJECT, 2025
** my_getnbr
** File description:
** get number
*/

int my_getnbr(char const *str)
{
    int nb = 0;

    for (int i = 0; str[i] >= '0' && str[i] <= '9'; i++)
        nb = nb * 10 + (str[i] - '0');
    return nb;
}
