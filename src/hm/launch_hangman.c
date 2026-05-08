/*
** EPITECH PROJECT, 2026
** launch hangman
** File description:
** launch the project core
*/

#include "libsrc.h"

int check_if_completed(char *strx)
{
    if (!strx)
        return 0;
    for (int i = 0; strx[i]; i++)
        if (strx[i] == '*')
            return 0;
    return 1;
}

int check_letter(hangman_t *hm, char letter, char **strx)
{
    int status = 0;

    if (!hm || !hm->word || !strx || !*strx)
        return 84;
    for (int i = 0; hm->word[i]; i++)
        if (hm->word[i] == letter) {
            (*strx)[i] = letter;
            status = 1;
        }
    if (!status)
        return ERROR;
    return 0;
}

static int print_result(hangman_t *hm, char *strx)
{
    if (!hm || !strx)
        return 84;
    if (hm->tries <= 0) {
        printf("You lost!\n");
        return 1;
    }
    if (check_if_completed(strx)) {
        printf("Congratulations!\n");
        return 1;
    }
    return 0;
}

int run_hangman(hangman_t *hm, char line, char **strx)
{
    int status = check_letter(hm, line, strx);

    if (status == 84)
        return 84;
    if (status == ERROR) {
        printf("%c: is not in this word\n", line);
        if (hm->tries > 0)
            hm->tries -= 1;
    }
    printf("%s\n", (*strx));
    printf("Tries: %i\n\n", hm->tries);
    return 0;
}

static void handle_invalid_input(char *line, hangman_t *hm, char **strx)
{
    printf("%s: is not a letter\n", line);
    if (hm->tries > 0)
        hm->tries -= 1;
    printf("%s\nTries: %d\n\n", *strx, hm->tries);
}

int check_line(char *line, hangman_t *hm, char **strx)
{
    char word = 0;

    if (!line || !hm || !strx || !*strx)
        return 84;
    if (strlen(line) != 1) {
        handle_invalid_input(line, hm, strx);
        return 0;
    }
    word = line[0];
    return run_hangman(hm, word, strx);
}

static char *init_hidden_word(hangman_t *hm)
{
    char *strx = NULL;

    if (!hm || !hm->word)
        return NULL;
    strx = convert_word_in_strx(hm);
    if (!strx)
        return NULL;
    printf("%s\nTries: %d\n\n", strx, hm->tries);
    return strx;
}

static int play_turn(hangman_t *hm, char **line, size_t *len, char **strx)
{
    int status = print_result(hm, *strx);

    if (status != 0)
        return status;
    printf("Your letter: ");
    if (getline(line, len, stdin) == -1)
        return 1;
    remove_back_slash_n(*line);
    if ((*line)[0] == '\0')
        return 0;
    return check_line(*line, hm, strx);
}

int launch_hangman(hangman_t *hm)
{
    char *line = NULL;
    size_t len = 0;
    char *strx = init_hidden_word(hm);
    int status = 0;

    if (!strx)
        return 84;
    while (status == 0)
        status = play_turn(hm, &line, &len, &strx);
    free(line);
    free(strx);
    if (status == 84)
        return 84;
    return 0;
}
