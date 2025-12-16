# libcdsa - C Data Structures and Algorithms Library

A comprehensive C library providing common data structures and algorithms with a clean, easy-to-use API.

## Features

- **Doubly Linked List**: Generic implementation with custom comparison and free functions
- Well-documented API with detailed comments
- Memory-safe with proper error handling
- Easy to integrate into any C project

## Project Structure

```
libcdsa/
├── include/
│   ├── libcdsa.h              # Main library header
│   └── libcdsa/
│       └── linked_list.h      # Linked list header
├── src/
│   └── linked_list.c          # Linked list implementation
├── examples/
│   └── linked_list_example.c  # Example usage
├── tests/                     # Unit tests (future)
├── build/                     # Build artifacts (generated)
├── Makefile                   # Build system
└── README.md                  # This file
```

## Building

### Requirements

- GCC or compatible C compiler
- Make
- C11 standard support

### Build the Library

```bash
make
```

This creates a static library at `build/lib/libcdsa.a`.

### Build Examples

```bash
make examples
```

### Run Examples

```bash
make run-examples
```

### Clean Build Artifacts

```bash
make clean
```

## Usage

### Including the Library

```c
#include "libcdsa.h"
```

### Linked List Example

```c
#include <stdio.h>
#include <stdlib.h>
#include "libcdsa.h"

/* Comparison function for integers */
int compare_ints(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}

/* Free function for heap-allocated data */
void free_int(void *data) {
    free(data);
}

int main(void) {
    /* Create a list */
    linked_list_t *list = list_create(compare_ints, free_int);

    /* Add elements */
    int *val1 = malloc(sizeof(int));
    *val1 = 42;
    list_push_back(list, val1);

    /* Get size */
    printf("List size: %zu\n", list_size(list));

    /* Access elements */
    int *front = list_front(list);
    printf("First element: %d\n", *front);

    /* Clean up */
    list_destroy(list);

    return 0;
}
```

### Compilation

To use the library in your project:

```bash
gcc -Iinclude -Lbuild/lib your_program.c -lcdsa -o your_program
```

## API Reference

### Linked List

#### Creation and Destruction

- `linked_list_t *list_create(compare_fn, free_fn)` - Create a new list
- `void list_destroy(linked_list_t *list)` - Destroy a list

#### Modification

- `bool list_push_front(list, data)` - Insert at front
- `bool list_push_back(list, data)` - Insert at back
- `bool list_insert_at(list, index, data)` - Insert at index
- `void *list_pop_front(list)` - Remove from front
- `void *list_pop_back(list)` - Remove from back
- `void *list_remove_at(list, index)` - Remove at index
- `bool list_remove(list, data)` - Remove first occurrence
- `void list_clear(list)` - Remove all elements

#### Access

- `void *list_get(list, index)` - Get element at index
- `void *list_front(list)` - Get first element
- `void *list_back(list)` - Get last element

#### Search

- `int list_index_of(list, data)` - Find index of element
- `bool list_contains(list, data)` - Check if element exists

#### Properties

- `size_t list_size(list)` - Get number of elements
- `bool list_is_empty(list)` - Check if list is empty

#### Iteration

- `void list_foreach(list, func, user_data)` - Apply function to each element
- `void list_reverse(list)` - Reverse the list in place

## Installation

To install the library system-wide:

```bash
sudo make install
```

This installs to `/usr/local` by default. To use a different prefix:

```bash
sudo make install PREFIX=/custom/path
```

To uninstall:

```bash
sudo make uninstall
```

## Future Data Structures

Planned additions:

- Dynamic Array (Vector)
- Stack
- Queue
- Binary Search Tree
- Hash Table
- Priority Queue (Heap)
- Graph

## License

This is free and unencumbered software released into the public domain.

## Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues.
