/**
 * @file test_linked_list.c
 * @brief Comprehensive test suite for linked list implementation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "libcdsa.h"

/* Test statistics */
static int tests_run = 0;
static int tests_passed = 0;
static int tests_failed = 0;

/* ANSI color codes for output */
#define COLOR_GREEN "\033[0;32m"
#define COLOR_RED "\033[0;31m"
#define COLOR_YELLOW "\033[0;33m"
#define COLOR_RESET "\033[0m"

/* Test macros */
#define TEST_START(name) \
    do { \
        printf("  Testing: %s ... ", name); \
        fflush(stdout); \
        tests_run++; \
    } while(0)

#define TEST_PASS() \
    do { \
        printf(COLOR_GREEN "PASS" COLOR_RESET "\n"); \
        tests_passed++; \
    } while(0)

#define TEST_FAIL(msg) \
    do { \
        printf(COLOR_RED "FAIL" COLOR_RESET " - %s\n", msg); \
        tests_failed++; \
    } while(0)

#define ASSERT(condition, msg) \
    do { \
        if (!(condition)) { \
            TEST_FAIL(msg); \
            return; \
        } \
    } while(0)

#define ASSERT_EQ(a, b, msg) \
    ASSERT((a) == (b), msg)

#define ASSERT_NEQ(a, b, msg) \
    ASSERT((a) != (b), msg)

#define ASSERT_NULL(ptr, msg) \
    ASSERT((ptr) == NULL, msg)

#define ASSERT_NOT_NULL(ptr, msg) \
    ASSERT((ptr) != NULL, msg)

/* Helper functions */
int compare_ints(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}

int compare_strings(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

void free_int(void *data) {
    free(data);
}

int *create_int(int value) {
    int *ptr = (int *)malloc(sizeof(int));
    if (ptr) {
        *ptr = value;
    }
    return ptr;
}

/* Callback functions for foreach test */
void count_callback(void *data, void *user_data) {
    (void)data;
    (*(int *)user_data)++;
}

void sum_callback(void *data, void *user_data) {
    (*(int *)user_data) += *(int *)data;
}

/* Test functions */

void test_list_create(void) {
    TEST_START("list_create with compare and free functions");
    linked_list_t *list = list_create(compare_ints, free_int);
    ASSERT_NOT_NULL(list, "list should not be NULL");
    ASSERT_EQ(list_size(list), 0, "new list should have size 0");
    ASSERT(list_is_empty(list), "new list should be empty");
    list_destroy(list);
    TEST_PASS();
}

void test_list_create_null_functions(void) {
    TEST_START("list_create with NULL functions");
    linked_list_t *list = list_create(NULL, NULL);
    ASSERT_NOT_NULL(list, "list should not be NULL even with NULL functions");
    ASSERT_EQ(list_size(list), 0, "new list should have size 0");
    list_destroy(list);
    TEST_PASS();
}

void test_push_back(void) {
    TEST_START("list_push_back");
    linked_list_t *list = list_create(compare_ints, free_int);

    ASSERT(list_push_back(list, create_int(10)), "push_back should succeed");
    ASSERT_EQ(list_size(list), 1, "size should be 1");
    ASSERT_EQ(*(int *)list_front(list), 10, "front should be 10");
    ASSERT_EQ(*(int *)list_back(list), 10, "back should be 10");

    ASSERT(list_push_back(list, create_int(20)), "second push_back should succeed");
    ASSERT_EQ(list_size(list), 2, "size should be 2");
    ASSERT_EQ(*(int *)list_front(list), 10, "front should still be 10");
    ASSERT_EQ(*(int *)list_back(list), 20, "back should be 20");

    list_destroy(list);
    TEST_PASS();
}

void test_push_front(void) {
    TEST_START("list_push_front");
    linked_list_t *list = list_create(compare_ints, free_int);

    ASSERT(list_push_front(list, create_int(10)), "push_front should succeed");
    ASSERT_EQ(list_size(list), 1, "size should be 1");
    ASSERT_EQ(*(int *)list_front(list), 10, "front should be 10");

    ASSERT(list_push_front(list, create_int(5)), "second push_front should succeed");
    ASSERT_EQ(list_size(list), 2, "size should be 2");
    ASSERT_EQ(*(int *)list_front(list), 5, "front should be 5");
    ASSERT_EQ(*(int *)list_back(list), 10, "back should be 10");

    list_destroy(list);
    TEST_PASS();
}

void test_pop_back(void) {
    TEST_START("list_pop_back");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);

    int *popped = (int *)list_pop_back(list);
    ASSERT_EQ(*popped, 30, "popped value should be 30");
    ASSERT_EQ(list_size(list), 2, "size should be 2");

    popped = (int *)list_pop_back(list);
    ASSERT_EQ(*popped, 20, "popped value should be 20");
    ASSERT_EQ(list_size(list), 1, "size should be 1");

    popped = (int *)list_pop_back(list);
    ASSERT_EQ(*popped, 10, "popped value should be 10");
    ASSERT_EQ(list_size(list), 0, "size should be 0");
    ASSERT(list_is_empty(list), "list should be empty");

    list_destroy(list);
    TEST_PASS();
}

