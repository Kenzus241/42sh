/*
** EPITECH PROJECT, 2026
** print line
** File description:
** The goal is to print line in terminal
*/

#include "my.h"
#include "libsrc.h"
#include "struct.h"

void print_line(line_edit_t *head, line_edit_t *current)
{
    line_edit_t *temp = head->next;
    line_edit_t *cursor = head;

    if (!temp)
        return;
    while (temp) {
        write(STDOUT_FILENO, &temp->c, 1);
        temp = temp->next;
    }
    printf("\r");
    while (cursor != current) {
        printf(CURSOR_RIGHT);
        cursor = cursor->next;
    }
    return;
}

