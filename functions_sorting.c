/*
** EPITECH PROJECT, 2025
** Sort functions
** File description:
** Functions for sorting lists
*/

#include "my_ls.h"

/*
** Function that swaps the data of two nodes.
** returns nothing.
*/
void swap_nodes(node_t *current, node_t *next_node)
{
    char *temp_name;
    struct stat temp_st;

    temp_name = current->name;
    temp_st = current->st;
    current->name = next_node->name;
    current->st = next_node->st;
    next_node->name = temp_name;
    next_node->st = temp_st;
}

/*
** Function that checks the current and next node's names.
** Swaps them if they are out of order.
** returns 1 if a swapped, 0 otherwise.
*/
static int sort_list_alpha_loop(node_t *head)
{
    node_t *current = head;
    int swapped = 0;

    while (current->next != NULL) {
        if (my_strcmp(current->name, current->next->name) > 0) {
            swap_nodes(current, current->next);
            swapped = 1;
        }
        current = current->next;
    }
    return swapped;
}

/*
** Main function to sort the linked list alphabetically.
** returns nothing.
*/
void sort_list_alpha(node_t **head)
{
    int swapped = 1;

    if (*head == NULL)
        return;
    while (swapped)
        swapped = sort_list_alpha_loop(*head);
}

/*
** Function that checks the current and next node's modification time.
** Swaps them if they are out of order.
** returns 1 if a swapped, 0 otherwise.
*/
static int sort_list_by_time_loop(node_t *head)
{
    node_t *current = head;
    int swapped = 0;

    while (current->next != NULL) {
        if (current->st.st_mtime < current->next->st.st_mtime) {
            swap_nodes(current, current->next);
            swapped = 1;
        }
        current = current->next;
    }
    return swapped;
}

/*
** Main function to sort the linked list by modification time.
** returns nothing.
*/
void sort_list_by_time(node_t **head)
{
    int swapped = 1;

    if (*head == NULL)
        return;
    while (swapped)
        swapped = sort_list_by_time_loop(*head);
}
