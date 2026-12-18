#ifndef DLLIST_H
#define DLLIST_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @file dllist.h
 * @brief Library for creating doubly-linked lists, which can expand
 * dynamically.
 */

/**
 * Represents an element in the list
 */
typedef struct doubly_linked_list {
    void* data; ///< Pointer to data associated with this element
    struct doubly_linked_list* next; ///< Pointer to the next element in the list
    struct doubly_linked_list* prev; ///< Pointer to the previous element in the list
} dllist_t;

/**
 * Create an empty doubly-linked list
 * @return Pointer to bottom of list
 */
dllist_t* dllist_create();

/**
 * Append an element on top of a list
 * @param list Pointer to bottom of list
 * @param data Data to append
 */
void dllist_append(dllist_t* list, void* data);

/**
 * Prepend an element on the bottom of a list
 * @param list Pointer to bottom of list
 * @param data Data to prepend
 * @return New bottom of list, to replace {@code list}
 */
dllist_t* dllist_prepend(dllist_t* list, void* data);

/**
 * Remove element from the list
 * @param list Pointer to bottom of list
 * @param idx Index of element to remove, not including the bottom element
 * @param shouldFree Whether to free the data associated with that element
 */
void dllist_remove(dllist_t* list, size_t idx, bool shouldFree);

/**
 * Get data from a list
 * @param list Pointer to bottom of list
 * @param idx Index of element to get data from, not including the bottom element
 * @return Data of the element
 */
void* dllist_get(dllist_t* list, size_t idx);

/**
 * Get the length of a list
 * @param list Pointer to bottom of list
 * @return Length of list, not including the bottom element
 */
size_t dllist_len(dllist_t* list);

#endif