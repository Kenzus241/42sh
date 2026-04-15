/*
** EPITECH PROJECT, 2025
** STRING
** File description:
** RAMENEZ LA COUPE A LA MAISON
*/

#include <stddef.h>

int my_verif_strchar(char *str, char to_find)
{
    if (to_find == '\0') {
        return 1;
    }
    for (int i = 0; str[i] != '\0'; i++) {
        if (to_find == str[i])
            return 1;
    }
    return 0;
}
