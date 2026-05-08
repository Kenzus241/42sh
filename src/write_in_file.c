/*
** EPITECH PROJECT, 2026
** write in file
** File description:
** The goal is to reproduce > of the tcsh
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"

static char *get_filepath(char *file)
{
    int i = 0;
    char **tab_tmp = NULL;
    char *result = NULL;

    while (file[i] != '\0') {
        if (file[i] != '>' && file[i] != ' ' && file[i] != '\t')
            break;
        i++;
    }
    if (file[i] == '\0')
        return NULL;
    tab_tmp = my_str_to_word_array(&file[i], "> \t");
    if (tab_tmp == NULL || tab_tmp[0] == NULL)
        return NULL;
    result = my_strdup(tab_tmp[0]);
    return result;
}

int output_in_file(char *filepath, int is_double)
{
    int fd = 0;
    char *file = get_filepath(filepath);

    free(filepath);
    if (file == NULL) {
        error_printf("Missing name for redirect.\n");
        return -1;
    }
    if (is_double == 0)
        fd = open(file, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    else
        fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1) {
        free(file);
        return -1;
    }
    dup2(fd, STDOUT_FILENO);
    free(file);
    return fd;
}
