#include <stdio.h>
#include <string.h>
#include "static.h"

void init(list *L) {
    L->head = -1;
    L->tail = -1;
    L->free_list = 0;
    for (int i = 0; i < MAX - 1; i++) {
        L->data[i].next = i + 1;
        L->data[i].prev = -1;
    }
    L->data[MAX - 1].next = -1;
    L->data[MAX - 1].prev = -1;
}

int countElement(list L) {
    int hasil = 0;
    int bantu = L.head;
    while (bantu != -1) {
        hasil++;
        bantu = L.data[bantu].next;
    }
    return hasil;
}

int allocElement(list *L) {
    if (L->free_list == -1) {
        return -1;
    }
    int baru = L->free_list;
    L->free_list = L->data[baru].next;
    L->data[baru].next = -1;
    L->data[baru].prev = -1;
    return baru;
}

void freeElement(list *L, int hapus) {
    L->data[hapus].next = L->free_list;
    L->data[hapus].prev = -1;
    L->free_list = hapus;
}

void addFirst(list *L, nilai value) {
    int baru = allocElement(L);
    if (baru != -1) {
        L->data[baru].kontainer = value;
        if (L->head == -1) {
            L->data[baru].prev = -1;
            L->data[baru].next = -1;
            L->tail = baru;
        } else {
            L->data[baru].prev = -1;
            L->data[baru].next = L->head;
            L->data[L->head].prev = baru;
        }
        L->head = baru;
    }
}

void addAfter(list *L, int before, nilai value) {
    if (before != -1) {
        int baru = allocElement(L);
        if (baru != -1) {
            L->data[baru].kontainer = value;
            if (before == L->tail) {
                L->tail = baru;
                L->data[baru].next = -1;
            } else {
                L->data[baru].next = L->data[before].next;
                L->data[L->data[baru].next].prev = baru;
            }
            L->data[baru].prev = before;
            L->data[before].next = baru;
        }
    }
}

void addLast(list *L, nilai value) {
    if (L->head == -1) {
        addFirst(L, value);
    } else {
        addAfter(L, L->tail, value);
    }
}

void delFirst(list *L) {
    if (L->head != -1) {
        int hapus = L->head;
        if (countElement(*L) == 1) {
            L->head = -1;
            L->tail = -1;
        } else {
            L->head = L->data[L->head].next;
            L->data[L->head].prev = -1;
            L->data[hapus].next = -1;
        }
        freeElement(L, hapus);
    }
}

void delAfter(list *L, int before) {
    if (before != -1) {
        int hapus = L->data[before].next;
        if (hapus != -1) {
            if (hapus == L->tail) {
                L->data[before].next = -1;
                L->tail = before;
            } else {
                L->data[before].next = L->data[hapus].next;
                L->data[L->data[hapus].next].prev = before;
                L->data[hapus].next = -1;
            }
            L->data[hapus].prev = -1;
            freeElement(L, hapus);
        }
    }
}

void delLast(list *L) {
    if (L->head != -1) {
        if (countElement(*L) == 1) {
            delFirst(L);
        } else {
            delAfter(L, L->data[L->tail].prev);
        }
    }
}

void delAll(list *L) {
    while (L->head != -1) {
        delFirst(L);
    }
}

void printElement(list L) {
    if (L.head != -1) {
        int bantu = L.head;
        int i = 1;
        while (bantu != -1) {
            printf("elemen ke : %d\n", i);
            printf("nama : %s\n", L.data[bantu].kontainer.nama);
            printf("------------\n");
            bantu = L.data[bantu].next;
            i++;
        }
    } else {
        printf("list kosong\n");
    }
}