/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** bang.c
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"
#include <stdlib.h>

static char *get_by_id(history_t *history, int id)
{
    history_t *tmp = history;

    while (tmp != NULL) {
        if (tmp->id == id)
            return tmp->command;
        tmp = tmp->next;
    }
    return NULL;
}

static char *get_by_offset(history_t *history, int offset)
{
    history_t *tmp = history;

    if (tmp == NULL)
        return NULL;
    while (tmp->next != NULL)
        tmp = tmp->next;
    for (int i = 1; i < offset && tmp != NULL; i++)
        tmp = tmp->prev;
    if (tmp != NULL)
        return tmp->command;
    return NULL;
}

static char *get_by_string(history_t *history, char *str)
{
    history_t *tmp = history;
    int len = my_strlen(str);

    if (tmp == NULL)
        return NULL;
    while (tmp->next != NULL)
        tmp = tmp->next;
    while (tmp != NULL) {
        if (my_strncmp(tmp->command, str, len) == 0)
            return tmp->command;
        tmp = tmp->prev;
    }
    return NULL;
}

static char *parse_bang(char *line, history_t *history)
{
    char *arg = line + 1;

    if (arg[0] == '!')
        return get_by_offset(history, 1);
    if (arg[0] == '-')
        return get_by_offset(history, my_getnbr(arg + 1));
    if (arg[0] >= '0' && arg[0] <= '9')
        return get_by_id(history, my_getnbr(arg));
    return get_by_string(history, arg);
}

char *handle_bang(char *line, shell_t *shell)
{
    char *last_cmd = NULL;
    char *new_line = NULL;

    if (line[0] != '!' || line[1] == '\0' || line[1] == ' ')
        return line;
    last_cmd = parse_bang(line, shell->history);
    if (last_cmd == NULL) {
        error_printf("%s: Event not found.\n", line + 1);
        free(line);
        return NULL;
    }
    mini_printf("%s\n", last_cmd);
    new_line = my_strdup(last_cmd);
    free(line);
    return new_line;
}
