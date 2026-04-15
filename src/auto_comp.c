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

static int len_tab_cmd(char *cmd, char *dirpath, shell_t *shell)
{
    char *tmp_path = 0;

    
    if (strncmp(cmd, ))
}

static char **get_tab_command(char *cmd, shell_t *shell)
{
    char **tab_path = my_str_to_word_array(my_getenv("PATH", shell->env), ":");
    char *temp = 0;
    int verif = 0;
    char **tab_command = malloc(sizeof(char *) * len_tab_cmd(cmd))

    for (int i = 0; tab_path[i] != NULL; i++) {
        chdir(tab_path[i]);
        
    }
}

int auto_comp(char *line, shell_t *shell)
{
    char *final_cm = get_final_cm(line);
    char **tab_command = get_tab_command(final_cm);


}
