/**
 * @file linked_list.h
 * @brief Doubly linked list implementation
 *
 * This file provides a generic doubly linked list implementation with
 * support for custom data types and user-defined comparison/free functions.
 */

#ifndef LIBCDSA_LINKED_LIST_H
#define LIBCDSA_LINKED_LIST_H

#include <stddef.h>
#include <stdbool.h>

/**
 * @brief Node structure for the linked list
 */
typedef struct list_node {
    void *data;              /**< Pointer to the node's data */
    struct list_node *next;  /**< Pointer to the next node */
    struct list_node *prev;  /**< Pointer to the previous node */
} list_node_t;

/**
 * @brief Linked list structure
 */
typedef struct linked_list {
    list_node_t *head;       /**< Pointer to the first node */
    list_node_t *tail;       /**< Pointer to the last node */
    size_t size;             /**< Number of elements in the list */

    /**
     * @brief Function pointer for comparing two data elements
     * @param a First element
     * @param b Second element
     * @return Negative if a < b, 0 if a == b, positive if a > b
     */
    int (*compare)(const void *a, const void *b);

    /**
     * @brief Function pointer for freeing data elements
     * @param data Pointer to data to free
     */
    void (*free_data)(void *data);
} linked_list_t;

/* List Creation and Destruction */

/**
 * @brief Create a new linked list
 * @param compare Comparison function for list elements (can be NULL)
 * @param free_data Function to free data elements (can be NULL)
 * @return Pointer to the new list, or NULL on failure
 */
linked_list_t *list_create(int (*compare)(const void *, const void *),
                           void (*free_data)(void *));

/**
 * @brief Destroy a linked list and free all memory
 * @param list Pointer to the list to destroy
 */
void list_destroy(linked_list_t *list);

/* List Modification */

/**
 * @brief Insert data at the front of the list
 * @param list Pointer to the list
 * @param data Pointer to the data to insert
 * @return true on success, false on failure
 */
bool list_push_front(linked_list_t *list, void *data);

/**
 * @brief Insert data at the back of the list
 * @param list Pointer to the list
 * @param data Pointer to the data to insert
 * @return true on success, false on failure
 */
bool list_push_back(linked_list_t *list, void *data);

/**
 * @brief Insert data at a specific index
 * @param list Pointer to the list
 * @param index Position to insert at (0-based)
 * @param data Pointer to the data to insert
 * @return true on success, false on failure
 */
bool list_insert_at(linked_list_t *list, size_t index, void *data);

/**
 * @brief Remove and return the first element
 * @param list Pointer to the list
 * @return Pointer to the removed data, or NULL if list is empty
 */
void *list_pop_front(linked_list_t *list);

/**
 * @brief Remove and return the last element
 * @param list Pointer to the list
 * @return Pointer to the removed data, or NULL if list is empty
 */
void *list_pop_back(linked_list_t *list);

/**
 * @brief Remove element at a specific index
 * @param list Pointer to the list
 * @param index Position to remove from (0-based)
 * @return Pointer to the removed data, or NULL on failure
 */
void *list_remove_at(linked_list_t *list, size_t index);

/**
 * @brief Remove the first occurrence of data
 * @param list Pointer to the list
 * @param data Data to remove (uses compare function)
 * @return true if element was found and removed, false otherwise
 */
bool list_remove(linked_list_t *list, const void *data);

/**
 * @brief Clear all elements from the list
 * @param list Pointer to the list
 */
void list_clear(linked_list_t *list);

/* List Access */

/**
 * @brief Get data at a specific index
 * @param list Pointer to the list
 * @param index Position to get from (0-based)
 * @return Pointer to the data, or NULL on failure
 */
void *list_get(const linked_list_t *list, size_t index);

/**
 * @brief Get the first element
 * @param list Pointer to the list
 * @return Pointer to the data, or NULL if list is empty
 */
void *list_front(const linked_list_t *list);

/**
 * @brief Get the last element
 * @param list Pointer to the list
 * @return Pointer to the data, or NULL if list is empty
 */
void *list_back(const linked_list_t *list);

/* List Search */

/**
 * @brief Find the index of the first occurrence of data
 * @param list Pointer to the list
 * @param data Data to find (uses compare function)
 * @return Index of the element, or -1 if not found
 */
int list_index_of(const linked_list_t *list, const void *data);

/**
 * @brief Check if the list contains an element
 * @param list Pointer to the list
 * @param data Data to check for (uses compare function)
 * @return true if found, false otherwise
 */
bool list_contains(const linked_list_t *list, const void *data);

/* List Properties */

/**
 * @brief Get the number of elements in the list
 * @param list Pointer to the list
 * @return Number of elements
 */
size_t list_size(const linked_list_t *list);

/**
 * @brief Check if the list is empty
 * @param list Pointer to the list
 * @return true if empty, false otherwise
 */
bool list_is_empty(const linked_list_t *list);

/* List Iteration */

/**
 * @brief Apply a function to each element in the list
 * @param list Pointer to the list
 * @param func Function to apply to each element
 * @param user_data Optional user data to pass to the function
 */
void list_foreach(linked_list_t *list,
                  void (*func)(void *data, void *user_data),
                  void *user_data);

/**
 * @brief Reverse the list in place
 * @param list Pointer to the list
 */
void list_reverse(linked_list_t *list);

#endif /* LIBCDSA_LINKED_LIST_H */
