/*
** EPITECH PROJECT, 2025
** my_putchar
** File description:
** Pour le putchar
*/

#include <unistd.h>

void my_putchar(char c)
{
    write(1, &c, 1);
}
