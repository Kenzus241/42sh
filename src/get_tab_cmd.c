/*
** EPITECH PROJECT, 2026
** Get tab command
** File description:
** The goal is to have all possibilty cmd
*/

#include "struct.h"
#include "libsrc.h"
#include "my.h"
#include <stddef.h>
#include <dirent.h>

auto_comp_t *add_cmd_to_list(auto_comp_t *list, char *name, char *dir)
{
    auto_comp_t *tmp = list;
    auto_comp_t *new = malloc(sizeof(auto_comp_t));

    if (!new)
        return list;
    new->cmd = name;
    new->dir = dir;
    new->next = NULL;
    if (!list)
        return new;
    while (tmp->next != 0)
        tmp = tmp->next;
    tmp->next = new;
    return list;
}

static auto_comp_t *fill_list(char *cmd, char *dirpath)
{
    DIR *dir = opendir(dirpath);
    struct dirent *dp = 0;
    auto_comp_t *list = 0;

    if (!dir)
        return 0;
    dp = readdir(dir);
    while (dp != 0) {
        if (!strncmp(cmd, dp->d_name, strlen(cmd)))
            list = add_cmd_to_list(list, strdup(dp->d_name), strdup(dirpath));
        dp = readdir(dir);
    }
    return list;
}

auto_comp_t *add_to_chain(auto_comp_t *full_list, auto_comp_t *chain_to_add)
{
    auto_comp_t *tmp = full_list;

    if (!chain_to_add)
        return full_list;
    if (!full_list)
        return chain_to_add;
    while (tmp->next != 0)
        tmp = tmp->next;
    tmp->next = chain_to_add;
    return full_list;
}

auto_comp_t *get_tab_command(char *cmd, shell_t *shell)
{
    char **tab_path = my_str_to_word_array(my_getenv("PATH", shell->env), ":");
    auto_comp_t *full_list = 0;
    auto_comp_t *temp = 0;

    if (!tab_path)
        return 0;
    for (int i = 0; tab_path[i] != NULL; i++) {
        temp = fill_list(cmd, tab_path[i]);
        full_list = add_to_chain(full_list, temp);
    }
    return full_list;
}
