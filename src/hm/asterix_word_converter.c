/*
** EPITECH PROJECT, 2026
** transform the word in asterix
** File description:
** transform the word in asterix
*/

#include "libsrc.h"

char *convert_word_in_strx(hangman_t *hm)
{
    size_t len = 0;
    char *strx_word = NULL;

    if (!hm || !hm->word)
        return NULL;
    len = strlen(hm->word);
    strx_word = malloc(sizeof(char) * (len + 1));
    if (!strx_word)
        return NULL;
    for (size_t i = 0; hm->word[i]; i++)
        strx_word[i] = '*';
    strx_word[len] = '\0';
    return strx_word;
}
