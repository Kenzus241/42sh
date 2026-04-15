/*
** EPITECH PROJECT, 2025
** mini_printf
** File description:
** The goal of this project is to Printf a argument
*/

#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "my.h"

int verify_option(const char *format, va_list list, int i, int count)
{
    char *str = malloc(sizeof(char) * my_strlen(format));

    if (format[i + 1] == 'd' || format[i + 1] == 'i') {
        count += my_put_nbr(va_arg(list, int));
        return 1;
    }
    if (format[i + 1] == 's') {
        my_putstr(va_arg(list, char *));
        return 1;
    }
    if (format[i + 1] == 'c') {
        my_putchar(va_arg(list, char));
        return 1;
    }
    if (format[i + 1] == '%') {
        my_putchar('%');
        return 1;
    }
    return 0;
}

int mini_printf(const char *format, ...)
{
    va_list list;
    int option = 0;
    int count = 0;

    va_start(list, format);
    for (int i = 0; format[i] != '\0'; i++) {
        if (format[i] == '%')
            option = verify_option(format, list, i, count);
        if (option == 1)
            i += 1;
        if (option == 0)
            my_putchar(format[i]);
        option = 0;
        count += 1;
    }
    return count;
}
