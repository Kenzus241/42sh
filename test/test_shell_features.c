/*
** EPITECH PROJECT, 2026
** 42sh
** File description:
** Criterion tests for implemented shell features
*/

#include <criterion/criterion.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#ifndef TESTED_BINARY
    #define TESTED_BINARY "./42sh"
#endif

#define OUTPUT_SIZE 8192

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
    char *buffer = {0};
    FILE *stream = fopen(path, "r");

    if (!stream)
        return NULL;
    buffer = calloc(OUTPUT_SIZE, sizeof(char));
    if (!buffer)
        return NULL;

    cr_assert_not_null(stream);
    cr_assert_not_null(buffer);
    read_size = fread(buffer, sizeof(char), OUTPUT_SIZE - 1, stream);
    buffer[read_size] = '\0';
    fclose(stream);
    return buffer;
}

static char *run_shell(char const *command, int *exit_code)
{
    char input[] = "/tmp/42sh_criterion_in_XXXXXX";
    char output[] = "/tmp/42sh_criterion_out_XXXXXX";
    char run_command[512];
    int input_fd = mkstemp(input);
    int output_fd = mkstemp(output);
    int status = 0;
    char *result = NULL;

    cr_assert(input_fd != -1);
    cr_assert(output_fd != -1);
    close(output_fd);
    write_command_file(input_fd, command);
    snprintf(run_command, sizeof(run_command),
        "timeout 3 %s < %s > %s 2>&1", TESTED_BINARY, input, output);
    status = system(run_command);
    result = read_output(output);
    if (exit_code != NULL)
        *exit_code = WIFEXITED(status) ? WEXITSTATUS(status) : status;
    unlink(input);
    unlink(output);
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
