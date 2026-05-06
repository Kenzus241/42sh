/*
** EPITECH PROJECT, 2026
** Backticks
** File description:
** The goal is to recreate the backticks
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"
#include <stdio.h>

static char *get_info_cmd(int len, char *full_buffer, char *cmd)
{
    if (len != 0) {
        printf("%s:", cmd);
        if (len == 127)
            printf("command not found.\n");
        if (len == 126)
            printf("permission denied.\n");
        free(cmd);
        free(full_buffer);
        return NULL;
    }
    return full_buffer;
}

static char *exec_in_file(FILE *fp, char *cmd)
{
    char *line = 0;
    size_t size = 0;
    int len = 0;
    char *full_buffer = 0;

    while (getline(&line, &size, fp) > 0) {
        line[size - 1] = '\0';
        if (full_buffer)
            len = strlen(full_buffer);
        full_buffer = realloc(full_buffer, len + size);
        if (!full_buffer)
            return NULL;
        strcat(full_buffer, line);
    }
    len = WEXITSTATUS(pclose(fp));
    return get_info_cmd(len, full_buffer, cmd);
}

static int *get_index_backticks(char *token)
{
    int *index_back = malloc(sizeof(int) * 2);
    int nb_back = 0;

    if (!index_back)
        return NULL;
    for (int i = 0; token[i] != '\0'; i++) {
        if (token[i] == '`') {
            index_back[nb_back] = i;
            nb_back++;
        }
        if (nb_back == 2)
            break;
    }
    if (nb_back != 2) {
        printf("Unmatched '`'.\n");
        return NULL;
    }
    return index_back;
}

static char *insert_into_backticks(char *token, int *index_back, char *new_cmd)
{
    char *start_line = dstrndup(token, 0, index_back[0]);
    char *end_line = dstrndup(token, index_back[1] + 1, strlen(token));
    char *new_token = 0;

    if (!start_line)
        return NULL;
    new_token = my_strcatdup(start_line, new_cmd);
    new_token = my_strcatdup(new_token, end_line);
    free(start_line);
    free(end_line);
    free(new_cmd);
    free(index_back);
    return new_token;
}

int exec_backticks(char *token, shell_t **shell)
{
    char *str = 0;
    char *new_token = 0;
    int *index_back = get_index_backticks(token);
    FILE *fp = 0;

    if (!index_back)
        return 1;
    str = dstrndup(token, index_back[0] + 1, index_back[1]);
    fp = popen(my_strcatdup(str, " 2>&1"), "r");
    if (!fp)
        return 1;
    new_token = exec_in_file(fp, str);
    if (!new_token)
        return 1;
    token = realloc(token, strlen(new_token) - (index_back[1] - index_back[0]));
    if (!token)
        return 1;
    token = insert_into_backticks(token, index_back, new_token);
    token_tree_cmd(token, *shell);
    return 0;
}
