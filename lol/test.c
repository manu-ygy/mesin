#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "static.h"

int main() {
    list L;
    init(&L);

    // Insert multiple items
    kontainer_baris *b1 = (kontainer_baris *) malloc(sizeof(kontainer_baris));
    strcpy(b1->nama, "Asep");
    addBarisFirst(&L, b1);

    kontainer_baris *b2 = (kontainer_baris *) malloc(sizeof(kontainer_baris));
    strcpy(b2->nama, "Bambang");
    addBarisLast(&L, b2);

    kontainer_baris *b3 = (kontainer_baris *) malloc(sizeof(kontainer_baris));
    strcpy(b3->nama, "Maharaja Senonurseno");
    addBarisAfter(&L, b3, b1);

    kontainer_kolom *k1 = (kontainer_kolom *) malloc(sizeof(kontainer_kolom));
    strcpy(k1->nilai, "A");
    addKolomFirst(b1, k1);

    kontainer_kolom *k2 = (kontainer_kolom *) malloc(sizeof(kontainer_kolom));
    strcpy(k2->nilai, "C");
    addKolomLast(b1, k2);

    kontainer_kolom *k3 = (kontainer_kolom *) malloc(sizeof(kontainer_kolom));
    strcpy(k3->nilai, "B");
    addKolomAfter(k1, k3);

    kontainer_kolom *k4 = (kontainer_kolom *) malloc(sizeof(kontainer_kolom));
    strcpy(k4->nilai, "A+");
    addKolomFirst(b2, k4);

    kontainer_kolom *k5 = (kontainer_kolom *) malloc(sizeof(kontainer_kolom));
    strcpy(k5->nilai, "C+");
    addKolomLast(b3, k5);

    printElement(L);

    // Delete items
    delKolomAfter(k1);
    delKolomFirst(b1);
    delKolomLast(b1);
    delAllKolom(b2);
    
    delBarisAfter(b1);
    delBarisLast(&L);
    delBarisFirst(&L);

    printElement(L);

    kontainer_baris *b4 = (kontainer_baris *) malloc(sizeof(kontainer_baris));
    strcpy(b4->nama, "Mbut");
    addBarisFirst(&L, b4);
    
    // Clean all
    delAllBaris(&L);

    printElement(L);

    return 0;
}