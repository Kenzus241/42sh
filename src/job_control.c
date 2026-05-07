/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** job_control.c
*/

#include "my.h"
#include "struct.h"
#include "libsrc.h"
#include <sys/wait.h>
#include <stdlib.h>

void add_job(shell_t *shell, pid_t pid, job_state_t state)
{
    job_t *new_job = malloc(sizeof(job_t));
    job_t *tmp = shell->jobs;

    if (!new_job)
        return;
    new_job->pid = pid;
    new_job->pgid = pid;
    new_job->state = state;
    new_job->next = NULL;
    if (tmp == NULL) {
        new_job->id = 1;
        shell->jobs = new_job;
    } else {
        while (tmp->next != NULL)
            tmp = tmp->next;
        new_job->id = tmp->id + 1;
        tmp->next = new_job;
    }
}

static void remove_node_from_list(shell_t *shell, job_t *current, job_t *prev)
{
    if (prev == NULL)
        shell->jobs = current->next;
    else
        prev->next = current->next;
    free(current);
}

void remove_job(shell_t *shell, pid_t pid)
{
    job_t *current = shell->jobs;
    job_t *prev = NULL;

    while (current != NULL) {
        if (current->pid == pid) {
            remove_node_from_list(shell, current, prev);
            return;
        }
        prev = current;
        current = current->next;
    }
}

static void print_job_done(shell_t *shell, pid_t pid)
{
    job_t *tmp = shell->jobs;

    while (tmp != NULL) {
        if (tmp->pid == pid) {
            mini_printf("[%d] Done\n", tmp->id);
            break;
        }
        tmp = tmp->next;
    }
}

void update_jobs(shell_t *shell)
{
    int status = 0;
    pid_t pid;

    pid = waitpid(-1, &status, WNOHANG | WUNTRACED | WCONTINUED);
    while (pid > 0) {
        if (WIFEXITED(status) || WIFSIGNALED(status)) {
            print_job_done(shell, pid);
            remove_job(shell, pid);
        }
        pid = waitpid(-1, &status, WNOHANG | WUNTRACED | WCONTINUED);
    }
}
