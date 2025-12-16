# Makefile for libcdsa - C Data Structures and Algorithms Library

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11 -O2 -Iinclude
DEBUG_FLAGS = -g -DDEBUG
AR = ar
ARFLAGS = rcs

# Directories
SRC_DIR = src
INCLUDE_DIR = include
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
LIB_DIR = $(BUILD_DIR)/lib
BIN_DIR = $(BUILD_DIR)/bin
EXAMPLES_DIR = examples
TESTS_DIR = tests

# Library name
LIB_NAME = libcdsa
STATIC_LIB = $(LIB_DIR)/$(LIB_NAME).a

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

# Example files
EXAMPLE_SOURCES = $(wildcard $(EXAMPLES_DIR)/*.c)
EXAMPLE_BINS = $(patsubst $(EXAMPLES_DIR)/%.c,$(BIN_DIR)/%,$(EXAMPLE_SOURCES))

# Test files
TEST_SOURCES = $(wildcard $(TESTS_DIR)/*.c)
TEST_BINS = $(patsubst $(TESTS_DIR)/%.c,$(BIN_DIR)/%,$(TEST_SOURCES))

# Default target
.PHONY: all
all: $(STATIC_LIB)

# Create necessary directories
$(OBJ_DIR) $(LIB_DIR) $(BIN_DIR):
	mkdir -p $@

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Create static library
$(STATIC_LIB): $(OBJECTS) | $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^
	@echo "Static library created: $@"

# Build examples
.PHONY: examples
examples: $(STATIC_LIB) $(EXAMPLE_BINS)

$(BIN_DIR)/%: $(EXAMPLES_DIR)/%.c $(STATIC_LIB) | $(BIN_DIR)
	$(CC) $(CFLAGS) $< -L$(LIB_DIR) -lcdsa -o $@
	@echo "Example built: $@"

# Run examples
.PHONY: run-examples
run-examples: examples
	@for example in $(EXAMPLE_BINS); do \
		echo "\n=== Running $$example ===" ; \
		$$example ; \
	done

# Build tests
.PHONY: tests
tests: $(STATIC_LIB) $(TEST_BINS)

$(BIN_DIR)/test_%: $(TESTS_DIR)/test_%.c $(STATIC_LIB) | $(BIN_DIR)
	$(CC) $(CFLAGS) $< -L$(LIB_DIR) -lcdsa -o $@
	@echo "Test built: $@"

# Run tests
.PHONY: run-tests
run-tests: tests
	@for test in $(TEST_BINS); do \
		echo "\n=== Running $$test ===" ; \
		$$test || exit 1 ; \
	done

# Debug build
.PHONY: debug
debug: CFLAGS += $(DEBUG_FLAGS)
debug: clean all

# Clean build artifacts
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
	@echo "Build artifacts cleaned"

# Install library (optional)
PREFIX ?= /usr/local
.PHONY: install
install: $(STATIC_LIB)
	install -d $(PREFIX)/lib
	install -m 644 $(STATIC_LIB) $(PREFIX)/lib
	install -d $(PREFIX)/include/libcdsa
	install -m 644 $(INCLUDE_DIR)/libcdsa.h $(PREFIX)/include
	install -m 644 $(INCLUDE_DIR)/libcdsa/*.h $(PREFIX)/include/libcdsa
	@echo "Library installed to $(PREFIX)"

# Uninstall library
.PHONY: uninstall
uninstall:
	rm -f $(PREFIX)/lib/$(LIB_NAME).a
	rm -f $(PREFIX)/include/libcdsa.h
	rm -rf $(PREFIX)/include/libcdsa
	@echo "Library uninstalled from $(PREFIX)"

# Help
.PHONY: help
help:
	@echo "libcdsa - C Data Structures and Algorithms Library"
	@echo ""
	@echo "Targets:"
	@echo "  all           - Build the static library (default)"
	@echo "  examples      - Build example programs"
	@echo "  run-examples  - Build and run all examples"
	@echo "  tests         - Build test programs"
	@echo "  run-tests     - Build and run all tests"
	@echo "  debug         - Build with debug symbols"
	@echo "  clean         - Remove build artifacts"
	@echo "  install       - Install library to system (PREFIX=/usr/local)"
	@echo "  uninstall     - Uninstall library from system"
	@echo "  help          - Show this help message"
