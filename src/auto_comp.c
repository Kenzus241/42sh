/*
** EPITECH PROJECT, 2026
** auto complation
** File description:
** The goal is to reproduce the auto complation
*/

#include "struct.h"
#include "libsrc.h"
#include "my.h"
#include <stddef.h>
#include <dirent.h>

static auto_comp_t *merge_all_type(auto_comp_t *begin, auto_comp_t *fast)
{
    auto_comp_t void_node;
    auto_comp_t *new_list = &void_node;

    void_node.next = NULL;
    while (begin != NULL && fast != NULL) {
        if (my_strcmp(begin->cmd, fast->cmd) < 0) {
            new_list->next = begin;
            begin = begin->next;
        } else {
            new_list->next = fast;
            fast = fast->next;
        }
        new_list = new_list->next;
    }
    if (begin == NULL)
        new_list->next = fast;
    else
        new_list->next = begin;
    return void_node.next;
}

void merge_sort_type(auto_comp_t **list)
{
    auto_comp_t *slow = *list;
    auto_comp_t *fast = *list;

    if (slow->next == NULL)
        return;
    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL && fast->next != NULL) {
            fast = fast->next;
            slow = slow->next;
        }
    }
    fast = slow->next;
    slow->next = NULL;
    merge_sort_type(list);
    merge_sort_type(&fast);
    *list = merge_all_type(*list, fast);
}

static auto_comp_t *remove_double(auto_comp_t *current)
{
    auto_comp_t *del = current->next;

    current->next = del->next;
    free(del->cmd);
    free(del->dir);
    free(del);
    return current;
}

static auto_comp_t *clean_cmd_list(auto_comp_t *list)
{
    auto_comp_t *tmp = list;
    char *actual = 0;
    char *next = 0;

    if (!tmp)
        return list;
    while (tmp->next != 0) {
        actual = strdup(tmp->cmd);
        next = strdup(tmp->next->cmd);
        if (!my_strcmp(actual, next))
            tmp = remove_double(tmp);
        else {
            free(actual);
            free(next);
            tmp = tmp->next;
        }
    }
    return list;
}

static char *get_final_cm(char *line)
{
    char **tab = my_str_to_word_array(line, " \t");
    int index = 0;
    char *final_cm = 0;

    if (!tab)
        return 0;
    while (tab[index] != 0) {
        if (!tab[index + 1])
            break;
    }
    final_cm = my_strdup(tab[index]);
    return final_cm;
}

auto_comp_t *get_all_file(char *cmd)
{
    char *dir_path = 0;
    DIR *d = 0;
    struct dirent *dr = 0;
    auto_comp_t *c_list = 0;

    if (!cmd)
        dir_path = getcwd(NULL, 0);
    else
        dir_path = strdup(cmd);
    d = opendir(dir_path);
    if (!d)
        return 0;
    dr = readdir(d);
    while (dr != 0) {
        c_list = add_cmd_to_list(c_list, dr->d_name, dir_path);
        dr = readdir(d);
    }
    return c_list;
}

shell_t *auto_comp(char *line, shell_t *shell)
{
    char *final_cm = get_final_cm(line);
    char **tab = my_str_to_word_array(line, " \t");
    auto_comp_t *cm_tab = 0;
    auto_comp_t *file_tab = 0;

    if (!my_strcmp(final_cm, tab[0]))
        cm_tab = get_tab_command(final_cm, shell);
    file_tab = get_all_file(final_cm);
    file_tab = add_to_chain(file_tab, cm_tab);
    merge_sort_type(&file_tab);
    file_tab = clean_cmd_list(file_tab);
    if (file_tab->next != NULL) {
        while (file_tab != 0) {
            shell->auto_comp = 0;
            mini_printf("%s\n", file_tab->cmd);
            file_tab = file_tab->next;
        }
    } else
        shell->auto_comp = strdup(file_tab->cmd);
    return shell;
}
