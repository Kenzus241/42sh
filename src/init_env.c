/*
** EPITECH PROJECT, 2026
** init env
** File description:
** The goal is to init env
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"

env_t *add_node(env_t *list, char *value)
{
    env_t *new_list = list;
    env_t *temp = 0;

    temp = malloc(sizeof(env_t));
    if (temp == NULL || new_list == 0)
        return list;
    while (new_list->next != NULL)
        new_list = new_list->next;
    temp->env = my_strdup(value);
    temp->next = NULL;
    new_list->next = temp;
    return list;
}

env_t *remove_node(env_t *list, int index)
{
    env_t *temp = list;
    env_t *previous = list;

    if (index == 0) {
        list = temp->next;
        free(temp->env);
        return list;
    }
    if (temp->next != NULL)
        temp = temp->next;
    for (int i = 1; i != index && temp->next != NULL; i++) {
        temp = temp->next;
        previous = previous->next;
    }
    if (temp == NULL)
        return list;
    previous->next = temp->next;
    free(temp->env);
    free(temp);
    return list;
}

env_t *set_chain_env(char **env)
{
    env_t *list = malloc(sizeof(env_t));

    if (list == NULL || env[0] == NULL)
        return NULL;
    list->env = my_strdup(env[0]);
    list->next = NULL;
    for (int i = 1; env[i] != NULL; i++) {
        list = add_node(list, env[i]);
    }
    return list;
}