void test_pop_front(void) {
    TEST_START("list_pop_front");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);

    int *popped = (int *)list_pop_front(list);
    ASSERT_EQ(*popped, 10, "popped value should be 10");
    ASSERT_EQ(list_size(list), 2, "size should be 2");

    popped = (int *)list_pop_front(list);
    ASSERT_EQ(*popped, 20, "popped value should be 20");
    ASSERT_EQ(list_size(list), 1, "size should be 1");

    list_destroy(list);
    TEST_PASS();
}

void test_pop_empty_list(void) {
    TEST_START("pop from empty list");
    linked_list_t *list = list_create(compare_ints, NULL);

    void *result = list_pop_front(list);
    ASSERT_NULL(result, "pop_front on empty list should return NULL");

    result = list_pop_back(list);
    ASSERT_NULL(result, "pop_back on empty list should return NULL");

    list_destroy(list);
    TEST_PASS();
}

void test_insert_at(void) {
    TEST_START("list_insert_at");
    linked_list_t *list = list_create(compare_ints, free_int);

    /* Insert at index 0 (empty list) */
    ASSERT(list_insert_at(list, 0, create_int(10)), "insert at 0 should succeed");
    ASSERT_EQ(list_size(list), 1, "size should be 1");
    ASSERT_EQ(*(int *)list_get(list, 0), 10, "element at 0 should be 10");

    /* Insert at end */
    ASSERT(list_insert_at(list, 1, create_int(30)), "insert at end should succeed");
    ASSERT_EQ(list_size(list), 2, "size should be 2");

    /* Insert in middle */
    ASSERT(list_insert_at(list, 1, create_int(20)), "insert in middle should succeed");
    ASSERT_EQ(list_size(list), 3, "size should be 3");
    ASSERT_EQ(*(int *)list_get(list, 0), 10, "element at 0 should be 10");
    ASSERT_EQ(*(int *)list_get(list, 1), 20, "element at 1 should be 20");
    ASSERT_EQ(*(int *)list_get(list, 2), 30, "element at 2 should be 30");

    list_destroy(list);
    TEST_PASS();
}

void test_insert_at_invalid_index(void) {
    TEST_START("list_insert_at with invalid index");
    linked_list_t *list = list_create(compare_ints, free_int);

    /* Insert at invalid index */
    int *val = create_int(10);
    ASSERT(!list_insert_at(list, 5, val), "insert at invalid index should fail");
    free(val);  /* Clean up since insert failed */

    list_destroy(list);
    TEST_PASS();
}

void test_remove_at(void) {
    TEST_START("list_remove_at");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);

    /* Remove from middle */
    int *removed = (int *)list_remove_at(list, 1);
    ASSERT_EQ(*removed, 20, "removed value should be 20");
    ASSERT_EQ(list_size(list), 2, "size should be 2");
    ASSERT_EQ(*(int *)list_get(list, 0), 10, "element at 0 should be 10");
    ASSERT_EQ(*(int *)list_get(list, 1), 30, "element at 1 should be 30");

    list_destroy(list);
    TEST_PASS();
}

