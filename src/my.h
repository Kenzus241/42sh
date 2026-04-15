/*
** EPITECH PROJECT, 2025
** libmy.h
** File description:
** The lib of all the function in cpool
*/

#ifndef MY
    #define MY
    #define BIN "/bin/"
void my_putchar(char c);

void my_putvoidc(char *c);

int my_put_nbr(int nb);

int my_put_voidn(int *nb);

void my_swap(int *a, int *b);

int my_putstr(char const *str);

int my_strlen(char const *str);

int my_getnbr(char const *str);

char *my_strcpy(char *dest, char const *src);

int my_strcmp(char const *s1, char const *s2);

int my_strncmp(char const *s1, char const *s2, int n);

char *my_strcat(char *dest, char const *src);

char *my_strncat(char *dest, char const *src, int nb);

int get_nbr(char *num);

int my_verif_strstr(char *str, char const *to_find);

int my_verif_strchar(char *str, char to_find);

char **get_data(char *pathfile);

char **generate_map(int ac, char **av);

char **create_square(char **tab);

int get_tab_size(char **tab);

char *my_strdup(char const *src);

int get_bigger(char **tab, int *coord, int size, int *s_coord);

int is_same_str(char *str1, char *str2);

int mini_printf(const char *format, ...);

int get_len_tab(char **tab);

char **my_str_to_word_array(char const *str, char const *seps);

char *my_strcatdup(char *stra, char const *strb);

char *my_strncpy(char *dest, char const *src, int len);

char **my_tabdup(char **src);

int is_digits(char c);

char *dstrndup(char *src, int start, int end);

char *my_strstr(char *str, char const *to_find);

int is_alphanum(char c);

char *my_nstrdup(char *src, int n);
#endif
