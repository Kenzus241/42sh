/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** test_shell_features
*/

#include <criterion/criterion.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "test.h"
#include "../include/struct.h"
#include "../include/my.h"

static void write_command_file(int fd, char const *command)
{
    int len = strlen(command);

    cr_assert(write(fd, command, len) == len);
    if (len == 0 || command[len - 1] != '\n')
        cr_assert(write(fd, "\n", 1) == 1);
    close(fd);
}

static char *read_output(char const *path)
{
    size_t read_size = 0;
    char *buffer = NULL;
    FILE *stream = fopen(path, "r");

    if (!stream)
        return NULL;
    buffer = calloc(OUTPUT_SIZE, sizeof(char));
    if (!buffer) {
        fclose(stream);
        return NULL;
    }
    read_size = fread(buffer, sizeof(char), OUTPUT_SIZE - 1, stream);
    buffer[read_size] = '\0';
    fclose(stream);
    return buffer;
}

static int execute_shell_system(char const *input, char const *output)
{
    char run_command[512];

    snprintf(run_command, sizeof(run_command),
        "timeout 3 %s < %s > %s 2>&1", TESTED_BINARY, input, output);
    return system(run_command);
}

static char *run_shell(char const *command, int *exit_code)
{
    char in[] = "/tmp/42sh_criterion_in_XXXXXX";
    char out[] = "/tmp/42sh_criterion_out_XXXXXX";
    int input_fd = mkstemp(in);
    int output_fd = mkstemp(out);
    int status = 0;
    char *result = NULL;

    cr_assert(input_fd != -1 && output_fd != -1);
    close(output_fd);
    write_command_file(input_fd, command);
    status = execute_shell_system(in, out);
    result = read_output(out);
    if (exit_code != NULL)
        *exit_code = WIFEXITED(status) ? WEXITSTATUS(status) : status;
    unlink(in);
    unlink(out);
    return result;
}

static void assert_shell_output(char const *command, char const *expected)
{
    char *output = run_shell(command, NULL);

    cr_assert_str_eq(output, expected);
    free(output);
}

Test(command_execution, echo_prints_text)
{
    assert_shell_output("echo hello", "hello\n");
}

Test(command_execution, absolute_path_command_runs)
{
    assert_shell_output("/bin/echo absolute", "absolute\n");
}

Test(operators, semicolon_runs_commands_in_order)
{
    assert_shell_output("echo first ; echo second", "first\nsecond\n");
}

Test(pipes, pipe_sends_stdout_to_next_command)
{
    assert_shell_output("echo hello | tr a-z A-Z", "HELLO\n");
}

Test(pipes, multiple_pipes_are_supported)
{
    assert_shell_output("echo hello | cat | tr a-z A-Z", "HELLO\n");
}

Test(redirections, stdout_redirection_writes_file)
{
    char file[] = "/tmp/42sh_criterion_redir_XXXXXX";
    char command[512];
    int fd = mkstemp(file);

    cr_assert(fd != -1);
    close(fd);
    snprintf(command, sizeof(command), "echo saved > %s ; cat %s", file, file);
    assert_shell_output(command, "saved\n");
    unlink(file);
}

Test(builtins_cd, cd_changes_current_directory)
{
    assert_shell_output("cd /tmp\npwd", "/tmp\n");
}

Test(builtins_env, setenv_adds_variable)
{
    assert_shell_output("setenv CRITERION_TEST ok\nenv | grep CRITERION_TEST",
        "CRITERION_TEST=ok\n");
}

Test(builtins_env, setenv_overwrites_variable)
{
    assert_shell_output(
        "setenv CRITERION_TEST one\nsetenv CRITERION_TEST two\n"
        "env | grep CRITERION_TEST",
        "CRITERION_TEST=two\n");
}

Test(builtins_env, unsetenv_removes_variable)
{
    assert_shell_output(
        "setenv CRITERION_TEST ok\nunsetenv CRITERION_TEST\n"
        "env | grep CRITERION_TEST",
        "");
}

Test(alias, alias_replaces_first_word)
{
    assert_shell_output("alias hi echo alias_ok\nhi", "alias_ok\n");
}

Test(alias, alias_keeps_command_arguments)
{
    assert_shell_output("alias hi echo\nhi one two", "one two\n");
}

Test(errors, unknown_command_reports_error)
{
    int exit_code = 0;
    char *output = run_shell("definitely_unknown_command_42sh", &exit_code);

    cr_assert_str_eq(output,
        "definitely_unknown_command_42sh: Command not found.\n");
    cr_assert_eq(exit_code, 1);
    free(output);
}

void add_job(shell_t *shell, pid_t pid, job_state_t state);
void remove_job(shell_t *shell, pid_t pid);
void update_jobs(shell_t *shell);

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

Test(job_list, test_update_jobs_cleaning)
{
    shell_t shell;
    shell.jobs = NULL;

    add_job(&shell, 9999, RUNNING);
    update_jobs(&shell);

    cr_assert_null(shell.jobs, "Le job 9999 aurait dû être nettoyé par update_jobs.");
}