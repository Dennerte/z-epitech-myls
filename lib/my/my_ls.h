/*
** EPITECH PROJECT, 2025
** my_ls header
** File description:
** Function declarations for my_ls
*/

#ifndef MY_LS_H
    #define MY_LS_H

    #include "my.h"
    #include "my_printf.h"

/*
** Structs for flags, linked list nodes, and argument lists
*/
typedef struct flags {
    int a;
    int l;
    int cap_r;
    int d;
    int t;
} flags_t;

typedef struct node {
    char *name;
    struct stat st;
    struct node *next;
} node_t;

typedef struct arg_lists {
    char **files;
    char **dirs;
    int *file_count;
    int *dir_count;
} arg_lists_t;

/*
** Print functions
*/
void file_determination(mode_t mode);
void print_permissions(mode_t mode);
void print_short(node_t *ptr);
void print_long(node_t *ptr);
void print_time_and_name(node_t *ptr);
void print_list(node_t *head, flags_t *flags);
void print_recursive(char *dir_path, node_t *head, flags_t *flags);

/*
** List functions
*/
int calculate_total_nodes(node_t *head);
int add_file_to_list(node_t **head, char *name, struct stat *st);
void free_list(node_t *head);
char *build_path(char *dir, char *name);
void add_entry_to_list(node_t **head, char *path, struct dirent *entry);

/*
** Sort functions
*/
int my_strcmp(char *s1, char *s2);
void swap_nodes(node_t *current, node_t *next_node);
void sort_list_alpha(node_t **head);
void sort_list_by_time(node_t **head);

/*
** Process functions
*/
void process_directory(char *path, flags_t *flags);
void process_dirs(char **dirs, int dir_count, int has_files, flags_t *flags);
void process_files(char **files, int count, flags_t *flags);
void process_arguments(char **av, int ac, flags_t *flags);
void read_directory(DIR *dir, char *path, node_t **head, flags_t *flags);

/*
** Flag functions
*/
void check_character(char character, flags_t *temp);
void parse_flags(char *arg, flags_t *flags);

/*
** Main functions
*/
void handle_no_args(flags_t *flags);
void classify_arg(char *arg, flags_t *flags, arg_lists_t *lists);

#endif
