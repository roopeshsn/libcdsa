/**
 * @file linked_list_example.c
 * @brief Example usage of the linked list implementation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "libcdsa.h"

/* Comparison function for integers */
int compare_ints(const void *a, const void *b) {
    int int_a = *(const int *)a;
    int int_b = *(const int *)b;
    return int_a - int_b;
}

/* Comparison function for strings */
int compare_strings(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

/* Free function for dynamically allocated integers */
void free_int(void *data) {
    free(data);
}

/* Print function for integers */
void print_int(void *data, void *user_data) {
    (void)user_data;  /* Unused */
    printf("%d ", *(int *)data);
}

/* Print function for strings */
void print_string(void *data, void *user_data) {
    (void)user_data;  /* Unused */
    printf("%s ", (char *)data);
}

/* Helper to create an integer on the heap */
int *create_int(int value) {
    int *ptr = (int *)malloc(sizeof(int));
    if (ptr) {
        *ptr = value;
    }
    return ptr;
}

void example_integer_list(void) {
    printf("=== Integer List Example ===\n");

    /* Create a list for integers */
    linked_list_t *list = list_create(compare_ints, free_int);
    if (!list) {
        fprintf(stderr, "Failed to create list\n");
        return;
    }

    /* Add some integers */
    printf("Adding integers: 10, 20, 30, 40, 50\n");
    list_push_back(list, create_int(10));
    list_push_back(list, create_int(20));
    list_push_back(list, create_int(30));
    list_push_back(list, create_int(40));
    list_push_back(list, create_int(50));

    printf("List contents: ");
    list_foreach(list, print_int, NULL);
    printf("\n");
    printf("List size: %zu\n", list_size(list));

    /* Insert at specific position */
    printf("\nInserting 25 at index 2\n");
    list_insert_at(list, 2, create_int(25));
    printf("List contents: ");
    list_foreach(list, print_int, NULL);
    printf("\n");

    /* Add to front */
    printf("\nAdding 5 to front\n");
    list_push_front(list, create_int(5));
    printf("List contents: ");
    list_foreach(list, print_int, NULL);
    printf("\n");

    /* Get elements */
    printf("\nFirst element: %d\n", *(int *)list_front(list));
    printf("Last element: %d\n", *(int *)list_back(list));
    printf("Element at index 3: %d\n", *(int *)list_get(list, 3));

    /* Search */
    int search_value = 25;
    int index = list_index_of(list, &search_value);
    printf("\nIndex of %d: %d\n", search_value, index);
    printf("Contains %d: %s\n", search_value,
           list_contains(list, &search_value) ? "yes" : "no");

    /* Remove elements */
    printf("\nRemoving from front: %d\n", *(int *)list_pop_front(list));
    printf("Removing from back: %d\n", *(int *)list_pop_back(list));
    printf("List contents: ");
    list_foreach(list, print_int, NULL);
    printf("\n");

    /* Reverse */
    printf("\nReversing list\n");
    list_reverse(list);
    printf("List contents: ");
    list_foreach(list, print_int, NULL);
    printf("\n");

    /* Clean up */
    list_destroy(list);
    printf("\nList destroyed\n");
}

void example_string_list(void) {
    printf("\n=== String List Example ===\n");

    /* Create a list for strings (no free function needed for string literals) */
    linked_list_t *list = list_create(compare_strings, NULL);
    if (!list) {
        fprintf(stderr, "Failed to create list\n");
        return;
    }

    /* Add some strings */
    printf("Adding fruits: apple, banana, cherry, date, elderberry\n");
    list_push_back(list, "apple");
    list_push_back(list, "banana");
    list_push_back(list, "cherry");
    list_push_back(list, "date");
    list_push_back(list, "elderberry");

    printf("List contents: ");
    list_foreach(list, print_string, NULL);
    printf("\n");
    printf("List size: %zu\n", list_size(list));

    /* Search */
    const char *search = "cherry";
    printf("\nSearching for '%s': %s\n", search,
           list_contains(list, search) ? "found" : "not found");

    /* Remove specific element */
    printf("\nRemoving 'banana'\n");
    list_remove(list, "banana");
    printf("List contents: ");
    list_foreach(list, print_string, NULL);
    printf("\n");

    /* Check if empty */
    printf("\nIs list empty? %s\n", list_is_empty(list) ? "yes" : "no");

    /* Clear all elements */
    printf("\nClearing all elements\n");
    list_clear(list);
    printf("Is list empty? %s\n", list_is_empty(list) ? "yes" : "no");
    printf("List size: %zu\n", list_size(list));

    /* Clean up */
    list_destroy(list);
    printf("\nList destroyed\n");
}

int main(void) {
    example_integer_list();
    example_string_list();
    return 0;
}
