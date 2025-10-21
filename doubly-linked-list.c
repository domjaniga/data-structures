/* ******************************* c206.c *********************************** */
/*  Předmět: Algoritmy (IAL) - FIT VUT v Brně                                 */
/*  Úkol: c206 - Dvousměrně vázaný lineární seznam                            */
/*  Návrh a referenční implementace: Bohuslav Křena, říjen 2001               */
/*  Vytvořil: Martin Tuček, říjen 2004                                        */
/*  Upravil: Kamil Jeřábek, září 2020                                         */
/*           Daniel Dolejška, září 2021                                       */
/*           Daniel Dolejška, září 2022                                       */
/* ************************************************************************** */
/*
** Implementujte abstraktní datový typ dvousměrně vázaný lineární seznam.
** Užitečným obsahem prvku seznamu je hodnota typu int. Seznam bude jako datová
** abstrakce reprezentován proměnnou typu DLList (DL znamená Doubly-Linked
** a slouží pro odlišení jmen konstant, typů a funkcí od jmen u jednosměrně
** vázaného lineárního seznamu). Definici konstant a typů naleznete
** v hlavičkovém souboru c206.h.
**
** Vaším úkolem je implementovat následující operace, které spolu s výše
** uvedenou datovou částí abstrakce tvoří abstraktní datový typ obousměrně
** vázaný lineární seznam:
**
**      DLL_Init ........... inicializace seznamu před prvním použitím,
**      DLL_Dispose ........ zrušení všech prvků seznamu,
**      DLL_InsertFirst .... vložení prvku na začátek seznamu,
**      DLL_InsertLast ..... vložení prvku na konec seznamu,
**      DLL_First .......... nastavení aktivity na první prvek,
**      DLL_Last ........... nastavení aktivity na poslední prvek,
**      DLL_GetFirst ....... vrací hodnotu prvního prvku,
**      DLL_GetLast ........ vrací hodnotu posledního prvku,
**      DLL_DeleteFirst .... zruší první prvek seznamu,
**      DLL_DeleteLast ..... zruší poslední prvek seznamu,
**      DLL_DeleteAfter .... ruší prvek za aktivním prvkem,
**      DLL_DeleteBefore ... ruší prvek před aktivním prvkem,
**      DLL_InsertAfter .... vloží nový prvek za aktivní prvek seznamu,
**      DLL_InsertBefore ... vloží nový prvek před aktivní prvek seznamu,
**      DLL_GetValue ....... vrací hodnotu aktivního prvku,
**      DLL_SetValue ....... přepíše obsah aktivního prvku novou hodnotou,
**      DLL_Previous ....... posune aktivitu na předchozí prvek seznamu,
**      DLL_Next ........... posune aktivitu na další prvek seznamu,
**      DLL_IsActive ....... zjišťuje aktivitu seznamu.
**
** Při implementaci jednotlivých funkcí nevolejte žádnou z funkcí
** implementovaných v rámci tohoto příkladu, není-li u funkce explicitně
** uvedeno něco jiného.
**
** Nemusíte ošetřovat situaci, kdy místo legálního ukazatele na seznam
** předá někdo jako parametr hodnotu NULL.
**
** Svou implementaci vhodně komentujte!
**
** Terminologická poznámka: Jazyk C nepoužívá pojem procedura.
** Proto zde používáme pojem funkce i pro operace, které by byly
** v algoritmickém jazyce Pascalovského typu implemenovány jako procedury
** (v jazyce C procedurám odpovídají funkce vracející typ void).
**
**/

#include <stdio.h>
#include <stdbool.h>
#include "doubly-linked-list.h"
#include <stdlib.h>
#include <string.h>

bool error_flag;
bool solved;

/**
 * Vytiskne upozornění na to, že došlo k chybě.
 * Tato funkce bude volána z některých dále implementovaných operací.
 */
void DLL_Error(void) {
	printf("*ERROR* The program has performed an illegal operation.\n");
	error_flag = true;
}

/**
 * Vrati hodnotu 1 pokial je zoznam prazdny, 0 ak nieje
 */
int DLLIsEmpty( DLList *list) {
    return (list->firstElement == NULL && list->lastElement == NULL);
}

/**
 * Provede inicializaci seznamu list před jeho prvním použitím (tzn. žádná
 * z následujících funkcí nebude volána nad neinicializovaným seznamem).
 * Tato inicializace se nikdy nebude provádět nad již inicializovaným seznamem,
 * a proto tuto možnost neošetřujte.
 * Vždy předpokládejte, že neinicializované proměnné mají nedefinovanou hodnotu.
 *
 * @param list Ukazatel na strukturu dvousměrně vázaného seznamu
 */
