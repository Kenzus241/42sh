/*
** EPITECH PROJECT, 2026
** main
** File description:
** main
*/

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static bool is_delim(char c)
{
    if (c == ' ' || c == '\t' || c == '\n')
        return true;
    return false;
}

static int skip_word(char const *str, int i)
{
    bool in_sq = false;
    bool in_dq = false;

    while (str[i]) {
        if (str[i] == '\\' && !in_sq) {
            i++;
            i++;
            continue;
        }
        if (str[i] == '\'' && !in_dq)
            in_sq = !in_sq;
        if (str[i] == '\"' && !in_sq)
            in_dq = !in_dq;
        if (!in_sq && !in_dq && is_delim(str[i]))
            break;
        i++;
    }
    return i;
}

static int count_words_sh(char const *str)
{
    int count = 0;
    int i = 0;

    while (str[i]) {
        if (!is_delim(str[i])) {
            count++;
            i = skip_word(str, i);
        } else {
            i++;
        }
    }
    return count;
}

char **my_str_to_word_array_sh(char const *str)
{
    int nb_words = count_words_sh(str);
    char **res = malloc(sizeof(char *) * (nb_words + 1));
    int start = 0;
    int k = 0;
    int i = 0;

    if (!res)
        return NULL;
    while (str[i]) {
        if (is_delim(str[i])) {
            i++;
            continue;
        }
        start = i;
        i = skip_word(str, i);
        res[k] = strndup(&str[start], i - start);
        k++;
    }
    res[k] = NULL;
    return res;
}
