typedef struct DLLElement {
    /** Užitečná data. */
    int data;
    /** Ukazatel na předcházející prvek seznamu. */
    struct DLLElement *previousElement;
    /** Ukazatel na následující prvek seznamu. */
    struct DLLElement *nextElement;
} *DLLElementPtr;

typedef struct {
    /** Ukazatel na první prvek seznamu. */
    DLLElementPtr firstElement;
    /** Ukazatel na aktuální prvek seznamu. */
    DLLElementPtr activeElement;
    /** Ukazatel na posledni prvek seznamu. */
    DLLElementPtr lastElement;
    int currentLength;
} DLList;

int DLLIsEmpty( DLList *list);
void DLL_Init( DLList *list );
void DLL_Dispose( DLList *list );
void DLL_InsertFirst( DLList *list, long data );
void DLL_InsertLast( DLList *list, long data );
void DLL_First( DLList *list );
void DLL_Last( DLList *list );
void DLL_GetFirst( DLList *list, long *dataPtr );
void DLL_GetLast( DLList *list, long *dataPtr );
void DLL_DeleteFirst( DLList *list );
void DLL_DeleteLast( DLList *list );
void DLL_DeleteAfter( DLList *list );
void DLL_DeleteBefore( DLList *list );
void DLL_InsertAfter( DLList *list, long data );
void DLL_InsertBefore( DLList *list, long data );
void DLL_GetValue( DLList *list, long *dataPtr );
void DLL_SetValue( DLList *list, long data );
void DLL_Next( DLList *list );
void DLL_Previous( DLList *list );
bool DLL_IsActive( DLList *list );
