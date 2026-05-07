/*
** EPITECH PROJECT, 2026
** path
** File description:
** The goal is to felix
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"
#include <errno.h>

static int get_valid_status(void)
{
    int n = -1;

    if (errno == EACCES)
        n = 126;
    if (errno == ENOENT)
        n = 127;
    return n;
}

static int my_exec_command(char *pathcm, char **tab, shell_t *shell)
{
    pid_t pid = fork();

    if (pid == 0) {
        setpgid(0, 0);
        signal(SIGTSTP, SIG_DFL);
        signal(SIGINT, SIG_DFL);
        signal(SIGTTIN, SIG_DFL);
        signal(SIGTTOU, SIG_DFL);
        execve(pathcm, tab, shell->env);
        exit(get_valid_status());
    } else {
        setpgid(pid, pid);
        wait_foreground_process(shell, pid);
        return shell->return_value;
    }
}

static int check_last_path(int verif, char **tab, char **cm, shell_t *shell)
{
    int id = get_len_tab(tab);
    char *tmp = my_strcatdup(tab[id - 1], "/");
    char *path_cm = my_strcatdup(tmp, cm[0]);

    if (!path_cm)
        return -1;
    if (verif != 126 && verif != 127)
        return verif;
    free(tmp);
    if (access(path_cm, X_OK) == 0)
        verif = my_exec_command(path_cm, tab, shell);
    if (verif != 126 && verif != 127)
        return verif;
    if (verif == 127)
        error_printf("%s: Command not found.\n", cm[0]);
    else
        error_printf("%s: Permission denied.\n", cm[0]);
    return 1;
}

static int is_path(char **tab, shell_t *shell)
{
    char *path = 0;
    size_t size = 0;

    if (tab[0][0] == '/')
        return my_exec_command(tab[0], tab, shell);
    if (tab[0][0] == '.') {
        path = my_strcatdup(getcwd(NULL, size),
            my_nstrdup(tab[0], 1));
        return my_exec_command(path, tab, shell);
    }
    path = my_strcatdup(getcwd(NULL, size), "/");
    path = my_strcatdup(path, tab[0]);
    return my_exec_command(path, tab, shell);
}

shell_t *found_path(char **tab, shell_t *shell)
{
    char *path = my_getenv("PATH", shell->env);
    char **tab_path = my_str_to_word_array(path, ":");
    int verif = 127;

    if (!tab_path)
        return shell;
    verif = is_path(tab, shell);
    if (verif != 126 && verif != 127)
        return shell;
    for (int i = 0; tab_path[i + 1] != NULL; i++) {
        path = my_strcatdup(tab_path[i], "/");
        path = my_strcatdup(path, tab[0]);
        if (access(path, F_OK) == 0)
            verif = my_exec_command(path, tab, shell);
        if (verif != 126 && verif != 127)
            break;
        free(path);
    }
    shell->return_value = check_last_path(verif, tab_path, tab, shell);
    return shell;
}
