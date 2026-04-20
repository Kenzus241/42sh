/*
** EPITECH PROJECT, 2026
** main
** File description:
** main
*/

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static int count_words_sh(char *str)
{
    int count = 0;
    bool in_quotes = false;
    int i = 0;

    while (str[i]) {
        if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n') {
            count++;
            while (str[i] && (in_quotes ||
                    (str[i] != ' ' && str[i] != '\t' && str[i] != '\n'))) {
                if (str[i] == '\'')
                    in_quotes = !in_quotes;
                i++;
            }
        } else {
            i++;
        }
    }
    return count;
}

char **my_str_to_word_array_sh(char *str)
{
    int nb_words = count_words_sh(str);
    char **res = malloc(sizeof(char *) * (nb_words + 1));
    bool in_quotes = false;
    int i = 0;
    int k = 0;
    int start;

    while (str[i]) {
        if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n') {
            start = i;
            while (str[i] && (in_quotes || (str[i] != ' ' && str[i] != '\t' && str[i] != '\n'))) {
                if (str[i] == '\'')
                    in_quotes = !in_quotes;
                i++;
            }
            res[k] = strndup(&str[start], i - start);
            k++;
        } else {
            i++;
        }
    }
    res[k] = NULL;
    return res;
}