void DLL_Init( DLList *list ) {
    list->firstElement = NULL;
    list->lastElement = NULL;
    list->activeElement = NULL;
    list->currentLength = 0;
}

/**
 * Zruší všechny prvky seznamu list a uvede seznam do stavu, v jakém se nacházel
 * po inicializaci.
 * Rušené prvky seznamu budou korektně uvolněny voláním operace free.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Dispose( DLList *list ) {
    // Set activity to the first element
    DLL_First(list);
    DLLElementPtr temp;

    while (list->activeElement != NULL) {
        temp = list->activeElement->nextElement;
        free(list->activeElement);
        list->activeElement = temp;
    }

    list->firstElement = NULL;
    list->activeElement = NULL;
    list->lastElement = NULL;
    list->currentLength = 0;
}

/**
 * Vloží nový prvek na začátek seznamu list.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na začátek seznamu
 */
void DLL_InsertFirst( DLList *list, long data ) {
    DLLElementPtr newElement = (DLLElementPtr) malloc(sizeof(struct DLLElement));

    if (newElement == NULL) {
        DLL_Error();
        return;
    }

    // Set the data and pointers
    newElement->data = data;
    newElement->nextElement = list->firstElement;
    newElement->previousElement = NULL;

    if (list->firstElement != NULL) {
        list->firstElement->previousElement = newElement;
    } else {
        list->lastElement = newElement;
    } // If a first element exists, set the pointer of that element to the new element, otherwise set the new element as the last element

    list->firstElement = newElement;
    list->currentLength ++;
}

/**
 * Vloží nový prvek na konec seznamu list (symetrická operace k DLL_InsertFirst).
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na konec seznamu
 */
void DLL_InsertLast( DLList *list, long data ) {
    DLLElementPtr newElement = (DLLElementPtr) malloc(sizeof(struct DLLElement));

    if (newElement == NULL) {
        DLL_Error();
        return;
    }

    // Set the data and pointers
    newElement->data = data;
    newElement->nextElement = NULL;

    if (list->lastElement != NULL) {
        newElement->previousElement = list->lastElement;
        list->lastElement->nextElement = newElement;
        list->lastElement = newElement;
    } else {
        newElement->previousElement = NULL;
        list->firstElement = newElement;
        list->lastElement = newElement;
    } // If the last element exists, set it to point to the new element and vice versa, then set the new element as the last element if it does not exist (meaning the list is empty) set the new element as the first and last element

    list->currentLength++;
}

/**
 * Nastaví první prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_First( DLList *list ) {
    list->activeElement = list->firstElement;
}

/**
 * Nastaví poslední prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Last( DLList *list ) {
    list->activeElement = list->lastElement;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu prvního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetFirst( DLList *list, long *dataPtr ) {
    if (DLLIsEmpty(list)) {
        DLL_Error();
        return;
    }

    *dataPtr = list->firstElement->data;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu posledního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetLast( DLList *list, long *dataPtr ) {
    if (DLLIsEmpty(list)) {
        DLL_Error();
        return;
    }

    *dataPtr = list->lastElement->data;
}

/**
 * Zruší první prvek seznamu list.
 * Pokud byl první prvek aktivní, aktivita se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteFirst( DLList *list ) {
    DLLElementPtr temp;

    if (list->firstElement == NULL) {
        return;
    }

    temp = list->firstElement;

    // Set the pointers
    if (list->activeElement == list->firstElement) {
        list->activeElement = NULL;
    } // If the first element is active, delete the activity

    if (list->firstElement == list->lastElement) {
        list->firstElement = NULL;
        list->lastElement = NULL;
    } else {
        list->firstElement = list->firstElement->nextElement;
        list->firstElement->previousElement = NULL;
    } // If there is only one element in the list, set first and last to NULL, otherwise set the first element to the next one

    free(temp);
    list->currentLength --;
}

/**
 * Zruší poslední prvek seznamu list.
 * Pokud byl poslední prvek aktivní, aktivita seznamu se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteLast( DLList *list ) {
    if (list->firstElement == NULL && list->lastElement == NULL) {
        return;
    }

    if (list->activeElement == list->lastElement) {
        list->activeElement = NULL;
    }

    DLLElementPtr temp = list->lastElement;

    // Set the pointers
    if (list->firstElement == list->lastElement) {
        list->firstElement = NULL;
        list->lastElement = NULL;
    } else {
        list->lastElement = list->lastElement->previousElement;
        list->lastElement->nextElement = NULL;
    } // If there is only one element in the list, set first and last to NULL, otherwise set the last element to the previous one

    free(temp);
    list->currentLength --;
}

/**
 * Zruší prvek seznamu list za aktivním prvkem.
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * posledním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteAfter( DLList *list ) {
    if (list->activeElement == NULL || list->activeElement == list->lastElement || list->activeElement->nextElement == NULL) {
        return;
    }

    DLLElementPtr temp = list->activeElement->nextElement;

    // Set the pointers
    list->activeElement->nextElement = temp->nextElement;

    if (temp == list->lastElement) {
        list->lastElement = list->activeElement;
    } else {
        temp->nextElement->previousElement = list->activeElement;
    } // If the element we want to delete is the last element, make the active element the last element otherwise set the next element of the element we want to delete to point to the active element

    free(temp);
    list->currentLength --;
}

/**
 * Zruší prvek před aktivním prvkem seznamu list .
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * prvním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteBefore( DLList *list ) {
    if (list->activeElement == NULL || list->activeElement == list->firstElement) {
        return;
    }

    DLLElementPtr temp = list->activeElement->previousElement; // Element we want to delete

    if (temp->previousElement != NULL) {
        temp->previousElement->nextElement = list->activeElement;
        list->activeElement->previousElement = temp->previousElement;
        free(temp);

        list->currentLength --;
    } else { 
        DLL_DeleteFirst(list);
    } // If the element we want to delete is the first element, delete it using the DLL_DeleteFirst function
}

/**
 * Vloží prvek za aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu za právě aktivní prvek
 */
