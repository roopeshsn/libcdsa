/**
 * @file linked_list.c
 * @brief Implementation of doubly linked list
 */

#include "libcdsa/linked_list.h"
#include <stdlib.h>
#include <string.h>

/* Helper Functions */

/**
 * @brief Create a new list node
 * @param data Pointer to the data
 * @return Pointer to the new node, or NULL on failure
 */
static list_node_t *list_node_create(void *data) {
    list_node_t *node = (list_node_t *)malloc(sizeof(list_node_t));
    if (!node) {
        return NULL;
    }

    node->data = data;
    node->next = NULL;
    node->prev = NULL;

    return node;
}

/**
 * @brief Get the node at a specific index
 * @param list Pointer to the list
 * @param index Index to get
 * @return Pointer to the node, or NULL if index is out of bounds
 */
static list_node_t *list_get_node(const linked_list_t *list, size_t index) {
    if (!list || index >= list->size) {
        return NULL;
    }

    list_node_t *current;

    /* Optimize by starting from the closer end */
    if (index < list->size / 2) {
        /* Start from head */
        current = list->head;
        for (size_t i = 0; i < index; i++) {
            current = current->next;
        }
    } else {
        /* Start from tail */
        current = list->tail;
        for (size_t i = list->size - 1; i > index; i--) {
            current = current->prev;
        }
    }

    return current;
}

/* List Creation and Destruction */

linked_list_t *list_create(int (*compare)(const void *, const void *),
                           void (*free_data)(void *)) {
    linked_list_t *list = (linked_list_t *)malloc(sizeof(linked_list_t));
    if (!list) {
        return NULL;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    list->compare = compare;
    list->free_data = free_data;

    return list;
}

void list_destroy(linked_list_t *list) {
    if (!list) {
        return;
    }

    list_clear(list);
    free(list);
}

/* List Modification */

bool list_push_front(linked_list_t *list, void *data) {
    if (!list) {
        return false;
    }

    list_node_t *node = list_node_create(data);
    if (!node) {
        return false;
    }

    if (list->size == 0) {
        list->head = node;
        list->tail = node;
    } else {
        node->next = list->head;
        list->head->prev = node;
        list->head = node;
    }

    list->size++;
    return true;
}

bool list_push_back(linked_list_t *list, void *data) {
    if (!list) {
        return false;
    }

    list_node_t *node = list_node_create(data);
    if (!node) {
        return false;
    }

    if (list->size == 0) {
        list->head = node;
        list->tail = node;
    } else {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
    }

    list->size++;
    return true;
}

bool list_insert_at(linked_list_t *list, size_t index, void *data) {
    if (!list || index > list->size) {
        return false;
    }

    /* Special cases */
    if (index == 0) {
        return list_push_front(list, data);
    }
    if (index == list->size) {
        return list_push_back(list, data);
    }

    list_node_t *new_node = list_node_create(data);
    if (!new_node) {
        return false;
    }

    list_node_t *current = list_get_node(list, index);
    if (!current) {
        free(new_node);
        return false;
    }

    /* Insert before current */
    new_node->next = current;
    new_node->prev = current->prev;
    current->prev->next = new_node;
    current->prev = new_node;

    list->size++;
    return true;
}

void *list_pop_front(linked_list_t *list) {
    if (!list || list->size == 0) {
        return NULL;
    }

    list_node_t *node = list->head;
    void *data = node->data;

    if (list->size == 1) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->head = node->next;
        list->head->prev = NULL;
    }

    list->size--;
    free(node);

    return data;
}

void *list_pop_back(linked_list_t *list) {
    if (!list || list->size == 0) {
        return NULL;
    }

    list_node_t *node = list->tail;
    void *data = node->data;

    if (list->size == 1) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->tail = node->prev;
        list->tail->next = NULL;
    }

    list->size--;
    free(node);

    return data;
}

void *list_remove_at(linked_list_t *list, size_t index) {
    if (!list || index >= list->size) {
        return NULL;
    }

    /* Special cases */
    if (index == 0) {
        return list_pop_front(list);
    }
    if (index == list->size - 1) {
        return list_pop_back(list);
    }

    list_node_t *node = list_get_node(list, index);
    if (!node) {
        return NULL;
    }

    void *data = node->data;

    /* Remove node from chain */
    node->prev->next = node->next;
    node->next->prev = node->prev;

    list->size--;
    free(node);

    return data;
}

bool list_remove(linked_list_t *list, const void *data) {
    if (!list || !list->compare || list->size == 0) {
        return false;
    }

    list_node_t *current = list->head;
    size_t index = 0;

    while (current) {
        if (list->compare(current->data, data) == 0) {
            void *removed_data = list_remove_at(list, index);
            if (list->free_data && removed_data) {
                list->free_data(removed_data);
            }
            return true;
        }
        current = current->next;
        index++;
    }

    return false;
}

void list_clear(linked_list_t *list) {
    if (!list) {
        return;
    }

    list_node_t *current = list->head;
    while (current) {
        list_node_t *next = current->next;

        if (list->free_data && current->data) {
            list->free_data(current->data);
        }

        free(current);
        current = next;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

/* List Access */

void *list_get(const linked_list_t *list, size_t index) {
    list_node_t *node = list_get_node(list, index);
    return node ? node->data : NULL;
}

void *list_front(const linked_list_t *list) {
    if (!list || !list->head) {
        return NULL;
    }
    return list->head->data;
}

void *list_back(const linked_list_t *list) {
    if (!list || !list->tail) {
        return NULL;
    }
    return list->tail->data;
}

/* List Search */

int list_index_of(const linked_list_t *list, const void *data) {
    if (!list || !list->compare) {
        return -1;
    }

    list_node_t *current = list->head;
    int index = 0;

    while (current) {
        if (list->compare(current->data, data) == 0) {
            return index;
        }
        current = current->next;
        index++;
    }

    return -1;
}

bool list_contains(const linked_list_t *list, const void *data) {
    return list_index_of(list, data) != -1;
}

/* List Properties */

size_t list_size(const linked_list_t *list) {
    return list ? list->size : 0;
}

bool list_is_empty(const linked_list_t *list) {
    return !list || list->size == 0;
}

/* List Iteration */

void list_foreach(linked_list_t *list,
                  void (*func)(void *data, void *user_data),
                  void *user_data) {
    if (!list || !func) {
        return;
    }

    list_node_t *current = list->head;
    while (current) {
        func(current->data, user_data);
        current = current->next;
    }
}

void list_reverse(linked_list_t *list) {
    if (!list || list->size <= 1) {
        return;
    }

    list_node_t *current = list->head;
    list_node_t *temp = NULL;

    /* Swap next and prev for all nodes */
    while (current) {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }

    /* Swap head and tail */
    temp = list->head;
    list->head = list->tail;
    list->tail = temp;
}
