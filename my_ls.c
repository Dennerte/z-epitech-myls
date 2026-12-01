/*
** EPITECH PROJECT, 2025
** Main function
** File description:
** Main function to run the code
*/

#include "my_ls.h"

/*
** Handles the case when no arguments are provided.
** returns nothing.
*/
void handle_no_args(flags_t *flags)
{
    struct stat file_stat;
    node_t *head = NULL;

    if (flags->d) {
        if (stat(".", &file_stat) == 0) {
            add_file_to_list(&head, ".", &file_stat);
            print_list(head, flags);
            free_list(head);
        }
    } else {
        process_directory(".", flags);
    }
}

/*
** Main function of the program. Starts all the other functions.
** returns 0 on success, 84 on failure.
*/
int main(int ac, char **av)
{
    flags_t *flags = malloc(sizeof(flags_t));
    int has_args = 0;

    if (flags == NULL)
        return 84;
    *flags = (flags_t){0};
    for (int i = 1; i < ac; i++) {
        if (av[i][0] == '-')
            parse_flags(av[i], flags);
        else
            has_args = 1;
    }
    if (has_args)
        process_arguments(av, ac, flags);
    else
        handle_no_args(flags);
    free(flags);
    return 0;
}
