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

line_edit_t *insert_char_to_list(char c, line_edit_t *list)
{
    line_edit_t *new_node = malloc(sizeof(line_edit_t));
    line_edit_t *nex = list->next;

    if (!new_node)
        return list;
    new_node->c = (unsigned char)c;
    new_node->next = nex;
    if (nex)
        nex->previous = new_node;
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

static char *construct_line(line_edit_t *head, line_edit_t *list)
{
    line_edit_t *tmp = head->next;
    char *line = 0;
    int i = 0;

    if (!head || !list)
        return NULL;
    line = malloc(get_len_chain(head) + 1);
    if (!line)
        return NULL;
    while (tmp) {
        line[i] = tmp->c;
        tmp = tmp->next;
        i++;
    }
    line[i] = '\0';
    return line;
}

static void print_current_dir(void)
{
    DIR *dir = opendir(".");
    struct dirent *d = 0;

    if (!dir)
        return;
    d = readdir(dir);
    while (d) {
        mini_printf("%s\n", d->d_name);
        d = readdir(dir);
    }
    closedir(dir);
}

static line_edit_t *transform_word(line_edit_t *current, char *word)
{
    line_edit_t *start = current;
    line_edit_t *end = current;

    while (start->previous && start->ascii != -1) {
        if (start->ascii == ' ')
            break;
        start = start->previous;
    }
    while (end->next) {
        if (end->ascii == ' ')
            break;
        end = end->next;
    }
    current = remove_border(start, end);
    for (int i = 0; word[i] != '\0'; i++)
        current = insert_char_to_list(word[i], current);
    return current;
}

line_edit_t *key_tabluation(line_edit_t *list, shell_t *shell,
    line_edit_t *current)
{
    char *line = 0;

    if (!list)
        return 0;
    if (current->ascii == -1 && !current->next) {
        print_current_dir();
        return current;
    }
    line = construct_line(list, current);
    shell = auto_comp(line, shell);
    if (shell->auto_comp != 0) {
        current = transform_word(current, shell->auto_comp);
        for (int i = 0; shell->auto_comp[i] != '\0'; i++)
            current = insert_char_to_list(shell->auto_comp[i], current);
    }
    free(line);
    return current;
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
    if (c >= 32 && c != 127)
        list = insert_char_to_list(c, list);
    else
        list = handle_special_char(c, head, list, *shell);
    (*shell)->line = list;
    return construct_line(head, list);
}
