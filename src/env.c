/*
** EPITECH PROJECT, 2026
** env
** File description:
** The goal is to set and unset env
*/

#include "libsrc.h"
#include "my.h"
#include "struct.h"

char *my_getenv(char *search, char **env)
{
    char **temp = NULL;

    for (int i = 0; env[i] != NULL; i++) {
        temp = my_str_to_word_array(env[i], "=");
        if (my_strcmp(temp[0], search) == 0)
            return my_strdup(temp[1]);
        temp = 0;
    }
    return NULL;
}

shell_t *show_env(char **tab, shell_t *shell)
{
    env_t *env = shell->env_lc;

    if (env == NULL)
        return shell;
    if (tab[1] == NULL) {
        while (env != NULL) {
            mini_printf("%s\n", env->env);
            env = env->next;
        }
    } else {
        shell->return_value = INVALID_ARG;
        return shell;
    }
    return shell;
}

static env_t *modify_env(env_t *head, char **tab)
{
    char **tab_tmp = 0;
    env_t *temp = head;
    char *new_str = 0;

    while (temp != NULL) {
        tab_tmp = my_str_to_word_array(temp->env, "=");
        if (my_strcmp(tab_tmp[0], tab[1]) == 0) {
            new_str = my_strdup(tab_tmp[0]);
            new_str = my_strcatdup(new_str, "=");
            new_str = my_strcatdup(new_str, tab[2]);
            free(temp->env);
            temp->env = my_strdup(new_str);
            free(new_str);
        }
        temp = temp->next;
    }
    return head;
}

static int check_all_str(char *env)
{
    int verif = 0;

    for (int i = 1; env[i] != '\0'; i++) {
        if (is_digits(env[i]) == 0)
            verif++;
        if (env[i] >= 'A' && env[i] <= 'Z')
            verif++;
        if (env[i] == '_')
            verif++;
        if (env[i] >= 'a' && env[i] <= 'z')
            verif++;
        if (verif == 0) {
            error_printf("setenv: Variable"
                " name must contain alphanumeric characters.\n");
            return 1;
        }
        verif = 0;
    }
    return verif;
}

static int check_format(char *env, shell_t **shell)
{
    if (is_digits(env[0]) == 0) {
        (*shell)->return_value = 1;
        write(2, "setenv: Variable name must begin with a letter.\n", 49);
        (*shell)->return_value = 1;
        return 1;
    }
    (*shell)->return_value = check_all_str(env);
    return (*shell)->return_value;
}

shell_t *set_env(char **tab, shell_t *shell)
{
    int len = get_len_tab(tab);
    char *new_line = 0;

    shell->return_value = 0;
    if (len > 3) {
        shell->return_value = INVALID_ARG;
        return shell;
    }
    if (len == 1)
        return show_env(tab, shell);
    if (check_format(tab[1], &shell) == 1)
        return shell;
    if (my_getenv(tab[1], shell->env) == NULL) {
        new_line = my_strcatdup(tab[1], "=");
        new_line = my_strcatdup(new_line, tab[2]);
        shell->env_lc = add_node(shell->env_lc, new_line);
        return shell;
    }
    shell->env_lc = modify_env(shell->env_lc, tab);
    return shell;
}

static int get_id_env(char *search, char **env)
{
    char **temp = 0;

    for (int i = 0; env[i] != NULL; i++) {
        temp = my_str_to_word_array(env[i], "=");
        if (my_strcmp(temp[0], search) == 0)
            return i;
        temp = 0;
    }
    return -1;
}

shell_t *unset_env(char **tab, shell_t *shell)
{
    env_t *head = shell->env_lc;
    int len = get_len_tab(tab);
    int index = 0;

    if (len < 2) {
        shell->return_value = INVALID_ARG;
        return shell;
    }
    for (int i = 1; tab[i] != NULL; i++) {
        if (my_getenv(tab[i], shell->env) == NULL)
            return shell;
        index = get_id_env(tab[i], shell->env);
        if (index == -1)
            return shell;
        head = remove_node(head, index);
        shell->env = get_chain_to_tab(head);
    }
    return shell;
}
