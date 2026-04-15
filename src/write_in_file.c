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
    char **tab_tmp = my_str_to_word_array(file, "> \t");

    return my_strdup(tab_tmp[0]);
}

int output_in_file(char *filepath, int is_double)
{
    int fd = 0;
    char *file = 0;

    file = get_filepath(filepath);
    if (is_double == 0)
        fd = open(file, O_CREAT | O_WRONLY | O_TRUNC, 0777);
    else
        fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0777);
    if (fd == -1)
        return -1;
    dup2(fd, STDOUT_FILENO);
    return fd;
}
