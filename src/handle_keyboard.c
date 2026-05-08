/*
** EPITECH PROJECT, 2026
** handle keyboard
** File description:
** The goal is to handle the keyboard
*/

#include "my.h"
#include "libsrc.h"
#include "struct.h"

static line_edit_t *delete_left(line_edit_t *current)
{
    line_edit_t *pre = current->previous;
    line_edit_t *nex = current->next;

    if (current->ascii == -1)
        return current;
    pre->next = nex;
    if (nex)
        nex->previous = pre;
    free(current);
    return pre;
}

static line_edit_t *delete_right(line_edit_t *current)
{
    line_edit_t *nex = 0;
    line_edit_t *target = 0;

    if (current->ascii == -1 && !current->next)
        return current;
    target = current->next;
    if (!target)
        return current;
    nex = target->next;
    current->next = nex;
    if (nex)
        nex->previous = current;
    free(target);
    return current;
}

line_edit_t *key_backspace(char c UNUSED, line_edit_t *current)
{
    return delete_left(current);
}

line_edit_t *key_enter(char c UNUSED, line_edit_t *list)
{
    while (list->next)
        list = list->next;
    list = insert_char_to_list('\n', list);
    return list;
}

line_edit_t *key_eof(char c UNUSED, line_edit_t *list)
{
    if (list->ascii == -1 && !list->next)
        return NULL;
    return delete_right(list);
}

line_edit_t *key_delete_side(char c, line_edit_t *list)
{
    if (c == 11) {
        while (list->next) {
            list = delete_right(list);
        }
    }
    while (list->ascii != -1)
        list = delete_left(list);
    return list;
}

line_edit_t *key_start_end(char c, line_edit_t *list)
{
    if (c == 1) {
        while (list->ascii != -1)
            list = list->previous;
        return list;
    }
    while (list->next)
        list = list->next;
    return list;
}
