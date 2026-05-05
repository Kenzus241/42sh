/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** new_prompt
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"

char *get_current_path(char **env_copy)
{
    char *cwd = getcwd(NULL, 0);
    char *relative_path = NULL;
    char *home = my_getenv("HOME", env_copy);

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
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
    char *user = my_getenv("USER", env_copy);

    if (!path)
        return;
    if (!user)
        user = "guest";
    mini_printf(BLUE "┌──(" GRN BOLD "%s" RESET BLUE ")─["
        CYAN "~%s" BLUE "]\n" RESET, user, path);
    mini_printf(BLUE "└─" GRN "▶ " RESET);
}