void test_remove_at_invalid_index(void) {
    TEST_START("list_remove_at with invalid index");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val = 10;
    list_push_back(list, &val);

    void *result = list_remove_at(list, 5);
    ASSERT_NULL(result, "remove_at with invalid index should return NULL");
    ASSERT_EQ(list_size(list), 1, "size should still be 1");

    list_destroy(list);
    TEST_PASS();
}

void test_get(void) {
    TEST_START("list_get");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);

    ASSERT_EQ(*(int *)list_get(list, 0), 10, "get(0) should return 10");
    ASSERT_EQ(*(int *)list_get(list, 1), 20, "get(1) should return 20");
    ASSERT_EQ(*(int *)list_get(list, 2), 30, "get(2) should return 30");

    list_destroy(list);
    TEST_PASS();
}

void test_get_invalid_index(void) {
    TEST_START("list_get with invalid index");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val = 10;
    list_push_back(list, &val);

    void *result = list_get(list, 5);
    ASSERT_NULL(result, "get with invalid index should return NULL");

    list_destroy(list);
    TEST_PASS();
}

void test_front_back(void) {
    TEST_START("list_front and list_back");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);

    ASSERT_EQ(*(int *)list_front(list), 10, "front should be 10");
    ASSERT_EQ(*(int *)list_back(list), 30, "back should be 30");

    list_destroy(list);
    TEST_PASS();
}

void test_front_back_empty(void) {
    TEST_START("list_front and list_back on empty list");
    linked_list_t *list = list_create(compare_ints, NULL);

    ASSERT_NULL(list_front(list), "front of empty list should be NULL");
    ASSERT_NULL(list_back(list), "back of empty list should be NULL");

    list_destroy(list);
    TEST_PASS();
}

void test_index_of(void) {
    TEST_START("list_index_of");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);

    ASSERT_EQ(list_index_of(list, &val1), 0, "index of 10 should be 0");
    ASSERT_EQ(list_index_of(list, &val2), 1, "index of 20 should be 1");
    ASSERT_EQ(list_index_of(list, &val3), 2, "index of 30 should be 2");

    int val4 = 40;
    ASSERT_EQ(list_index_of(list, &val4), -1, "index of non-existent value should be -1");

    list_destroy(list);
    TEST_PASS();
}

void test_index_of_no_compare(void) {
    TEST_START("list_index_of without compare function");
    linked_list_t *list = list_create(NULL, NULL);

    int val = 10;
    list_push_back(list, &val);

    /* Without compare function, should return -1 */
    int result = list_index_of(list, &val);
    ASSERT_EQ(result, -1, "index_of without compare should return -1");

    list_destroy(list);
    TEST_PASS();
}

void test_contains(void) {
    TEST_START("list_contains");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);

    ASSERT(list_contains(list, &val1), "list should contain 10");
    ASSERT(list_contains(list, &val2), "list should contain 20");
    ASSERT(list_contains(list, &val3), "list should contain 30");

    int val4 = 40;
    ASSERT(!list_contains(list, &val4), "list should not contain 40");

    list_destroy(list);
    TEST_PASS();
}

void test_remove(void) {
    TEST_START("list_remove");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30, val4 = 20;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);
    list_push_back(list, &val4);  /* Duplicate 20 */

    ASSERT(list_remove(list, &val2), "remove should succeed");
    ASSERT_EQ(list_size(list), 3, "size should be 3");
    ASSERT(!list_contains(list, &val2) ||
           list_index_of(list, &val2) == 2, "first 20 should be removed");

    int val5 = 40;
    ASSERT(!list_remove(list, &val5), "remove non-existent should return false");

    list_destroy(list);
    TEST_PASS();
}

void test_clear(void) {
    TEST_START("list_clear");
    linked_list_t *list = list_create(compare_ints, free_int);

    list_push_back(list, create_int(10));
    list_push_back(list, create_int(20));
    list_push_back(list, create_int(30));

    ASSERT_EQ(list_size(list), 3, "size should be 3 before clear");

    list_clear(list);

    ASSERT_EQ(list_size(list), 0, "size should be 0 after clear");
    ASSERT(list_is_empty(list), "list should be empty after clear");
    ASSERT_NULL(list_front(list), "front should be NULL after clear");
    ASSERT_NULL(list_back(list), "back should be NULL after clear");

    /* Should be able to add after clear */
    ASSERT(list_push_back(list, create_int(40)), "push after clear should succeed");
    ASSERT_EQ(list_size(list), 1, "size should be 1 after push");

    list_destroy(list);
    TEST_PASS();
}

