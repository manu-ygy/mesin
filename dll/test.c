#include <stdio.h>
#include <string.h>
#include "static.h"

int main() {
    list L;
    init(&L);

    // Insert values
    nilai n1;
    strcpy(n1.nama, "Asep");
    addFirst(&L, n1);

    nilai n2;
    strcpy(n2.nama, "Bambang");
    addLast(&L, n2);

    nilai n3;
    strcpy(n3.nama, "Salman");
    addAfter(&L, L.head, n3);

    nilai n4;
    strcpy(n4.nama, "Maharaja Senonurseno");
    addLast(&L, n4);

    printElement(L);

    delAfter(&L, L.head);
    
    delLast(&L);
    
    delFirst(&L);

    printElement(L);

    delAll(&L);

    printElement(L);

    return 0;
}