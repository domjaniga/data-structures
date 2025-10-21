#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

void stack_bst_init(stack_bst_t *stack) {
    stack->size = 0;
    stack->capacity = 10;  
    stack->data = (bst_node_t **)malloc(stack->capacity * sizeof(bst_node_t *));
    if (!stack->data) {
        fprintf(stderr, "Memory allocation failed for bst node stack.\n");
        exit(1);
    }
}

static void stack_bst_resize(stack_bst_t *stack) {
    stack->capacity *= 2;  
    stack->data = (bst_node_t **)realloc(stack->data, stack->capacity * sizeof(bst_node_t *));
    if (!stack->data) {
        fprintf(stderr, "Memory allocation failed for resizing bst node stack.\n");
        exit(1);
    }
}

void stack_bst_push(stack_bst_t *stack, bst_node_t *node) {
    if (stack->size == stack->capacity) {
        stack_bst_resize(stack);  
    }
    stack->data[stack->size++] = node;
}

bst_node_t *stack_bst_pop(stack_bst_t *stack) {
    if (stack->size == 0) {
        return NULL;  
    }
    return stack->data[--stack->size];
}

bst_node_t *stack_bst_top(stack_bst_t *stack) {
    if (stack->size == 0) {
        return NULL;  
    }
    return stack->data[stack->size - 1];
}

bool stack_bst_empty(stack_bst_t *stack) {
    return stack->size == 0;
}

void stack_bool_init(stack_bool_t *stack) {
    stack->size = 0;
    stack->capacity = 10;  
    stack->data = (bool *)malloc(stack->capacity * sizeof(bool));
    if (!stack->data) {
        fprintf(stderr, "Memory allocation failed for bool stack.\n");
        exit(1);
    }
}

static void stack_bool_resize(stack_bool_t *stack) {
    stack->capacity *= 2;  
    stack->data = (bool *)realloc(stack->data, stack->capacity * sizeof(bool));
    if (!stack->data) {
        fprintf(stderr, "Memory allocation failed for resizing bool stack.\n");
        exit(1);
    }
}

void stack_bool_push(stack_bool_t *stack, bool value) {
    if (stack->size == stack->capacity) {
        stack_bool_resize(stack);  
    }
    stack->data[stack->size++] = value;
}

bool stack_bool_pop(stack_bool_t *stack) {
    if (stack->size == 0) {
        return false;  
    }
    return stack->data[--stack->size];
}

bool stack_bool_top(stack_bool_t *stack) {
    if (stack->size == 0) {
        return false;  
    }
    return stack->data[stack->size - 1];
}

bool stack_bool_empty(stack_bool_t *stack) {
    return stack->size == 0;
}

