/*
** EPITECH PROJECT, 2025
** str_to_world_array
** File description:
** str_to_world_array
*/

#include "my.h"
#include <stdlib.h>

static int is_sep(char c, char const *seps)
{
    for (int i = 0; seps[i]; i++) {
        if (c == seps[i])
            return 1;
    }
    return 0;
}

static int is_alnum(char c, int *is_open, char const *seps)
{
    if (c == '(')
        *is_open = 1;
    if (c == ')')
        *is_open = 0;
    if (*is_open == 1)
        return 1;
    return (c != '\0' && c != '\n' && !is_sep(c, seps));
}

static void add_to_i(int *i, char const *str, int *is_open, char const *seps)
{
    while (str[*i] && is_alnum(str[*i], is_open, seps))
        *i += 1;
}

static int count_words(char const *str, char const *seps)
{
    int count = 0;
    int i = 0;
    int is_open = 0;

    if (!str || !seps)
        return 0;
    while (str[i]) {
        while (str[i] && !is_alnum(str[i], &is_open, seps))
            i++;
        if (str[i] && is_alnum(str[i], &is_open, seps)) {
            count++;
            add_to_i(&i, str, &is_open, seps);
        }
    }
    return count;
}

static char *my_strndup(char const *src, int n)
{
    char *dest = malloc(sizeof(char) * (n + 1));

    if (!dest)
        return NULL;
    for (int i = 0; i < n; i++)
        dest[i] = src[i];
    dest[n] = '\0';
    return dest;
}

char **my_str_to_word_array(char const *str, char const *seps)
{
    int total = count_words(str, seps);
    char **arr = malloc(sizeof(char *) * (total + 1));
    int idx = 0;
    int i = 0;
    int start;
    int is_open = 0;

    if (!arr || total == 0)
        return NULL;
    while (idx < total) {
        while (str[i] && !is_alnum(str[i], &is_open, seps))
            i++;
        start = i;
        while (str[i] && is_alnum(str[i], &is_open, seps))
            i++;
        arr[idx] = my_strndup(str + start, i - start);
        idx++;
    }
    arr[idx] = NULL;
    return arr;
}
