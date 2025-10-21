/*
 * Binární vyhledávací strom — iterativní varianta
 *
 * S využitím datových typů ze souboru btree.h, zásobníku ze souboru stack.h
 * a připravených koster funkcí implementujte binární vyhledávací
 * strom bez použití rekurze.
 */

#include <stdbool.h>
#include "btree.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * Inicializace stromu.
 *
 * Uživatel musí zajistit, že inicializace se nebude opakovaně volat nad
 * inicializovaným stromem. V opačném případě může dojít k úniku paměti (memory
 * leak). Protože neinicializovaný ukazatel má nedefinovanou hodnotu, není
 * možné toto detekovat ve funkci.
 */
void bst_init(bst_node_t **tree)
{
    *tree = NULL;
}

/*
 * Vyhledání uzlu v stromu.
 *
 * V případě úspěchu vrátí funkce hodnotu true a do proměnné value zapíše
 * ukazatel na obsah daného uzlu. V opačném případě funkce vrátí hodnotu false a proměnná
 * value zůstává nezměněná.
 *
 * Funkci implementujte iterativně bez použité vlastních pomocných funkcí.
 */
bool bst_search(bst_node_t *tree, char key, bst_node_content_t **value)
{
    if (!tree) return false;  // Check for empty tree

    while (tree) {
        if (key == tree->key) {
            if (value) {
                *value = &tree->content;
            }
            return true;  // Node was found
        }

        if (key > tree->key) {
            tree = tree->right;
        }  // If the key is larger than the current nodes key move right

        else {
            tree = tree->left;
        }  // If the key is smaller than the current nodes key move left
    }

    // Loop ended with no return => node with the given key was not found
    return false;
}

/*
 * Vložení uzlu do stromu.
 *
 * Pokud uzel se zadaným klíče už ve stromu existuje, nahraďte jeho hodnotu.
 * Jinak vložte nový listový uzel.
 *
 * Výsledný strom musí splňovat podmínku vyhledávacího stromu — levý podstrom
 * uzlu obsahuje jenom menší klíče, pravý větší.
 *
 * Funkci implementujte iterativně bez použití vlastních pomocných funkcí.
 */
void bst_insert(bst_node_t **tree, char key, bst_node_content_t value)
{
    while (tree) {
        if (!(*tree)) {
            bst_node_t *new = malloc(sizeof(bst_node_t));
            if (!new) return;

            new->key = key;
            new->content = value;
            new->left = NULL;
            new->right = NULL;
            
            *tree = new;
            return;
        }  // Add a new node

        else if (key == (*tree)->key) {
            free((*tree)->content.value);  // Free the old content
            (*tree)->content = value;
            return;
        }  // If the node exists replace the content

        else if (key < (*tree)->key) {
            tree = &(*tree)->left;
        }  // If the key is smaller than the current node key move left

        else {
            tree = &(*tree)->right;
        }  // If the key is larger than the current node key move right
    }  // Iterate through the tree while the current node is not NULL
}

/*
 * Pomocná funkce která nahradí uzel nejpravějším potomkem.
 *
 * Klíč a hodnota uzlu target budou nahrazené klíčem a hodnotou nejpravějšího
 * uzlu podstromu tree. Nejpravější potomek bude odstraněný. Funkce korektně
 * uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkce předpokládá, že hodnota tree není NULL.
 *
 * Tato pomocná funkce bude využita při implementaci funkce bst_delete.
 *
 * Funkci implementujte iterativně bez použití vlastních pomocných funkcí.
 */
void bst_replace_by_rightmost(bst_node_t *target, bst_node_t **tree)
{
    bst_node_t *delete;
    
    while ((*tree)->right != NULL) {
        tree = &(*tree)->right;
    }  // Move to the right most
    
    delete = *tree;
    
    free(target->content.value);  // Free the old content
    
    // Set targets key and content
    target->key = delete->key;
    target->content = delete->content;
    
    if (delete->left) {
        *tree = delete->left;
    }  // If the rightmost node has a left child reattach it correctly

    else {
        *tree = NULL;
    }
    
    free(delete);
}

/*
 * Odstranění uzlu ze stromu.
 *
 * Pokud uzel se zadaným klíčem neexistuje, funkce nic nedělá.
 * Pokud má odstraněný uzel jeden podstrom, zdědí ho rodič odstraněného uzlu.
 * Pokud má odstraněný uzel oba podstromy, je nahrazený nejpravějším uzlem
 * levého podstromu. Nejpravější uzel nemusí být listem.
 *
 * Funkce korektně uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkci implementujte iterativně pomocí bst_replace_by_rightmost a bez
 * použití vlastních pomocných funkcí.
 */
void bst_delete(bst_node_t **tree, char key)
{
     while (*tree) {
        if (key == (*tree)->key) {
            if (!(*tree)->right && !(*tree)->left) {
                free((*tree)->content.value);  // Free the content
                free(*tree);
                (*tree) = NULL;
            }  // Node doesn't have any children

            else if ((*tree)->left && !(*tree)->right) {
                bst_node_t *temp = (*tree);
                (*tree) = (*tree)->left;
                free(temp->content.value);  // Free the content
                free(temp);
            }  // Node only has a left subtree

            else if ((*tree)->right && !(*tree)->left){
                bst_node_t *temp = (*tree);
                (*tree) = (*tree)->right;
                free(temp->content.value);  // Free the content
                free(temp);
            }  // Node only has a right subtree

            else {
                bst_replace_by_rightmost((*tree), &(*tree)->left);
            }

            return;
        }  // Node was found delete the node

        else if (key < (*tree)->key) {
            tree = &(*tree)->left;
        }  // If the key is smaller than the current nodes key move left

        else {
            tree = &(*tree)->right;
        }  // If the key is larger than the current nodes key move right
    }
}