void DLL_InsertAfter( DLList *list, long data ) {
    if (list->activeElement == NULL) {
        return;
    }

    DLLElementPtr newElement = (DLLElementPtr) malloc(sizeof(struct DLLElement));

    if (newElement == NULL) {
        DLL_Error();
        return;
    }

    // Set the data and pointers
    newElement->data = data;
    newElement->nextElement = list->activeElement->nextElement;
    newElement->previousElement = list->activeElement;
    list->activeElement->nextElement = newElement;
    list->currentLength ++;

    if (list->activeElement == list->lastElement) {
        list->lastElement = newElement;
        return;
    } // If the active element is the last element, set the new element as the last element

    newElement->nextElement->previousElement = newElement;
}

/**
 * Vloží prvek před aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu před právě aktivní prvek
 */
void DLL_InsertBefore( DLList *list, long data ) {
    if (list->activeElement == NULL) {
        return;
    }

    if (list->activeElement == list->firstElement) {
        DLL_InsertFirst(list, data);
        return;
    } // Inserting first element

    DLLElementPtr newElement = (DLLElementPtr) malloc(sizeof(struct DLLElement));

    if (newElement == NULL) {
        DLL_Error();
        return;
    }

    // Set the data and pointers
    newElement->data = data;

    newElement->nextElement = list->activeElement;
    newElement->previousElement = list->activeElement->previousElement;

    newElement->previousElement->nextElement = newElement;
    list->activeElement->previousElement = newElement;

    list->currentLength ++;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, volá funkci DLL_Error ().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetValue( DLList *list, long *dataPtr ) {
    if (!DLL_IsActive(list)) {
        DLL_Error();
        return;
    }

    *dataPtr = list->activeElement->data;
}

/**
 * Přepíše obsah aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, nedělá nic.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Nová hodnota právě aktivního prvku
 */
void DLL_SetValue( DLList *list, long data ) {
    if (!DLL_IsActive(list)) {
        return;
    }

    list->activeElement->data = data;
}

/**
 * Posune aktivitu na následující prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na posledním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Next( DLList *list ) {
    if (list->activeElement == NULL) {
        return;
    }

    if (list->activeElement == list->lastElement) {
        list->activeElement = NULL;
        return;
    }

    list->activeElement = list->activeElement->nextElement;
}


/**
 * Posune aktivitu na předchozí prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na prvním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Previous( DLList *list ) {
    if (list->activeElement == NULL) {
        return;
    }

    if (list->activeElement == list->firstElement) {
        list->activeElement = NULL;
        return;
    }

    list->activeElement = list->activeElement->previousElement;
}

/**
 * Je-li seznam list aktivní, vrací nenulovou hodnotu, jinak vrací 0.
 * Funkci je vhodné implementovat jedním příkazem return.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 *
 * @returns Nenulovou hodnotu v případě aktivity prvku seznamu, jinak nulu
 */
bool DLL_IsActive( DLList *list ) {
    return (list->activeElement != NULL);
}

/* Konec c206.c */
