/*
** EPITECH PROJECT, 2026
** Token tree
** File description:
** The goal is to token tree
*/

#include "struct.h"
#include "libsrc.h"
#include "my.h"

shell_t *token_tree_cmd(char *cm, shell_t *shell)
{
    char *tmp = 0;
    int redirection = 0;
    const token_t l_tok[] = { {"&", exec_background}, {";", exec_semi_colon},
        {"|", exec_pipe}, {">>", exec_stdout}, {"<", exec_stdin},
        {">", exec_stdout}, {"<<", exec_stdin}, {0, 0} };

    shell->return_value = 0;
    for (int i = 0; l_tok[i].token != NULL; i++) {
        tmp = my_strstr(cm, l_tok[i].token);
        if (tmp != NULL) {
            shell->return_value = l_tok[i].exec_token(cm, &shell);
            redirection++;
        }
        if (shell->return_value == 1) {
            return shell;
        }
    }
    if (redirection == 0)
        shell = parc_command(cm, shell);
    return shell;
}
