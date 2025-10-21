#include <stdio.h>

typedef struct bst_node_content {
    void *value;
} bst_node_content_t;

// Uzol stromu
typedef struct bst_node {
    char key;               // kľúč
    int value;              // hodnota
    struct bst_node *left;  // ľavý potomok
    struct bst_node *right; // pravý potomok
    struct bst_node_content content;
} bst_node_t;

typedef struct bst_items {
    char *keys;
    size_t size;
    size_t capacity;
} bst_items_t;

void bst_init(bst_node_t **tree);
bool bst_search(bst_node_t *tree, char key, bst_node_content_t **value);
void bst_insert(bst_node_t **tree, char key, bst_node_content_t value);
void bst_replace_by_rightmost(bst_node_t *target, bst_node_t **tree);
void bst_delete(bst_node_t **tree, char key);
void bst_dispose(bst_node_t **tree);
void bst_preorder(bst_node_t *tree, bst_items_t *items);
void bst_inorder(bst_node_t *tree, bst_items_t *items);
void bst_postorder(bst_node_t *tree, bst_items_t *items);
