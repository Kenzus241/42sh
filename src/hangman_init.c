/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** hangman_init
*/
#include "libsrc.h"
#include "my.h"

static hangman_t *init_hangman_struct(void)
{
    hangman_t *hm = malloc(sizeof(hangman_t));

    if (!hm)
        return NULL;
    hm->tries = 10;
    hm->filepath = NULL;
    hm->file_content = NULL;
    hm->word = NULL;
    return hm;
}

static int validate_hangman_args(char **tab, shell_t *shell)
{
    int ac = get_len_tab(tab);

    if (ac < 2) {
        write(2, "hangman: missing file operand\n", 30);
        shell->return_value = 84;
        return 84;
    }
    return ac;
}

static void seed_random(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_REALTIME, &ts) == 0)
        srandom((unsigned)(ts.tv_nsec ^ ts.tv_sec ^ getpid()));
    else
        srandom((unsigned)(time(NULL) ^ getpid()));
}

static int run_hangman_game(hangman_t *hm, char **av)
{
    int len = get_len_tab(hm->file_content);

    if (len <= 0)
        return 84;
    hm->filepath = av[1];
    seed_random();
    hm->word = hm->file_content[random() % len];
    return launch_hangman(hm);
}

shell_t *exec_hangman(char **tab, shell_t *shell)
{
    hangman_t *hm = init_hangman_struct();
    int ac = 0;

    if (!hm) {
        shell->return_value = 84;
        return shell;
    }
    ac = validate_hangman_args(tab, shell);
    if (ac == 84) {
        free(hm);
        return shell;
    }
    if (handle_error(ac, tab, hm) == 84) {
        shell->return_value = 84;
        free_all(hm);
        return shell;
    }
    shell->return_value = run_hangman_game(hm, tab);
    free_all(hm);
    return shell;
}
