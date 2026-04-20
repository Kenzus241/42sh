/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** new_prompt
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"

char *get_env_value(char **env, char *arg)
{
    int len_arg = my_strlen(arg);

    if (!env || !arg)
        return NULL;
    for (int i = 0; env[i] != NULL; i++) {
        if (my_strncmp(env[i], arg, len_arg) == 0 &&
            env[i][len_arg] == '=') {
            return &env[i][len_arg + 1];
        }
    }
    return NULL;
}

char *get_current_path(char **env_copy)
{
    char cwd[1024];
    char *relative_path = NULL;
    char *home = NULL;

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        home = get_env_value(env_copy, "HOME");
        if (home != NULL && my_strstr(cwd, home) == cwd) {
            relative_path = my_strdup(cwd + my_strlen(home));
        } else {
            relative_path = my_strdup(cwd);
        }
    }
    return relative_path;
}

void print_prompt(char **env_copy)
{
    char *path = get_current_path(env_copy);
    char *user = get_env_value(env_copy, "USER");

    if (!path)
        return;
    if (!user)
        user = "guest";
    mini_printf(BLUE "┌──(" GRN BOLD "%s" RESET BLUE ")─["
        CYAN "~%s" BLUE "]\n" RESET, user, path);
    mini_printf(BLUE "└─" GRN "▶ " RESET);
}
