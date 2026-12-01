/*
** EPITECH PROJECT, 2025
** Process functions
** File description:
** Functions for processing directories and files
*/

#include "my_ls.h"

/*
** Processes a subdirectory for recursive printing.
** returns nothing.
*/
static void process_subdirectory(char *dir_path, node_t *ptr, flags_t *flags)
{
    char *new_path = build_path(dir_path, ptr->name);

    if (new_path == NULL)
        return;
    my_printf("\n%s:\n", new_path);
    process_directory(new_path, flags);
    free(new_path);
}

/*
** Prints contents of subdirectories recursively.
** returns nothing.
*/
void print_recursive(char *dir_path, node_t *head, flags_t *flags)
{
    node_t *ptr = head;

    while (ptr != NULL) {
        if (S_ISDIR(ptr->st.st_mode) && ptr->name[0] != '.')
            process_subdirectory(dir_path, ptr, flags);
        ptr = ptr->next;
    }
}

/*
** Builds the full path from directory and file name.
** returns the full path as a string.
*/
void add_entry_to_list(node_t **head, char *path, struct dirent *entry)
{
    char *full_path;
    struct stat file_stat;

    full_path = build_path(path, entry->d_name);
    if (full_path != NULL) {
        if (stat(full_path, &file_stat) == 0)
            add_file_to_list(head, entry->d_name, &file_stat);
        free(full_path);
    }
}

/*
** Reads the directory and adds the to the linked list.
** skips hidden files if the 'a' flag is not set.
** returns nothing.
*/
void read_directory(DIR *dir, char *path, node_t **head, flags_t *flags)
{
    struct dirent *entry;

    entry = readdir(dir);
    while (entry != NULL) {
        if (!flags->a && entry->d_name[0] == '.') {
            entry = readdir(dir);
            continue;
        }
        add_entry_to_list(head, path, entry);
        entry = readdir(dir);
    }
}
