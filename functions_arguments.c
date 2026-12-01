/*
** EPITECH PROJECT, 2025
** Arguments functions
** File description:
** Functions for processing arguments
*/

#include "my_ls.h"

/*
** Function to process a single directory.
** returns nothing.
*/
void process_directory(char *path, flags_t *flags)
{
    DIR *dir = opendir(path);
    node_t *head = NULL;

    if (dir == NULL)
        return;
    read_directory(dir, path, &head, flags);
    if (flags->t) {
        sort_list_by_time(&head);
    } else {
        sort_list_alpha(&head);
    }
    print_list(head, flags);
    if (flags->cap_r)
        print_recursive(path, head, flags);
    free_list(head);
    closedir(dir);
}

/*
** Helper function to process multiple directories.
** returns nothing.
*/
void process_dirs(char **dirs, int dir_count, int has_files, flags_t *flags)
{
    for (int i = 0; i < dir_count; i++) {
        if (has_files || dir_count > 1)
            my_printf("\n%s:\n", dirs[i]);
        process_directory(dirs[i], flags);
    }
}

/*
** Function that takes a list of files.
** Add files to a linked list
** sorts the list and prints it.
** returns nothing.
*/
void process_files(char **files, int count, flags_t *flags)
{
    struct stat file_stat;
    node_t *head = NULL;

    for (int i = 0; i < count; i++) {
        if (stat(files[i], &file_stat) == 0)
            add_file_to_list(&head, files[i], &file_stat);
    }
    if (flags->t)
        sort_list_by_time(&head);
    else
        sort_list_alpha(&head);
    print_list(head, flags);
    free_list(head);
}

/*
** Checks if the argument is a file or directory.
** Then puts the argument into the appropriate list and updates counts.
** returns nothing.
*/
void classify_arg(char *arg, flags_t *flags, arg_lists_t *lists)
{
    struct stat file_stat;

    if (stat(arg, &file_stat) == 0) {
        if (S_ISDIR(file_stat.st_mode) && !flags->d) {
            lists->dirs[*lists->dir_count] = arg;
            *lists->dir_count = *lists->dir_count + 1;
        } else {
            lists->files[*lists->file_count] = arg;
            *lists->file_count = *lists->file_count + 1;
        }
    }
}

/*
** Function to organise the processing of arguments.
** returns nothing.
*/
void process_arguments(char **av, int ac, flags_t *flags)
{
    char **files = malloc(sizeof(char *) * ac);
    char **directory = malloc(sizeof(char *) * ac);
    int file_count = 0;
    int dir_count = 0;
    arg_lists_t lists = {files, directory, &file_count, &dir_count};

    for (int i = 1; i < ac; i++) {
        if (av[i][0] != '-')
            classify_arg(av[i], flags, &lists);
    }
    if (file_count > 0)
        process_files(files, file_count, flags);
    if (dir_count > 0)
        process_dirs(directory, dir_count, file_count, flags);
    free(files);
    free(directory);
}
