/*
** EPITECH PROJECT, 2025
** my_put_nbr
** File description:
** Put nombre
*/

#include <unistd.h>
#include <stdio.h>

void static my_putchar(char c)
{
    write(1, &c, 1);
}

int my_put_nbr(int nb)
{
    int r = nb;
    int n = 1000000000;

    if (nb == 0) {
        my_putchar('0');
        return 0;
    }
    for (int i = 0; nb / n == 0; i++) {
        n /= 10;
    }
    while (n >= 1) {
        r = r / n;
        nb = nb % n;
        n = n / 10;
        my_putchar(r + 48);
        r = nb;
    }
    return 0;
}
