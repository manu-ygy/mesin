#include <stdio.h>
#include <stdlib.h>
#include "static.h"

void init(list *L) {
    L->first = NULL;
    L->size = 0;
}

void addBarisFirst(list *L, kontainer_baris *data) {
    if (L->first == NULL) {
        data->next = NULL;
    } else {
        data->next = L->first;
    }
    data->kolom = NULL;
    L->first = data;
    L->size++;
}

void addBarisAfter(list *L, kontainer_baris *data, kontainer_baris *prev) {
    if (prev->next == NULL) {
        data->next = NULL;
    } else {
        data->next = prev->next;
    }
    data->kolom = NULL;
    prev->next = data;
    L->size++;
}

void addBarisLast(list *L, kontainer_baris *data) {
    if (L->first == NULL) {
        addBarisFirst(L, data);
    } else {
        kontainer_baris *last = L->first;
        while (last->next != NULL) {
            last = last->next;
        }
        addBarisAfter(L, data, last);
    }
}

void addKolomFirst(kontainer_baris *L, kontainer_kolom *data) {
    if (L->kolom == NULL) {
        data->next = NULL;
    } else {
        data->next = L->kolom;
    }
    L->kolom = data;
}

void addKolomAfter(kontainer_kolom *prev, kontainer_kolom *data) {
    if (prev->next == NULL) {
        data->next = NULL;
    } else {
        data->next = prev->next;
    }
    prev->next = data;
}

void addKolomLast(kontainer_baris *L, kontainer_kolom *data) {
    if (L->kolom == NULL) {
        addKolomFirst(L, data);
    } else {
        kontainer_kolom *last = L->kolom;
        while (last->next != NULL) {
            last = last->next;
        }
        addKolomAfter(last, data);
    }
}

void delKolomFirst(kontainer_baris *L) {
    if (L->kolom != NULL) {
        kontainer_kolom *hapus = L->kolom;
        if (hapus->next == NULL) {
            L->kolom = NULL;
        } else {
            L->kolom = hapus->next;
        }
        hapus->next = NULL;
        free(hapus);
    }
}

void delKolomAfter(kontainer_kolom *prev) {
    if (prev != NULL) {
        kontainer_kolom *hapus = prev->next;
        if (hapus != NULL) {
            if (hapus->next == NULL) {
                prev->next = NULL;
            } else {
                prev->next = hapus->next;
            }
            hapus->next = NULL;
            free(hapus);
        }
    }
}

void delKolomLast(kontainer_baris *L) {
    if (L->kolom != NULL) {
        if (L->kolom->next == NULL) {
            delKolomFirst(L);
        } else {
            kontainer_kolom *last = L->kolom;
            kontainer_kolom *before_last = NULL;
            while (last->next != NULL) {
                before_last = last;
                last = last->next;
            }
            delKolomAfter(before_last);
        }
    }
}

void delAllKolom(kontainer_baris *L) {
    while (L->kolom != NULL) {
        delKolomFirst(L);
    }
}

void delBarisFirst(list *L) {
    if (L->first != NULL) {
        kontainer_baris *hapus = L->first;
        if (hapus->kolom != NULL) {
            delAllKolom(hapus);
        }
        if (hapus->next == NULL) {
            L->first = NULL;
        } else {
            L->first = hapus->next;
        }
        hapus->next = NULL;
        free(hapus);
        L->size--;
    }
}

void delBarisAfter(kontainer_baris *prev) {
    if (prev != NULL) {
        kontainer_baris *hapus = prev->next;
        if (hapus != NULL) {
            if (hapus->kolom != NULL) {
                delAllKolom(hapus);
            }
            if (hapus->next == NULL) {
                prev->next = NULL;
            } else {
                prev->next = hapus->next;
            }
            hapus->next = NULL;
            free(hapus);
        }
    }
}

void delBarisLast(list *L) {
    if (L->first != NULL) {
        if (L->first->next == NULL) {
            delBarisFirst(L);
        } else {
            kontainer_baris *last = L->first;
            kontainer_baris *before_last = NULL;
            while (last->next != NULL) {
                before_last = last;
                last = last->next;
            }
            delBarisAfter(before_last);
            L->size--;
        }
    }
}

void delAllBaris(list *L) {
    while (L->first != NULL) {
        delBarisFirst(L);
    }
    L->size = 0;
}

void printElement(list L) {
    if (L.first != NULL) {
        kontainer_baris *bantu = L.first;
        int i = 1;
        while (bantu != NULL) {
            printf("elemen ke : %d\n", i);
            printf("nama : %s\n", bantu->nama);
            
            kontainer_kolom *eCol = bantu->kolom;
            while (eCol != NULL) {
                printf("nilai : %s\n", eCol->nilai);
                eCol = eCol->next;
            }
            printf("------------\n");
            bantu = bantu->next;
            i++;
        }
    } else {
        printf("list kosong\n");
    }
}