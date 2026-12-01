/*
** EPITECH PROJECT, 2025
** Print functions
** File description:
** Functions for printing file information
*/

#include "my_ls.h"

/*
** Helper function to get the file type character.
** returns the character representing the file type.
*/
static char get_file_type_char(mode_t mode)
{
    switch (mode & S_IFMT) {
        case S_IFREG:
            return '-';
        case S_IFDIR:
            return 'd';
        case S_IFLNK:
            return 'l';
        case S_IFCHR:
            return 'c';
        case S_IFBLK:
            return 'b';
        case S_IFIFO:
            return 'p';
        case S_IFSOCK:
            return 's';
        default:
            return '?';
    }
}

/*
** Prints the file permissions based on mode.
** returns nothing.
*/
void print_permissions(mode_t mode)
{
    file_determination(mode);
    my_printf((mode & S_IRUSR) ? "r" : "-");
    my_printf((mode & S_IWUSR) ? "w" : "-");
    my_printf((mode & S_IXUSR) ? "x" : "-");
    my_printf((mode & S_IRGRP) ? "r" : "-");
    my_printf((mode & S_IWGRP) ? "w" : "-");
    my_printf((mode & S_IXGRP) ? "x" : "-");
    my_printf((mode & S_IROTH) ? "r" : "-");
    my_printf((mode & S_IWOTH) ? "w" : "-");
    my_printf((mode & S_IXOTH) ? "x" : "-");
}

/*
** Prints the file type based on mode.
** returns nothing.
*/
void file_determination(mode_t mode)
{
    char type = get_file_type_char(mode);

    my_printf("%c", type);
}

/*
** Prints the file name in short format.
** returns nothing.
*/
void print_short(node_t *ptr)
{
    my_printf("%s  ", ptr->name);
}

/*
** Prints the modification time and name of the file.
** returns nothing.
*/
void print_time_and_name(node_t *ptr)
{
    char *time_str;
    int i;

    time_str = ctime(&ptr->st.st_mtime);
    for (i = 4; i < 16; i++)
        my_printf("%c", time_str[i]);
    my_printf(" %s\n", ptr->name);
}

/*
** Prints the owner name of this file.
** returns nothing.
*/
static void print_owner(node_t *ptr)
{
    struct passwd *pwd = getpwuid(ptr->st.st_uid);

    if (pwd != NULL)
        my_printf("%s ", pwd->pw_name);
    else
        my_printf("%d ", ptr->st.st_uid);
}

/*
** Prints the group name of the file.
** returns nothing.
*/
static void print_group(node_t *ptr)
{
    struct group *grp = getgrgid(ptr->st.st_gid);

    if (grp != NULL)
        my_printf("%s ", grp->gr_name);
    else
        my_printf("%d ", ptr->st.st_gid);
}

/*
** Prints either size or device numbers based on file type.
** returns nothing.
*/
static void print_size_or_device(node_t *ptr)
{
    if (S_ISCHR(ptr->st.st_mode) || S_ISBLK(ptr->st.st_mode))
        my_printf("%3d, %3d ", gnu_dev_major(ptr->st.st_rdev),
            gnu_dev_minor(ptr->st.st_rdev));
    else
        my_printf("%8ld ", ptr->st.st_size);
}

/*
** Main function to print file information in long format.
** returns nothing.
*/
void print_long(node_t *ptr)
{
    print_permissions(ptr->st.st_mode);
    my_printf(" %ld ", ptr->st.st_nlink);
    print_owner(ptr);
    print_group(ptr);
    print_size_or_device(ptr);
    print_time_and_name(ptr);
}
