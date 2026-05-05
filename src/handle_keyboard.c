/*
** EPITECH PROJECT, 2026
** handle keyboard
** File description:
** The goal is to handle the keyboard
*/

#include "my.h"
#include "libsrc.h"
#include "struct.h"

line_edit_t *key_backspace(char c UNUSED, line_edit_t *list)
{
    line_edit_t *pre = list->previous;
    line_edit_t *nex = list->next;

    if (list->ascii == -1)
        return list;
    pre->next = nex;
    nex->previous = pre;
    printf("\033[D");
    free(list);
    return pre;
}

line_edit_t *key_enter(char c UNUSED, line_edit_t *list)
{
    while (list->next)
        list = list->next;
    list = add_char_to_list('\n', list);
    return list;
}

line_edit_t *key_eof(char c UNUSED, line_edit_t *list)
{
    line_edit_t *nex = 0;

    if (list->ascii == -1)
        return NULL;
    nex = list->next;
    if (!nex)
        return list;
    list = key_backspace(c, nex);
    printf(CURSOR_RIGHT);
    return list;
}

line_edit_t *key_delete_side(char c, line_edit_t *list)
{
    if (list->ascii == 11) {
        while (list)
            list = key_eof(c, list);
    }
    while (list->ascii != -1)
        list = key_backspace(c, list);
    return list;
}

line_edit_t *key_start_end(char c UNUSED, line_edit_t *list)
{
    if (list->ascii == 1) {
        while (list->ascii != -1) {
            printf(CURSOR_LEFT);
            list = list->previous;
        }
        return list;
    }
    while (list) {
        printf(CURSOR_RIGHT);
        list = list->next;
    }
    return list;
}
