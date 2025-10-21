#include <stdbool.h>
#include <stdlib.h>

typedef struct bst_node bst_node_t;

typedef struct stack_bst {
    bst_node_t **data;  
    int size;           
    int capacity;       
} stack_bst_t;

typedef struct stack_bool {
    bool *data;         
    int size;           
    int capacity;       
} stack_bool_t;

void stack_bst_init(stack_bst_t *stack);
void stack_bst_push(stack_bst_t *stack, bst_node_t *node);
bst_node_t *stack_bst_pop(stack_bst_t *stack);
bst_node_t *stack_bst_top(stack_bst_t *stack);
bool stack_bst_empty(stack_bst_t *stack);
void stack_bool_init(stack_bool_t *stack);
void stack_bool_push(stack_bool_t *stack, bool value);
bool stack_bool_pop(stack_bool_t *stack);
bool stack_bool_top(stack_bool_t *stack);
bool stack_bool_empty(stack_bool_t *stack);
