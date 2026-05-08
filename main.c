/*
** EPITECH PROJECT, 2026
** my_sh
** File description:
** The goal is to recreate a shell
*/

#include "include/my.h"
#include "include/libsrc.h"
#include "include/struct.h"

shell_t *check_command_return(shell_t *shell, char *line, char **env)
{
    char **tab = my_str_to_word_array(line, " \t");

    if (shell->check == 1) {
        shell->check = -1;
        return shell;
    }
    if (shell->return_value == -2) {
        error_printf("%s: Too many arguments.\n", tab[0]);
        shell->return_value = 1;
    }
    if (shell->return_value == 255) {
        error_printf("%s: Command not found.\n", tab[0]);
        shell->return_value = 1;
    }
    if (isatty(0))
        print_prompt(env);
    return shell;
}

static char *clean_cm(char *command)
{
    int nb = my_strlen(command);
    char *new_cm = malloc(nb);

    return my_strncpy(new_cm, command, nb - 1);
}

static void check_line(char *line, char **env, shell_t *shell)
{
    if (line != NULL) {
        line = clean_cm(line);
        if (no_command(line) == 1) {
            shell->history = add_to_history(shell->history, line);
        }
        shell = token_tree_cmd(line, shell);
        shell = check_command_return(shell, line, env);
    }
}

int my_sh(shell_t *shell, char **env, char *line)
{
    check_line(line, env, shell);
    if (shell->check == -1) {
        save_history(shell);
    }
    if (isatty(0))
        signal(SIGINT, handler);
    write(1, "\r", 1);
    write(1, "\033[K", 3);
    return shell->return_value;
}

static char get_char_input(void)
{
    char c;
    int size = 0;

    while (size < 1) {
        size = read(STDIN_FILENO, &c, 1);
        if (size == -1)
            return '\0';
    }
    return c;
}

int get_keyboard(shell_t *shell, char **env, char *line)
{
    char c;
    int len;

    if (isatty(0))
        signal(SIGINT, handler);
    while (1) {
        c = get_char_input();
        if (c == '\0')
            return 1;
        line = get_line_from_list(c, &shell);
        write(1, "\r", 1);
        write(1, "\033[K", 3);
        if (line)
            write(1, line, strlen(line));
        if (!line) {
            save_history(shell);
            print_exit();
            return shell->return_value;
        }
        len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            my_sh(shell, env, line);
            free(line);
            line = 0;
            shell->line = empty_line(shell->line);
        }
    }
    return shell->return_value;
}

int main(int ac, char **av UNUSED, char **env)
{
    shell_t *shell = set_global(env);
    int exit = 0;

    if (ac > 1 || !shell)
        return 84;
    if (isatty(0))
        print_prompt(env);
    shell->terminal->c_lflag &= ~(ICANON | ECHO | ISIG);
    shell->terminal->c_oflag &= ~(OPOST);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, shell->terminal);
    load_history(shell);
    exit = get_keyboard(shell, env, 0);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, shell->save);
    return exit;
}
