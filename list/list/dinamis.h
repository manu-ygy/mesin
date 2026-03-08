#include <stdio.h>
/*
    Variable apa saja yang mau ditampung di dalam list
*/
typedef struct {
    int nilai;
} nilai;

typedef struct elemen elemen;
struct elemen {
    nilai kontainer;
    elemen* next;
};

typedef struct {
    elemen* first;

    // Uncomment jika dibutuhkan.
    // int count;
} list;

int countElement(list L);
void addFirst(nilai temp, list *L);
void addAfter(elemen* prev, nilai temp, list *L);
void addLast(nilai temp, list *L);
void delFirst(list *L);
void delAfter(elemen* prev, list *L);
void delLast(list *L);
void swap(elemen* from, elemen* to);