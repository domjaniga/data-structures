typedef struct ListElement {
    /** Užitečná data */
    int data;
    /** Ukazatel na následující prvek seznamu */
    struct ListElement *nextElement;
} *ListElementPtr;

typedef struct {
    /** Ukazatel na první prvek seznamu */
    ListElementPtr firstElement;
    /** Ukazatel na aktivní prvek seznamu */
    ListElementPtr activeElement;

    int currentLength;
} List;

void List_Error(void);
void List_Init( List *list );
void List_Dispose( List *list );
void List_InsertFirst( List *list, int data );
void List_First( List *list );
void List_GetFirst( List *list, int *dataPtr );
void List_DeleteFirst( List *list );
void List_DeleteAfter( List *list );
void List_InsertAfter( List *list, int data );
void List_GetValue( List *list, int *dataPtr );
void List_SetValue( List *list, int data );
void List_Next( List *list );
int List_IsActive( List *list );