void test_reverse(void) {
    TEST_START("list_reverse");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30, val4 = 40;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);
    list_push_back(list, &val4);

    list_reverse(list);

    ASSERT_EQ(*(int *)list_get(list, 0), 40, "element at 0 should be 40");
    ASSERT_EQ(*(int *)list_get(list, 1), 30, "element at 1 should be 30");
    ASSERT_EQ(*(int *)list_get(list, 2), 20, "element at 2 should be 20");
    ASSERT_EQ(*(int *)list_get(list, 3), 10, "element at 3 should be 10");
    ASSERT_EQ(*(int *)list_front(list), 40, "front should be 40");
    ASSERT_EQ(*(int *)list_back(list), 10, "back should be 10");

    list_destroy(list);
    TEST_PASS();
}

void test_reverse_empty(void) {
    TEST_START("list_reverse on empty list");
    linked_list_t *list = list_create(compare_ints, NULL);

    list_reverse(list);  /* Should not crash */
    ASSERT_EQ(list_size(list), 0, "size should still be 0");

    list_destroy(list);
    TEST_PASS();
}

void test_reverse_single_element(void) {
    TEST_START("list_reverse on single element");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val = 10;
    list_push_back(list, &val);

    list_reverse(list);

    ASSERT_EQ(list_size(list), 1, "size should still be 1");
    ASSERT_EQ(*(int *)list_front(list), 10, "front should still be 10");

    list_destroy(list);
    TEST_PASS();
}

void test_foreach(void) {
    TEST_START("list_foreach");
    linked_list_t *list = list_create(compare_ints, NULL);

    int val1 = 10, val2 = 20, val3 = 30;
    list_push_back(list, &val1);
    list_push_back(list, &val2);
    list_push_back(list, &val3);

    int count = 0;
    list_foreach(list, count_callback, &count);
    ASSERT_EQ(count, 3, "foreach should visit 3 elements");

    int sum = 0;
    list_foreach(list, sum_callback, &sum);
    ASSERT_EQ(sum, 60, "sum should be 60");

    list_destroy(list);
    TEST_PASS();
}

void test_foreach_empty(void) {
    TEST_START("list_foreach on empty list");
    linked_list_t *list = list_create(compare_ints, NULL);

    int count = 0;
    list_foreach(list, count_callback, &count);
    ASSERT_EQ(count, 0, "foreach on empty list should not call callback");

    list_destroy(list);
    TEST_PASS();
}

void test_size_and_empty(void) {
    TEST_START("list_size and list_is_empty");
    linked_list_t *list = list_create(compare_ints, free_int);

    ASSERT_EQ(list_size(list), 0, "initial size should be 0");
    ASSERT(list_is_empty(list), "list should be empty initially");

    list_push_back(list, create_int(10));
    ASSERT_EQ(list_size(list), 1, "size should be 1");
    ASSERT(!list_is_empty(list), "list should not be empty");

    list_push_back(list, create_int(20));
    ASSERT_EQ(list_size(list), 2, "size should be 2");

    list_pop_front(list);
    ASSERT_EQ(list_size(list), 1, "size should be 1");

    list_pop_front(list);
    ASSERT_EQ(list_size(list), 0, "size should be 0");
    ASSERT(list_is_empty(list), "list should be empty");

    list_destroy(list);
    TEST_PASS();
}

void test_string_list(void) {
    TEST_START("string list operations");
    linked_list_t *list = list_create(compare_strings, NULL);

    list_push_back(list, "apple");
    list_push_back(list, "banana");
    list_push_back(list, "cherry");

    ASSERT_EQ(list_size(list), 3, "size should be 3");
    ASSERT(strcmp((char *)list_front(list), "apple") == 0, "front should be 'apple'");
    ASSERT(strcmp((char *)list_back(list), "cherry") == 0, "back should be 'cherry'");
    ASSERT(list_contains(list, "banana"), "list should contain 'banana'");
    ASSERT(!list_contains(list, "date"), "list should not contain 'date'");

    list_destroy(list);
    TEST_PASS();
}

