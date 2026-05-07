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

static void my_errorstr(char *str)
{
    write(2, str, my_strlen(str));
}

static void my_errorchar(char c)
{
    write(2, &c, 1);
}

static int my_errornbr(int nb)
{
    int r = nb;
    int n = 1000000000;

    if (nb == 0) {
        my_errorchar('0');
        return 0;
    }
    while (nb / n == 0)
        n /= 10;
    while (n >= 1) {
        r = r / n;
        nb = nb % n;
        n = n / 10;
        my_errorchar(r + 48);
        r = nb;
    }
    return 0;
}

int verify_option_err(const char *format, va_list list, int i)
{
    if (format[i + 1] == 'd' || format[i + 1] == 'i') {
        my_errornbr(va_arg(list, int));
        return 1;
    }
    if (format[i + 1] == 's') {
        my_errorstr(va_arg(list, char *));
        return 1;
    }
    if (format[i + 1] == 'c') {
        my_errorchar((char) va_arg(list, int));
        return 1;
    }
    if (format[i + 1] == '%') {
        my_errorchar('%');
        return 1;
    }
    return 0;
}

int error_printf(const char *format, ...)
{
    va_list list;
    int option = 0;
    int count = 0;

    va_start(list, format);
    for (int i = 0; format[i] != '\0'; i++) {
        if (format[i] == '%')
            option = verify_option_err(format, list, i);
        if (option == 1)
            i += 1;
        if (option == 0)
            my_putchar(format[i]);
        option = 0;
        count += 1;
    }
    return count;
}
