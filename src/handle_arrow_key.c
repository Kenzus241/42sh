/*
** EPITECH PROJECT, 2026
** Handle arrow key
** File description:
** The goal is to handle the arrow from keypad
*/

#include "my.h"
#include "libsrc.h"
#include "struct.h"

line_edit_t *empty_line(line_edit_t *current)
{
    line_edit_t *head = current;
    line_edit_t *temp = 0;
    line_edit_t *list = 0;

    if (!current->previous && !current->next)
        return current;
    while (head->previous && head->ascii != -1)
        head = head->previous;
    list = head;
    head = head->next;
    while (head) {
        temp = head->next;
        free(head);
        head = temp;
    }
    list->next = NULL;
    return list;
}

line_edit_t *remove_border(line_edit_t *start, line_edit_t *end)
{
    line_edit_t *pre = start->previous;
    line_edit_t *nex = 0;
    line_edit_t *tmp = 0;

    if (!start || !end)
        return NULL;
    nex = end->next;
    pre = start->previous;
    if (pre)
        pre->next = nex;
    if (nex)
        nex->previous = pre;
    while (start != nex) {
        tmp = start->next;
        free(start);
        start = tmp;
    }
    return pre;
}

void print_line_ter(line_edit_t *head, line_edit_t *current)
{
    line_edit_t *temp = head->next;
    line_edit_t *cursor = head;

    if (!temp)
        return;
    while (temp) {
        write(STDOUT_FILENO, &temp->c, 1);
        temp = temp->next;
    }
    mini_printf("\r");
    while (cursor != current) {
        printf(CURSOR_RIGHT);
        cursor = cursor->next;
    }
    return;
}

line_edit_t *key_cancel(char c UNUSED, line_edit_t *list)
{
    while (list->next != 0)
        list = list->next;
    list = insert_char_to_list('\r', list);
    list->ascii = 3;
    return list;
}