void test_memory_management(void) {
    TEST_START("memory management with free function");
    linked_list_t *list = list_create(compare_ints, free_int);

    /* Add dynamically allocated integers */
    for (int i = 0; i < 100; i++) {
        list_push_back(list, create_int(i));
    }

    ASSERT_EQ(list_size(list), 100, "size should be 100");

    /* Clear should free all data */
    list_clear(list);
    ASSERT_EQ(list_size(list), 0, "size should be 0 after clear");

    /* Add more and destroy */
    for (int i = 0; i < 50; i++) {
        list_push_back(list, create_int(i));
    }

    /* Destroy should free all remaining data */
    list_destroy(list);
    TEST_PASS();
}

void test_large_list(void) {
    TEST_START("large list operations");
    linked_list_t *list = list_create(compare_ints, free_int);

    const int COUNT = 1000;

    /* Add many elements */
    for (int i = 0; i < COUNT; i++) {
        ASSERT(list_push_back(list, create_int(i)), "push should succeed");
    }

    ASSERT_EQ(list_size(list), COUNT, "size should match count");

    /* Access elements */
    for (int i = 0; i < COUNT; i += 100) {
        int *val = (int *)list_get(list, i);
        ASSERT_NOT_NULL(val, "get should return non-NULL");
        ASSERT_EQ(*val, i, "value should match index");
    }

    /* Search */
    int search = 500;
    ASSERT_EQ(list_index_of(list, &search), 500, "index should be 500");

    list_destroy(list);
    TEST_PASS();
}

void test_null_list_operations(void) {
    TEST_START("operations on NULL list");

    /* All operations should handle NULL gracefully */
    ASSERT(!list_push_back(NULL, NULL), "push_back on NULL should return false");
    ASSERT(!list_push_front(NULL, NULL), "push_front on NULL should return false");
    ASSERT_NULL(list_pop_back(NULL), "pop_back on NULL should return NULL");
    ASSERT_NULL(list_pop_front(NULL), "pop_front on NULL should return NULL");
    ASSERT_EQ(list_size(NULL), 0, "size of NULL should be 0");
    ASSERT(list_is_empty(NULL), "NULL list should be considered empty");
    ASSERT_NULL(list_front(NULL), "front of NULL should return NULL");
    ASSERT_NULL(list_back(NULL), "back of NULL should return NULL");

    /* These should not crash */
    list_destroy(NULL);
    list_clear(NULL);
    list_reverse(NULL);
    list_foreach(NULL, count_callback, NULL);

    TEST_PASS();
}

/* Test suite runner */
void run_test_suite(void) {
    printf("\n" COLOR_YELLOW "Running Linked List Test Suite" COLOR_RESET "\n\n");

    /* Creation and destruction */
    test_list_create();
    test_list_create_null_functions();

    /* Push operations */
    test_push_back();
    test_push_front();

    /* Pop operations */
    test_pop_back();
    test_pop_front();
    test_pop_empty_list();

    /* Insert and remove */
    test_insert_at();
    test_insert_at_invalid_index();
    test_remove_at();
    test_remove_at_invalid_index();
    test_remove();

    /* Access operations */
    test_get();
    test_get_invalid_index();
    test_front_back();
    test_front_back_empty();

    /* Search operations */
    test_index_of();
    test_index_of_no_compare();
    test_contains();

    /* List operations */
    test_clear();
    test_reverse();
    test_reverse_empty();
    test_reverse_single_element();
    test_foreach();
    test_foreach_empty();
    test_size_and_empty();

    /* Different data types */
    test_string_list();

    /* Edge cases and stress tests */
    test_memory_management();
    test_large_list();
    test_null_list_operations();
}

int main(void) {
    run_test_suite();

    printf("\n" COLOR_YELLOW "Test Results:" COLOR_RESET "\n");
    printf("  Total:  %d\n", tests_run);
    printf("  " COLOR_GREEN "Passed: %d" COLOR_RESET "\n", tests_passed);

    if (tests_failed > 0) {
        printf("  " COLOR_RED "Failed: %d" COLOR_RESET "\n", tests_failed);
        return 1;
    }

    printf("\n" COLOR_GREEN "All tests passed!" COLOR_RESET "\n\n");
    return 0;
}
