/*
** EPITECH PROJECT, 2025
** List functions
** File description:
** Functions for list management
*/

#include "my_ls.h"

/*
** Calculates the total number of blocks in the linked list.
** returns the total number of blocks.
*/
int calculate_total_nodes(node_t *head)
{
    node_t *ptr = head;
    long total = 0;

    while (ptr != NULL) {
        total += ptr->st.st_blocks;
        ptr = ptr->next;
    }
    return total / 2;
}

/*
** Prints the linked list based on flags.
** returns nothing.
*/
void print_list(node_t *head, flags_t *flags)
{
    node_t *ptr = head;

    if (flags->l && head != NULL)
        my_printf("total %ld\n", calculate_total_nodes(head));
    while (ptr != NULL) {
        if (flags->l)
            print_long(ptr);
        else
            print_short(ptr);
        ptr = ptr->next;
    }
    if (!flags->l)
        my_printf("\n");
}

/*
** Helper function to put the new made node at the end of the list.
** returns nothing.
*/
static void append_node(node_t **head, node_t *new_node)
{
    node_t *ptr;

    if (*head == NULL) {
        *head = new_node;
        return;
    }
    ptr = *head;
    while (ptr->next != NULL)
        ptr = ptr->next;
    ptr->next = new_node;
}

/*
** Adds a file to the linked list.
** returns 0 on success, -1 on failure.
*/
int add_file_to_list(node_t **head, char *name, struct stat *st)
{
    node_t *temp = malloc(sizeof(node_t));

    if (temp == NULL)
        return -1;
    temp->name = my_strdup(name);
    if (temp->name == NULL) {
        free(temp);
        return -1;
    }
    temp->st = *st;
    temp->next = NULL;
    append_node(head, temp);
    return 0;
}

/*
** Frees the linked list.
** returns nothing.
*/
void free_list(node_t *head)
{
    node_t *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp->name);
        free(temp);
    }
}

/*
** Helper function to build the path string.
** returns nothing.
*/
static void copy_and_append(char *dest, char *dir, char *name)
{
    int i = 0;
    int j = 0;

    while (dir[i]) {
        dest[i] = dir[i];
        i++;
    }
    dest[i] = '/';
    i++;
    while (name[j]) {
        dest[i] = name[j];
        i++;
        j++;
    }
    dest[i] = '\0';
}

/*
** Builds the full path from directory and file name.
** returns the constructed path.
*/
char *build_path(char *dir, char *name)
{
    char *path;
    int dir_len = my_strlen((const char *)dir);
    int name_len = my_strlen((const char *)name);

    path = malloc(dir_len + name_len + 2);
    if (path == NULL)
        return NULL;
    copy_and_append(path, dir, name);
    return path;
}
