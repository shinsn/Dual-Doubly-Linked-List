//  Name: Shinny No
//  Assignment number: 4
//  Assignment: Dual Doubly-linked Lists
//  File name: dualdoublelist.c
//  Date last modified: September 29, 2025
//  Honor statement: I have neither given nor received any unauthorized help on this assignment.

/* references:
to uppercase: https://www.geeksforgeeks.org/c/toupper-function-in-c/
format specifiers: https://www.geeksforgeeks.org/c/format-specifiers-in-c/
*/

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "dualdoublelist.h"

// 1. Define the ListNode type. (declared in dualdoublelist.h)
typedef struct listnode
{
    int id;
    char *name;
    struct listnode *prev_id;
    struct listnode *prev_name;
    struct listnode *next_id;
    struct listnode *next_name;
} ListNode;

// EACH node in list should be allocated from the heap; space for NAME member of ListNode object comes from heap
// check for memory leaks, double frees, and uninitialized pointers

// 2. Add static helper functions as desired.

// returns a POINTER to a copy of a node name capitalized.
static char *uppercase_it(const char *name) // pointer to a char called name
{
    // check if pointer is null
    if (name == NULL)
    {
        return NULL;
    }
    // store name to heap
    char *cap_copy = strdup(name);
    // capitalize each letter
    for (char *p = cap_copy; *p != '\0'; p++)
    {
        *p = toupper(*p);
    }
    return cap_copy;
}

// Creates a new, empty, dual doubly-linked list
DualDoublyLinkedList ddll_make_list(void)
{
    // create a list
    DualDoublyLinkedList doubleList;

    ListNode *first = malloc(sizeof *first);
    ListNode *last = malloc(sizeof *last);

    // values for sentinal nodes
    first->id = 0;
    first->name = strdup("FIRST");
    last->id = 0;
    last->name = strdup("LAST");

    first->next_id = last;
    first->next_name = last;
    first->prev_id = NULL;
    first->prev_name = NULL;

    last->next_id = NULL;
    last->next_name = NULL;
    last->prev_id = first;
    last->prev_name = first;

    doubleList.first = first;
    doubleList.last = last;

    return doubleList;
}

// Properly deallocates the space held by a dual
// doubly linked list object.
void ddll_dispose_list(DualDoublyLinkedList *list)
{
    ListNode *p = list->first;

    // while pointer points to a node
    while (p != NULL)
    {
        ListNode *temp = p;
        p = p->next_id;

        // dispose from the inside out; name, then everything else
        free(temp->name);
        free(temp);
    }
    list->first = NULL;
    list->last = NULL;
}

// Adds a new person to the list with the given last name
// and ID number. Returns 1 if the person was successfully
// inserted; otherwise, returns 0.
// The only things preventing a successful insertion are an
// attempt to enter a duplicate ID number or not having enough
// memory.
int ddll_insert(DualDoublyLinkedList *list, const char *name, int id)
{
    // make new node
    ListNode *new_node = malloc(sizeof *new_node);

    // check if enough memory
    if (new_node == NULL)
        return 0;

    new_node->id = id;
    new_node->name = uppercase_it(name);

    // checks if memory allocation failed in uppercase_it function
    if (new_node->name == NULL)
    {
        free(new_node);
        return 0;
    }

    ListNode *p = list->first->next_id;
    while (p != list->last && p->id < id)
        p = p->next_id;
    // checks if there is duplicate id
    if (p->next_id != list->last && p->id == id)
    {
        free(new_node->name);
        free(new_node);
        return 0;
    }
    // link in new node
    new_node->prev_id = p->prev_id;
    new_node->next_id = p;
    p->prev_id = new_node;
    new_node->prev_id->next_id = new_node;

    // name
    p = list->first->next_name;
    while (p != list->last && strcmp(p->name, new_node->name) < 0)   // checks whether p's name comes before name we need to insert; < 0 means alphabetically, = 0 means two are equal
        p = p->next_name;

    new_node->prev_name = p->prev_name;
    new_node->next_name = p;
    p->prev_name = new_node;
    new_node->prev_name->next_name = new_node;

    return 1;
}

// Removes the person with the given ID number. Returns 1
// if the person was removed; otherwise, returns 0.
int ddll_remove(DualDoublyLinkedList *list, int id)
{
    ListNode *p = list->first->next_id;

    // find node
    while (p != list->last && p->id != id)
        p = p->next_id;

    if (p == list->last)
        return 0;

    // reassign nodes for id and name
    p->prev_id->next_id = p->next_id;
    p->next_id->prev_id = p->prev_id;

    p->prev_name->next_name = p->next_name;
    p->next_name->prev_name = p->prev_name;

    free(p->name);
    free(p);
    return 1;
}

void ddll_print_by_ID(const DualDoublyLinkedList *list)
{
    for (ListNode *p = list->first->next_id; p != list->last; p = p->next_id)
    {
        printf("(%s, %d)\n", p->name, p->id);
    }
}

//  Print the contents of the list in reverse order by ID number
void ddll_print_by_ID_reverse(const DualDoublyLinkedList *list)
{
    for (ListNode *p = list->last->prev_id; p != list->first; p = p->prev_id)
    {
        printf("(%s, %d)\n", p->name, p->id);
    }
}

//  Print the contents of the list in order by last name
void ddll_print_by_name(const DualDoublyLinkedList *list)
{
    for (ListNode *p = list->first->next_name; p != list->last; p = p->next_name)
    {
        printf("(%s, %d)\n", p->name, p->id);
    }
}
//  Print the contents of the list in reverse order by last name
void ddll_print_by_name_reverse(const DualDoublyLinkedList *list)
{
    for (ListNode *p = list->last->prev_name; p != list->first; p = p->prev_name)
    {
        printf("(%s, %d)\n", p->name, p->id);
    }
}