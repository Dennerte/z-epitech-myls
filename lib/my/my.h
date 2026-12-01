/*
** EPITECH PROJECT, 2025
** .h file
** File description:
** .
*/

#ifndef STRUCT_H
    #define STRUCT_H

    #include <unistd.h>
    #include <stdlib.h>
    #include <dirent.h>
    #include <sys/types.h>
    #include <sys/stat.h>
    #include <pwd.h>
    #include <grp.h>
    #include <time.h>
    #include <sys/sysmacros.h>

int my_putchar(char c);
int my_putstr(char const *str);
int my_put_nbr(int nb);
int my_strlen(char const *str);
char *my_strdup(const char *str);

#endif
