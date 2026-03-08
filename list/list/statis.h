#include <stdio.h>

/*
    Variable apa saja yang mau ditampung di dalam list
*/
typedef struct {
    int nilai_data;
} nilai;

typedef struct {
    nilai kontainer;
    int next;
} elemen;

typedef struct {
    int first;

    // Uncomment jika dibutuhkan.
    // int count;
    
    elemen nilai[10];
} list;

int countElement(list L);
int emptyElement(list L);
void addFirst(nilai temp, list *L);
void addAfter(int prev, nilai temp, list *L);
void addLast(nilai temp, list *L);
void delFirst(list *L);
void delAfter(int prev, list *L);
void delLast(list *L);
void swap(int from, int to, list *L);