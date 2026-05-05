/*
** EPITECH PROJECT, 2026
** Handle arrow key
** File description:
** The goal is to handle the arrow from keypad
*/

#include "my.h"
#include "libsrc.h"
#include "struct.h"

static line_edit_t *change_char(char c, line_edit_t *list)
{
    line_edit_t *nex = list->next;

    nex->c = c;
    nex->ascii = (unsigned char)c;
    return list;
}

line_edit_t *key_cancel(char c UNUSED, line_edit_t *list)
{
    list = change_char('^', list);
    list->next = change_char('C', list->next);
    while (list->next != 0)
        list = list->next;
    list = key_enter('\n', list);
    list->ascii = CANCEL_CMD;
    return list;
}

