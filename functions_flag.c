/*
** EPITECH PROJECT, 2025
** Flag functions
** File description:
** Functions for parsing flags
*/

#include "my_ls.h"

/*
** Checks a character and sets the corresponding flag to 1.
** returns nothing.
*/
void check_character(char character, flags_t *temp)
{
    switch (character) {
        case 'a':
            temp->a = 1;
            break;
        case 'l':
            temp->l = 1;
            break;
        case 'R':
            temp->cap_r = 1;
            break;
        case 'd':
            temp->d = 1;
            break;
        case 't':
            temp->t = 1;
            break;
    }
}

/*
** Parses a flag argument.
** and calls on check_character to set the corresponding flags.
** returns nothing.
*/
void parse_flags(char *arg, flags_t *flags)
{
    int j = 1;

    while (arg[j] != '\0') {
        check_character(arg[j], flags);
        j++;
    }
}
