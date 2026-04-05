#ifndef STATIC_H
#define STATIC_H

typedef struct kontainer_kolom kontainer_kolom;
struct kontainer_kolom {
    char nilai[99];
    kontainer_kolom *next;
};

typedef struct kontainer_baris kontainer_baris;
struct kontainer_baris {
    char nama[99];
    kontainer_kolom *kolom;
    kontainer_baris *next;
};

typedef struct {
    kontainer_baris *first;
    int size;
} list;

void init(list *L);
void addBarisFirst(list *L, kontainer_baris *data);
void addBarisAfter(list *L, kontainer_baris *data, kontainer_baris *prev);
void addBarisLast(list *L, kontainer_baris *data);
void addKolomFirst(kontainer_baris *L, kontainer_kolom *data);
void addKolomAfter(kontainer_kolom *prev, kontainer_kolom *data);
void addKolomLast(kontainer_baris *L, kontainer_kolom *data);
void delKolomFirst(kontainer_baris *L);
void delKolomAfter(kontainer_kolom *prev);
void delKolomLast(kontainer_baris *L);
void delAllKolom(kontainer_baris *L);
void delBarisFirst(list *L);
void delBarisAfter(kontainer_baris *prev);
void delBarisLast(list *L);
void delAllBaris(list *L);
void printElement(list L);

#endif