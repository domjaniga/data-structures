/*
 * Binární vyhledávací strom — rekurzivní varianta
 *
 * S využitím datových typů ze souboru btree.h a připravených koster funkcí
 * implementujte binární vyhledávací strom pomocí rekurze.
 */

#include "btree.h"
#include <stdbool.h>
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
 * Funkci implementujte rekurzivně bez použité vlastních pomocných funkcí. */
bool bst_search(bst_node_t *tree, char key, bst_node_content_t **value)
{
    if (!tree) return false;
    if (key < tree->key) return(bst_search(tree->left, key, value));
    if (key > tree->key) return(bst_search(tree->right, key, value));
    if (value) *value = &(tree->content);
    return true;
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
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_insert(bst_node_t **tree, char key, bst_node_content_t value)
{
    if (!tree) return;
    
    if (!(*tree)) {
        bst_node_t *new = malloc(sizeof(bst_node_t));


        if (!new) return;  // Check for memory allocation failure

        (*new).key = key;
        (*new).content = value;
        (*new).left = NULL;
        (*new).right = NULL;

        *tree = new;
        return;
    }  // If the tree is empty create a new node

    if (key == (*tree)->key) {
        (*tree)->content = value;
        return;
    }  // Key already exists replace the value

    if (key > (*tree)->key) {
        bst_insert(&(*tree)->right, key, value);
    }  // If the key is larger than the current move right
    else {
        bst_insert(&(*tree)->left, key, value);
    }  // If the key is smaller than the current move left
}

/*
 * Pomocná funkce která nahradí uzel nejpravějším potomkem.
 *
 * Klíč a hodnota uzlu target budou nahrazeny klíčem a hodnotou nejpravějšího
 * uzlu podstromu tree. Nejpravější potomek bude odstraněný. Funkce korektně
 * uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkce předpokládá, že hodnota tree není NULL.
 *
 * Tato pomocná funkce bude využitá při implementaci funkce bst_delete.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_replace_by_rightmost(bst_node_t *target, bst_node_t **tree)
{
    if ((*tree)->right != NULL) {
        bst_replace_by_rightmost(target, &(*tree)->right);
        return;
    }  // While the right child is not NULL recursively call the function
    
    else {
        // Replace the target node with the rightmost node
        target->content = (*tree)->content;
        target->key = (*tree)->key;

        bst_node_t *temp = *tree;
        *tree = (*tree)->left;
        free(temp);
        temp = NULL;
    }  // Found the rightmost node, replace the target node and
       // free the rightmost node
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
 * Funkci implementujte rekurzivně pomocí bst_replace_by_rightmost a bez
 * použití vlastních pomocných funkcí.
 */
void bst_delete(bst_node_t **tree, char key)
{
    if (!*tree) return;  // Checks for an empty tree

    if (key < (*tree)->key) {
        bst_delete(&(*tree)->left, key);
    }  // If the key is smaller than the current move left

    else if (key > (*tree)->key) {
        bst_delete(&(*tree)->right, key);
    }  // If the key is larger than the current move right

    else {
        if ((*tree)->left == NULL) {
            bst_node_t *temp = *tree;
            *tree = (*tree)->right;

            if (temp) {
                free(temp->content.value);
                free(temp);
                temp = NULL;
            }
        }  // Node only has a right child or is a leaf

        else if ((*tree)->right == NULL) {
            bst_node_t *temp = *tree;
            *tree = (*tree)->left;

            free(temp->content.value);
            free(temp);
            temp = NULL;
        }  // Node only has a left child or is a leaf

        else {
            bst_replace_by_rightmost(*tree, &(*tree)->left);
        }  // Node has both children nodes, replace with the right most 
    }  // Key found
}

/*
 * Zrušení celého stromu.
 *
 * Po zrušení se celý strom bude nacházet ve stejném stavu jako po
 * inicializaci. Funkce korektně uvolní všechny alokované zdroje rušených
 * uzlů.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_dispose(bst_node_t **tree)
{
    if (!tree || !(*tree)) return;  // Check for an empty tree or a NULL pointer

    if ((*tree)->left) {
        bst_dispose(&((*tree)->left));
    }  // If the left child exists recursively call the function

    if ((*tree)->right) {
        bst_dispose(&((*tree)->right));
    }  // If the right child exists recursively call the function

    bst_delete(tree, (*tree)->key);
}

/*
 * Preorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_preorder(bst_node_t *tree, bst_items_t *items)
{
    if (!tree) {
        return;
    }

    bst_add_node_to_items(tree, items);  // Traverse the root
    bst_preorder(tree->left, items);  // Recursively traverse the left child
    bst_preorder(tree->right, items);  // Recursively traverse the right child
}

/*
 * Inorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_inorder(bst_node_t *tree, bst_items_t *items)
{
    if (!tree) {
        return;
    }

    bst_inorder(tree->left, items);  // Recursively traverse the left child
    bst_add_node_to_items(tree, items);  // Traverse the root
    bst_inorder(tree->right, items);  // Recursively traverse the right child
}

/*
 * Postorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_postorder(bst_node_t *tree, bst_items_t *items)
{
    if (!tree) {
        return;
    }

    bst_postorder(tree->left, items);  // Recursively Traverse the left child
    bst_postorder(tree->right, items);  // Recursively Traverse the right child
    bst_add_node_to_items(tree, items);  // Traverse the root
}
