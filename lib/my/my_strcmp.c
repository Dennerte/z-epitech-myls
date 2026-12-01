/*
** EPITECH PROJECT, 2025
** my_strcmp
** File description:
** Function compares one string with another (case-insensitive)
*/

#include "my.h"

static char to_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + 32;
    return c;
}

int my_strcmp(char const *s1, char const *s2)
{
    int i = 0;
    char c1;
    char c2;

    if (s1 == NULL || s2 == NULL)
        return 84;
    while (s1[i] != '\0' && s2[i] != '\0') {
        c1 = to_lower(s1[i]);
        c2 = to_lower(s2[i]);
        if (c1 != c2)
            return (c1 - c2);
        i++;
    }
    return (to_lower(s1[i]) - to_lower(s2[i]));
}
