#include <stdio.h>

/*
    Jumlah item maksimal yang dapat
    ditampung dalam msatu list
*/
const MAX_ITEM = 10;

/*
    Variable apa saja yang mau ditampung di dalam list
*/
typedef struct {
    
} nilai;

typedef struct {
    nilai kontainer;
    int next;
} elemen;

typedef struct {
    int first;

    // Uncomment jika dibutuhkan.
    // int count;
    
    elemen data[MAX_ITEM];
} list;

int countElement(list L);
int emptyElement(list L);
void addFirst(nilai temp, list *L);
void addAfter(int prev, nilai temp, list *L);
void addLast(nilai temp, list *L);
void delFirst(list *L);
void delAfter(int prev, list *L);
void delLast(list *L);