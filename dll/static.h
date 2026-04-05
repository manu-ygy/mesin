#define MAX 100

typedef struct {
    char nama[99];
} nilai;

typedef struct {
    nilai kontainer;
    int prev;
    int next;
} elemen;

typedef struct {
    int head;
    int tail;
    int free_list;
    elemen data[MAX];
} list;

void init(list *L);
int countElement(list L);
int allocElement(list *L);
void freeElement(list *L, int hapus);
void addFirst(list *L, nilai value);
void addAfter(list *L, int before, nilai value);
void addLast(list *L, nilai value);
void delFirst(list *L);
void delAfter(list *L, int before);
void delLast(list *L);
void delAll(list *L);
void printElement(list L);