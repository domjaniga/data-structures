/*
 * Tabulka s rozptýlenými položkami
 *
 * S využitím datových typů ze souboru hashtable.h a připravených koster
 * funkcí implementujte tabulku s rozptýlenými položkami s explicitně
 * zretězenými synonymy.
 *
 * Při implementaci uvažujte velikost tabulky HT_SIZE.
 */

#include "hashtable.h"
#include <stdlib.h>
#include <string.h>

int HT_SIZE = MAX_HT_SIZE;

/*
 * Rozptylovací funkce která přidělí zadanému klíči index z intervalu
 * <0,HT_SIZE-1>. Ideální rozptylovací funkce by měla rozprostírat klíče
 * rovnoměrně po všech indexech. Zamyslete sa nad kvalitou zvolené funkce.
 */
int get_hash(char *key) {
  int result = 1;
  int length = strlen(key);
  for (int i = 0; i < length; i++) {
    result += key[i];
  }
  return (result % HT_SIZE);
}

/*
 * Inicializace tabulky — zavolá sa před prvním použitím tabulky.
 */
void ht_init(ht_table_t *table) {
    for (int index = 0; index < HT_SIZE; index++) {
        (*table)[index] = NULL;
    }
}

/*
 * Vyhledání prvku v tabulce.
 *
 * V případě úspěchu vrací ukazatel na nalezený prvek; v opačném případě vrací
 * hodnotu NULL.
 */
ht_item_t *ht_search(ht_table_t *table, char *key) {
    int hash = get_hash(key);  // Get the hash for the key
    ht_item_t *current = (*table)[hash];

    while (current != NULL) {
        if (current->key == key) {
            return current;
        }  // Found the key

        current = current->next;
    }  // Iterate over the table

    return NULL;  // Key was not found
}

/*
 * Vložení nového prvku do tabulky.
 *
 * Pokud prvek s daným klíčem už v tabulce existuje, nahraďte jeho hodnotu.
 *
 * Při implementaci využijte funkci ht_search. Pri vkládání prvku do seznamu
 * synonym zvolte nejefektivnější možnost a vložte prvek na začátek seznamu.
 */
void ht_insert(ht_table_t *table, char *key, float value) {
    ht_item_t *item = ht_search(table, key);

    if (item) {
        item->value = value;
        return;
    }  // If an item with this key already exists update the value

    int hash = get_hash(key);  // Get the hash for the key

    ht_item_t *new_item = (ht_item_t *) malloc(sizeof(ht_item_t));  // Allocate memory for the new item

    if (!new_item) return;  // Check for allocation failure

    new_item->key = key;
    new_item->value = value;

    new_item->next = (*table)[hash];  // Link the first item of the list to the new item
    (*table)[hash] = new_item;
}

/*
 * Získání hodnoty z tabulky.
 *
 * V případě úspěchu vrací funkce ukazatel na hodnotu prvku, v opačném
 * případě hodnotu NULL.
 *
 * Při implementaci využijte funkci ht_search.
 */
float *ht_get(ht_table_t *table, char *key) {
    ht_item_t *item = ht_search(table, key);

    if (item) {
        return &item->value;
    }

    return NULL;
}

/*
 * Smazání prvku z tabulky.
 *
 * Funkce korektně uvolní všechny alokované zdroje přiřazené k danému prvku.
 * Pokud prvek neexistuje, funkce nedělá nic.
 *
 * Při implementaci NEPOUŽÍVEJTE funkci ht_search.
 */
void ht_delete(ht_table_t *table, char *key) {
    int hash = get_hash(key);  // Get the hash index for the key
    
    ht_item_t *current = (*table)[hash];
    ht_item_t *previous = NULL;

    while (current) {
        if (current->key == key) {
            if (previous == NULL) {
                (*table)[hash] = current->next;
            }  // Deleting the first node set the next node as the first node

            else {
                previous->next = current->next;
            }  // Deleting a node in the middle/end properly reattach the pointers
            
            free(current);
            return;
        }  // If the key matches

        // Move the pointers
        previous = current;
        current = current->next;
    }
}

/*
 * Smazání všech prvků z tabulky.
 *
 * Funkce korektně uvolní všechny alokované zdroje a uvede tabulku do stavu po 
 * inicializaci.
 */
void ht_delete_all(ht_table_t *table) {
    for (int index = 0; index < HT_SIZE; index++) {
        ht_item_t *current = (*table)[index];
        ht_item_t *next = NULL;

        while (current != NULL) {
            next = current->next;
            free(current);
            current = next;
        }  // Iterate over the synonyms and free them

        (*table)[index] = NULL;
    }  // Iterate over the hash table and free the items
}
