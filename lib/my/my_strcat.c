/*
** EPITECH PROJECT, 2025
** strcat
** File description:
** The goal of this file is to concatenat file
*/

#include "my.h"
#include <stdlib.h>
#include <stdio.h>

char *my_strcat(char *dest, char const *src)
{
    int nb = my_strlen(dest);

    for (int i = 0; src[i] != '\0'; i++)
        dest[nb + i] = src[i];
    return dest;
}

char *my_strcatdup(char *stra, char const *strb)
{
    int lenb = my_strlen(strb);
    int lena = my_strlen(stra);
    char *str = NULL;
    int nb = 0;

    if (lena == -1)
        return strb;
    if (lenb == -1)
        return stra;
    str = malloc(lena + lenb + 1);
    for (int i = 0; i < lena; i++) {
        str[i] = stra[i];
        nb++;
    }
    for (int j = 0; j < lenb; j++) {
        str[nb] = strb[j];
        nb++;
    }
    str[nb] = '\0';
    return str;
}
