/*
** EPITECH PROJECT, 2026
** get clip board
** File description:
** The goal is to get the key
*/

#include "my.h"
#include "libsrc.h"
#include "struct.h"
#include <stddef.h>
#include <dirent.h>

line_edit_t *add_char_to_list(char c, line_edit_t *list)
{
    line_edit_t *new_node = malloc(sizeof(line_edit_t));
    line_edit_t *tmp = list;
    line_edit_t *nex = list->next;

    if (!new_node)
        return list;
    new_node->c = c;
    new_node->c = (unsigned char)c;
    new_node->next = nex;
    list->next = new_node;
    new_node->previous = list;
    return new_node;
}

int get_len_chain(line_edit_t *list)
{
    line_edit_t *temp = list;
    int len = 0;

    while (temp) {
        temp = temp->next;
        len++;
    }
    return len;
}

static char *construct_line(line_edit_t *head)
{
    line_edit_t *tmp = 0;
    char *line = 0;

    if (!head)
        return NULL;
    tmp = head->next;
    line = malloc(get_len_chain(tmp));
    for (int i = 0; tmp; i++) {
        line[i] = tmp->c;
        tmp = tmp->next;
    }
    return line;
}

static void print_current_dir(void)
{
    DIR *dir = opendir(CURRENT_DIR);
    struct dirent *d = 0;

    if (!dir)
        return;
    d = readdir(dir);
    while (d) {
        printf("%s\n", d->d_name);
        d = readdir(dir);
    }
    closedir(dir);
}

static line_edit_t *transform_word(line_edit_t *list, char *word)
{
    line_edit_t *rm = list;

    while (list->previous != NULL) {
        if (list->c == ' ')
            break;
        list = list->previous;
        free(rm);
        rm = list;
    }
    list->next = NULL;
    for (int i = 0; word[i]; i++)
        list = add_char_to_list(word[i], list);
    return list;
}

line_edit_t *key_tabluation(line_edit_t *list, shell_t *shell, line_edit_t *current)
{
    char *line = 0;

    if (list->ascii == -1)
        print_current_dir();
    line = construct_line(list);
    shell = auto_comp(line, shell);
    if (shell->auto_comp != 0) {
        for (int i = 0; shell->auto_comp[i] != '\0'; i++)
            current = add_char_to_list(shell->auto_comp[i], current);
    }
    free(line);
}

static line_edit_t *handle_special_char(char c, line_edit_t *list,
    line_edit_t *current_node, shell_t *shell)
{
    const keyboard_t tab[] = {{10, key_enter}, {8, key_backspace}, {4, key_eof},
        {3, key_cancel}, {1, key_start_end}, {5, key_start_end},
        {21, key_delete_side}, {127, key_backspace},
        {11, key_delete_side}, {0, 0}};

    for (int i = 0; tab[i].exec_keys != NULL; i++) {
        if (c == tab[i].ascii_code)
            return tab[i].exec_keys(c, current_node);
    }
    if (c == 9)
        key_tabluation(list, shell, current_node);
    return list;
}

char *get_line_from_list(char c, shell_t **shell)
{
    line_edit_t *list = (*shell)->line;
    line_edit_t *head = list;

    while (head->previous != NULL)
        head = head->previous;
    if (c >= 32)
        list = add_char_to_list(c, list);
    else
        list = handle_special_char(c, list, shell, head);
    (*shell)->line = list;
    return construct_line(list);
}