/*
 * Zrušení celého stromu.
 *
 * Po zrušení se celý strom bude nacházet ve stejném stavu jako po
 * inicializaci. Funkce korektně uvolní všechny alokované zdroje rušených
 * uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_dispose(bst_node_t **tree)
{
     if (!(*tree)) return;
    
    // Create and initialize a stack
    stack_bst_t stack;
    stack_bst_init(&stack);

    stack_bst_push(&stack, *tree);  // Push the root node to the stack

    while (!stack_bst_empty(&stack)) {
        bst_node_t *top = stack_bst_pop(&stack);  // Variable to keep track of the top
                                                  // node from the stack

        if (top->left) {
            stack_bst_push(&stack, top->left);
        }  // If the top node has a left child node push it to the stack
           // to be freed in the next iteration

        if (top->right) {
            stack_bst_push(&stack, top->right);
        }  // If the top node has a right child node push it to the stack
           // to be freed in the next iteration

        free(top->content.value);  // Free the content
        free(top);
    }  // Free nodes until the stack is empty

    *tree = NULL;
}

/*
 * Pomocná funkce pro iterativní preorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu.
 * Nad zpracovanými uzly zavolá bst_add_node_to_items a uloží je do zásobníku uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_preorder(bst_node_t *tree, stack_bst_t *to_visit, bst_items_t *items)
{
    while (tree) {
        stack_bst_push(to_visit, tree);  // Push the node to the stack
        // bst_add_node_to_items(tree, items);  // Traverse the node

        tree = tree->left;
    }  // Traverse the left subtree, loop while the current node is not NULL
}

/*
 * Preorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_preorder a
 * zásobníku uzlů a bez použití vlastních pomocných funkcí.
 */
void bst_preorder(bst_node_t *tree, bst_items_t *items)
{
    if (!tree) return;  // Check for empty tree

    // Create and initialize a stack
    stack_bst_t stack;
    stack_bst_init(&stack);

    bst_leftmost_preorder(tree, &stack, items);  // Traverse the left subtree

    while (!stack_bst_empty(&stack)) {
        bst_node_t *top = stack_bst_pop(&stack);  // Variable to keep track of the top
                                                  // node from the stack

        if (top->right) {
            bst_leftmost_preorder(top->right, &stack, items);
        }  // If the current node has a right child node traverse the left
           // subtree of the right child
    }
}

/*
 * Pomocná funkce pro iterativní inorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu a ukládá uzly do
 * zásobníku uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_inorder(bst_node_t *tree, stack_bst_t *to_visit)
{
    while (tree) {
        stack_bst_push(to_visit, tree);  // Push the node to the stack
        tree = tree->left;
    }  // Traverse the left subtree, loop while the current node is not NULL
}

/*
 * Inorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_inorder a
 * zásobníku uzlů a bez použití vlastních pomocných funkcí.
 */
void bst_inorder(bst_node_t *tree, bst_items_t *items)
{
    if (!tree) return;  // Check for empty tree

    // Create and initialize a stack
    stack_bst_t stack;
    stack_bst_init(&stack);

    bst_leftmost_inorder(tree, &stack);  // Traverse the left subtree

    while (!stack_bst_empty(&stack)) {
        bst_node_t *top = stack_bst_pop(&stack);  // Variable to keep track of the top
                                                  // node from the stack

        // bst_add_node_to_items(top, items);  // Traverse the node

        if (top->right) {
            bst_leftmost_inorder(top->right, &stack);
        }  // If the current node has a right child node traverse the left
           // subtree of the right child
    }
}

/*
 * Pomocná funkce pro iterativní postorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu a ukládá uzly do
 * zásobníku uzlů. Do zásobníku bool hodnot ukládá informaci, že uzel
 * byl navštíven poprvé.
 *
 * Funkci implementujte iterativně pomocí zásobníku uzlů a bool hodnot a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_postorder(bst_node_t *tree, stack_bst_t *to_visit,
                            stack_bool_t *first_visit)
{
    while (tree) {
        stack_bst_push(to_visit, tree);  // Push the node to the stack
        stack_bool_push(first_visit, true);  // Push the bool value to the stack
        tree = tree->left;
    }  // Traverse the left subtree, loop while the current node is not NULL
}

/*
 * Postorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_postorder a
 * zásobníku uzlů a bool hodnot a bez použití vlastních pomocných funkcí.
 */
void bst_postorder(bst_node_t *tree, bst_items_t *items)
{
    if (!tree) return;  // Check for empty tree
    
    bool from_left;  // Variable to keep track of the direction from which the node was visited
    
    // Create and initialize a stack
    stack_bst_t stack;
    stack_bst_init(&stack);

    // Create and initialize a stack for bool values
    stack_bool_t first_visit;
    stack_bool_init(&first_visit);

    bst_leftmost_postorder(tree, &stack, &first_visit);  // Traverse the left subtree
    

    while (!stack_bst_empty(&stack)) {
        bst_node_t *top = stack_bst_top(&stack);  // Variable to keep track of the top
                                                  // node from the stack
        
        from_left = stack_bool_top(&first_visit);  // Variable to keep track of the direction
                                                   // from which the node was visited
        
        stack_bool_pop(&first_visit);

        if (from_left) {
            stack_bool_push(&first_visit, false);
            bst_leftmost_postorder(top->right, &stack, &first_visit);
        }  // If the node was visited from the left it goes right
        else {
            stack_bst_pop(&stack);
            // bst_add_node_to_items(top, items);  // Traverse the node
        }  // If the node was visited from the right traverse the node and pop
           // it from the stack
    }
}


