/*
** EPITECH PROJECT, 2026
** G-PSU-200-LIL-2-1-42sh-6
** File description:
** hangman
*/

#include "libsrc.h"
#include "my.h"

static int is_number(char **av)
{
    int status = 0;

    status = my_getnbr(av[2]);
    if (status < 1) {
        write(2, "The third arg must be a number greater than 0.\n", 47);
        return 0;
    }
    return status;
}

int check_word_format(char *word)
{
    for (int i = 0; word[i]; i++) {
        if ((word[i] < 'a' || word[i] > 'z') && word[i] != '_' &&
            word[i] != '-' && (word[i] < 'A' || word[i] > 'Z') &&
            word[i] != ' ') {
            write(2, "The word ", 9);
            write(2, word, strlen(word));
            write(2, " is not correctly written.\n", 27);
            return 84;
        }
    }
    return 0;
}

static int check_words_array(char **words)
{
    if (!words)
        return 84;
    for (int i = 0; words[i]; i++) {
        if (check_word_format(words[i]) == 84) {
            return 84;
        }
    }
    return 0;
}

int read_file(hangman_t *hm, struct stat *sb, int fp)
{
    size_t size = sb->st_size;
    ssize_t len = 0;
    char **words_separated = NULL;
    char *buffer = malloc(sizeof(char) * size + 1);
    int status = 0;

    if (!buffer)
        return 84;
    len = read(fp, buffer, size);
    if (len <= 0) {
        free(buffer);
        return 84;
    }
    buffer[len] = '\0';
    words_separated = my_str_to_word_array(buffer, "\n");
    hm->file_content = words_separated;
    status = check_words_array(words_separated);
    free(buffer);
    return status;
}

static int check_stat(char **av, int fp, hangman_t *hm)
{
    struct stat sb;

    if (lstat(av[1], &sb) == -1) {
        write(2, "ERROR.\n", 7);
        return 84;
    }
    if (sb.st_size == 0) {
        write(2, "The file is empty.\n", 19);
        return 84;
    }
    if (sb.st_mode < 32000 || sb.st_mode > 34000)
        return 84;
    return read_file(hm, &sb, fp);
}

int check_file(char **av, hangman_t *hm)
{
    int fp = open(av[1], O_RDONLY);
    int status = 0;

    if (fp < 0) {
        write(2, "The file doesn't exist.\n", 24);
        return 84;
    }
    status = check_stat(av, fp, hm);
    close(fp);
    return status;
}

int handle_error(int ac, char **av, hangman_t *hm)
{
    int third_arg = 0;

    if (ac < 2)
        return 84;
    if (check_file(av, hm) == 84)
        return 84;
    if (ac == 3) {
        third_arg = is_number(av);
        if (!third_arg)
            return 84;
        hm->tries = third_arg;
    }
    return 0;
}

void free_all(hangman_t *hm)
{
    if (!hm)
        return;
    if (hm->file_content) {
        for (int i = 0; hm->file_content[i]; i++)
            free(hm->file_content[i]);
        free(hm->file_content);
    }
    free(hm);
}
