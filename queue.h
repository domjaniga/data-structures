#define MAX_QERR 5
#define MAX_QUEUE 1000

#define QERR_ENQUEUE  1
#define QERR_FRONT    2
#define QERR_REMOVE   3
#define QERR_DEQUEUE  4
#define QERR_INIT     5

typedef struct {
    /** Pole pro uložení hodnot. */
    char array[MAX_QUEUE];
    /** Index prvního prvku. */
    int firstIndex;
    /** Index první volné pozice. */
    int freeIndex;
} Queue;


void Queue_Error( int error_code );
void Queue_Init( Queue *queue );
int nextIndex( int index );
int Queue_IsEmpty( const Queue *queue );
int Queue_IsFull( const Queue *queue );
void Queue_Front( const Queue *queue, char *dataPtr );
void Queue_Remove( Queue *queue );
void Queue_Dequeue( Queue *queue, char *dataPtr );
void Queue_Enqueue( Queue *queue, char data );
