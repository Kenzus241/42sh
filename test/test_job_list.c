/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** test_job_list.c
*/

#include <criterion/criterion.h>
#include "../include/struct.h"
#include "../include/my.h"

void add_job(shell_t *shell, pid_t pid, job_state_t state);
void remove_job(shell_t *shell, pid_t pid);

int mini_printf(const char *format, ...)
{
    (void)format;
    return 0;
}


Test(job_list, add_first_job)
{
    shell_t shell;
    shell.jobs = NULL;

    add_job(&shell, 1000, RUNNING);

    cr_assert_not_null(shell.jobs, "La liste ne devrait pas être NULL.");
    cr_assert_eq(shell.jobs->pid, 1000, "Le PID devrait être 1000.");
    cr_assert_eq(shell.jobs->id, 1, "Le premier job doit avoir l'ID 1.");
    cr_assert_eq(shell.jobs->state, RUNNING, "L'état doit être RUNNING.");
    
    remove_job(&shell, 1000);
}

Test(job_list, add_multiple_jobs)
{
    shell_t shell;
    shell.jobs = NULL;

    add_job(&shell, 1001, RUNNING);
    add_job(&shell, 1002, STOPPED);
    add_job(&shell, 1003, RUNNING);

    job_t *last = shell.jobs->next->next;

    cr_assert_not_null(last, "Le 3ème élément doit exister.");
    cr_assert_eq(last->pid, 1003, "Le PID du 3ème doit être 1003.");
    cr_assert_eq(last->id, 3, "L'ID du 3ème doit s'incrémenter à 3.");
    cr_assert_eq(last->state, RUNNING, "L'état doit être RUNNING.");

    remove_job(&shell, 1001);
    remove_job(&shell, 1002);
    remove_job(&shell, 1003);
}

Test(job_list, remove_middle_job)
{
    shell_t shell;
    shell.jobs = NULL;

    add_job(&shell, 2001, RUNNING);
    add_job(&shell, 2002, RUNNING);
    add_job(&shell, 2003, RUNNING);

    remove_job(&shell, 2002);

    cr_assert_eq(shell.jobs->pid, 2001, "Le premier doit rester 2001.");
    cr_assert_not_null(shell.jobs->next, "Le suivant ne doit pas être NULL.");
    cr_assert_eq(shell.jobs->next->pid, 2003, "Le 2003 doit avoir pris la 2ème place.");
    
    remove_job(&shell, 2001);
    remove_job(&shell, 2003);
}

Test(job_list, remove_unknown_job)
{
    shell_t shell;
    shell.jobs = NULL;

    add_job(&shell, 3000, RUNNING);
    
    remove_job(&shell, 9999);

    cr_assert_not_null(shell.jobs, "La liste ne doit pas avoir été modifiée.");
    cr_assert_eq(shell.jobs->pid, 3000, "Le job 3000 doit toujours être là.");

    remove_job(&shell, 3000);
}