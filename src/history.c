/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** history.c
*/

#include "struct.h"
#include "my.h"
#include <time.h>
#include <fcntl.h>
#include "libsrc.h"

static char *get_current_time(void)
{
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char *time_str = malloc(sizeof(char) * 6);

    if (!time_str)
        return NULL;
    time_str[0] = (tm_info->tm_hour / 10) + '0';
    time_str[1] = (tm_info->tm_hour % 10) + '0';
    time_str[2] = ':';
    time_str[3] = (tm_info->tm_min / 10) + '0';
    time_str[4] = (tm_info->tm_min % 10) + '0';
    time_str[5] = '\0';
    return time_str;
}

history_t *add_to_history(history_t *history, char *command)
{
    history_t *new_node = malloc(sizeof(history_t));
    history_t *temp = history;

    if (!new_node || !command)
        return history;
    new_node->command = my_strdup(command);
    new_node->time_str = get_current_time();
    new_node->next = NULL;
    if (history == NULL) {
        new_node->id = 1;
        new_node->prev = NULL;
        return new_node;
    }
    while (temp->next != NULL)
        temp = temp->next;
    new_node->id = temp->id + 1;
    new_node->prev = temp;
    temp->next = new_node;
    return history;
}

void load_history(shell_t *shell)
{
    FILE *file = fopen(".history", "r");
    char *line = NULL;
    size_t len = 0;
    ssize_t read = 0;

    if (!file)
        return;
    read = getline(&line, &len, file);
    while (read != -1) {
        if (read > 0 && line[read - 1] == '\n')
            line[read - 1] = '\0';
        if (no_command(line) == 1)
            shell->history = add_to_history(shell->history, line);
        read = getline(&line, &len, file);
    }
    if (line)
        free(line);
    fclose(file);
}

void save_history(shell_t *shell)
{
    int fd = open(".history", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    history_t *tmp = shell->history;

    if (fd == -1)
        return;
    while (tmp != NULL) {
        write(fd, tmp->command, my_strlen(tmp->command));
        write(fd, "\n", 1);
        tmp = tmp->next;
    }
    close(fd);
}

static void print_history_padding(int id)
{
    int spaces = 5;

    if (id > 9)
        spaces = 4;
    if (id > 99)
        spaces = 3;
    if (id > 999)
        spaces = 2;
    if (id > 9999)
        spaces = 1;
    for (int i = 0; i < spaces; i++)
        mini_printf(" ");
}

shell_t *my_built_in_history(char **tab, shell_t *shell)
{
    history_t *temp = shell->history;

    (void)tab;
    if (temp == NULL) {
        shell->return_value = 0;
        return shell;
    }
    while (temp != NULL) {
        print_history_padding(temp->id);
        mini_printf("%d  %s   %s\n", temp->id, temp->time_str, temp->command);
        temp = temp->next;
    }
    shell->return_value = 0;
    return shell;
}
