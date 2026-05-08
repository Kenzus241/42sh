/*
** EPITECH PROJECT, 2026
** Set global
** File description:
** The goal is to set global function
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"

static int get_len_chain(env_t *list)
{
    env_t *tmp = list;
    int count = 0;

    while (tmp != NULL) {
        tmp = tmp->next;
        count++;
    }
    return count;
}

char **get_chain_to_tab(env_t *list)
{
    int len = get_len_chain(list);
    char **tab_env = malloc(sizeof(char *) * (len + 1));
    env_t *temp = list;
    int count = 0;

    for (int i = 0; temp != NULL; i++) {
        tab_env[i] = my_strdup(temp->env);
        temp = temp->next;
        count++;
    }
    tab_env[count] = NULL;
    return tab_env;
}

static line_edit_t *init_line(void)
{
    line_edit_t *line = malloc(sizeof(line_edit_t));

    line->ascii = -1;
    line->c = '\0';
    line->next = NULL;
    line->previous = NULL;
    return line;
}

shell_t *set_global(char **env)
{
    shell_t *shell = malloc(sizeof(shell_t));

    shell->env = my_tabdup(env);
    shell->check = 0;
    shell->last_path = my_getenv("OLDPWD", env);
    shell->return_value = 0;
    shell->env_lc = set_chain_env(env);
    shell->last_path = my_strdup(getcwd(NULL, 0));
    shell->std_in_out[0] = dup(STDOUT_FILENO);
    shell->std_in_out[1] = dup(STDIN_FILENO);
    shell->line = init_line();
    shell->save = malloc(sizeof(struct termios));
    shell->terminal = malloc(sizeof(struct termios));
    tcgetattr(STDIN_FILENO, shell->save);
    *shell->terminal = *shell->save;
    shell->history = NULL;
    return shell;
}
