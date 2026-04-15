/*
** EPITECH PROJECT, 2026
** is alphanum
** File description:
** The goal is to know if is alpha or num
*/

int is_alphanum(char c)
{
    if (c <= '9' && c >= '0')
        return 1;
    if (c >= 'a' && c <= 'z')
        return 1;
    if (c >= 'A' && c <= 'Z')
        return 1;
    return 0;
}
