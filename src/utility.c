/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** utiliy
*/
#include "../include/my.h"
#include "../include/libsrc.h"
#include "../include/struct.h"

void handler(int num UNUSED)
{
    write(STDOUT_FILENO, "", 0);
}

void print_exit(void)
{
    if (isatty(0))
        mini_printf("exit\n");
}

void remove_back_slash_n(char *line)
{
    if (!line)
        return;
    if (line[strlen(line) - 1] == '\n')
        line[strlen(line) - 1] = '\0';
}
