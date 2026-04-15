/*
** EPITECH PROJECT, 2026
** get cd
** File description:
** The goal is to get cd
*/

#include "libsrc.h"
#include "my.h"

static shell_t *check_arg(char **tab, shell_t *shell, size_t size)
{
    int verif = 0;
    int fd = open(tab[1], O_RDONLY);

    if (get_len_tab(tab) > 2) {
        shell->return_value = ERROR;
        write(2, "cd: Too many arguments.\n", 24);
        return shell;
    }
    shell->last_path = getcwd(NULL, size);
    verif = chdir(tab[1]);
    if (verif == -1) {
        if (fd != -1)
            error_printf("%s: Not a directory.\n", tab[1]);
        else
            error_printf("%s: No such file or directory.\n", tab[1]);
        shell->return_value = ERROR;
        return shell;
    }
    return shell;
}

shell_t *get_cd(char **tab, shell_t *shell)
{
    size_t size = 0;
    char *current_usr = my_getenv("HOME", shell->env);

    if (!tab[1]) {
        shell->last_path = getcwd(NULL, size);
        shell->return_value = chdir(current_usr);
        return shell;
    }
    if (my_strcmp(tab[1], "-") == 0) {
        mini_printf("%s\n", shell->last_path);
        shell->return_value = chdir(shell->last_path);
        return shell;
    }
    if (tab[1][0] == '~') {
        shell->last_path = getcwd(NULL, size);
        shell->return_value = chdir(current_usr);
        tab[1] = dstrndup(tab[1], 2, my_strlen(tab[1]));
        return get_cd(tab, shell);
    }
    return check_arg(tab, shell, 0);
}
