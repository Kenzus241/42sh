/*
** EPITECH PROJECT, 2026
** double strncpy
** File description:
** The goal is to cpy a buffer for n to k
*/

#include "my.h"
#include <stdlib.h>

char *dstrndup(char *src, int start, int end)
{
    int len = my_strlen(src);
    int n = 0;
    char *dest = 0;

    if (start > end || len < end)
        return NULL;
    dest = malloc(len + 1 - (start + (len - (end + 1))));
    if (dest == 0)
        return 0;
    for (int i = start; i != end; i++) {
        dest[n] = src[i];
        n++;
    }
    dest[n] = '\0';
    return dest;
}

char *my_nstrdup(char *src, int n)
{
    int len = my_strlen(src);
    int index = 0;
    char *dest = 0;

    if (n < 0 || n >= len || len < 2)
        return src;
    dest = malloc(len - 1);
    if (!dest)
        return src;
    for (int i = n; src[i] != '\0'; i++) {
        dest[index] = src[i];
        index++;
    }
    return dest;
}
