/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** job_builtins.c
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"
#include <signal.h>
#include <sys/wait.h>

static void handle_stopped_job(shell_t *shell, pid_t pid)
{
    job_t *tmp = shell->jobs;

    mini_printf("\nSuspended\n");
    while (tmp != NULL && tmp->pid != pid)
        tmp = tmp->next;
    if (tmp == NULL)
        add_job(shell, pid, STOPPED);
    else
        tmp->state = STOPPED;
}

void wait_foreground_process(shell_t *shell, pid_t pid)
{
    int status = 0;
    pid_t my_pgid;
    int is_fg;

    my_pgid = getpgrp();
    is_fg = (tcgetpgrp(STDIN_FILENO) == my_pgid);
    if (is_fg)
        tcsetpgrp(STDIN_FILENO, pid);
    waitpid(pid, &status, WUNTRACED);
    if (WIFSTOPPED(status))
        handle_stopped_job(shell, pid);
    else if (WIFEXITED(status))
        shell->return_value = WEXITSTATUS(status);
    if (is_fg)
        tcsetpgrp(STDIN_FILENO, my_pgid);
}

static void handle_bg_parent(char *left, char *right, pid_t pid, shell_t **sh)
{
    job_t *tmp;

    add_job(*sh, pid, RUNNING);
    tmp = (*sh)->jobs;
    while (tmp && tmp->next)
        tmp = tmp->next;
    mini_printf("[%d] %d\n", tmp->id, pid);
    token_tree_cmd(right, *sh);
    free(left);
    free(right);
}

int exec_background(char *token, shell_t **shell)
{
    int index = 0;
    char *left = 0;
    char *right = 0;
    pid_t pid;

    for (int i = 0; token[i] != '&'; i++)
        index = i + 1;
    left = dstrndup(token, 0, index);
    right = dstrndup(token, index + 1, my_strlen(token));
    pid = fork();
    if (pid == 0) {
        setpgid(0, 0);
        token_tree_cmd(left, *shell);
        exit((*shell)->return_value);
    } else
        handle_bg_parent(left, right, pid, shell);
    return (*shell)->return_value;
}

shell_t *my_bg(char **tab UNUSED, shell_t *shell)
{
    job_t *job = shell->jobs;

    if (job == NULL) {
        error_printf("bg: No current job.\n");
        shell->return_value = 1;
        return shell;
    }
    while (job->next != NULL) {
        job = job->next;
    }
    kill(-job->pid, SIGCONT);
    job->state = RUNNING;
    mini_printf("[%d] %d\n", job->id, job->pid);
    shell->return_value = 0;
    return shell;
}

shell_t *my_fg(char **tab UNUSED, shell_t *shell)
{
    job_t *job = shell->jobs;

    if (job == NULL) {
        error_printf("fg: No current job.\n");
        shell->return_value = 1;
        return shell;
    }
    while (job->next != NULL) {
        job = job->next;
    }
    kill(-job->pid, SIGCONT);
    job->state = RUNNING;
    wait_foreground_process(shell, job->pid);
    shell->return_value = 0;
    return shell;
}
