/*
    === Library List Dinamis (Malloc) ===
    Dibuat oleh: manu-ygy (https://github.com/manu-ygy)

    Mesin dibuat berdasarkan kode Bu Rosa
    dan kode dari asistensi praktikum.

    Beberapa fungsi tambahan dibuat untuk mempermudah
    pengerjaan mesin, berdasarkan informasi yang diberikan
    pada saat pembelajaran.
*/

#include "dinamis.h"
#include <stdlib.h>

/* 
 =================
   Fungsi helper
 ================= 
 */

/*
    Fungsi count element dapat disubstitusi
    dengan menggunakan variable count yang terdapat
    pada struct list.
*/
int countElement(list L) {
    int count = 0;
    elemen* temp = L.first;
    while(temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

/* 
 =======================
   Fungsi operasi list
 =======================
 */

void addFirst(nilai temp, list *L) {
    // Assign memory sesuai dengan ukuran elemen
    elemen* baru;
    baru = (elemen*) malloc(sizeof(elemen));

    // Memasukkan data ke dalam kontainer
    baru->kontainer = temp;
    
    // Menentukan next dari elemen
    if((*L).first == NULL) {
        baru->next = NULL;
    } else {
        baru->next = (*L).first;
    }
    
    (*L).first = baru;
    baru = NULL;
}

void addAfter(elemen* prev, nilai temp, list *L) {
    // Assign memory sesuai dengan ukuran elemen
    elemen* baru;
    baru = (elemen*) malloc(sizeof(elemen));
    
    // Memasukkan data ke dalam kontainer
    baru->kontainer = temp;
    
    // Menentukan next dari elemen
    if(prev->next == NULL) {
        baru->next = NULL;
    } else {
        baru->next = prev->next;
    }
    
    prev->next = baru;
    baru = NULL;
}

void addLast(nilai temp, list *L) {
    // Mengecek array kosong, kalau kosong langsung masukkan
    // di item pertama.
    if((*L).first == NULL) {
        addFirst(temp, L);
    } else {
        // Ambil index pertama, lalu loop sampai ketemu index terakhir
        elemen* prev = (*L).first;
        while(prev->next != NULL) {
            prev = prev->next;
        }
        addAfter(prev, temp, L);
    }
}

void delFirst(list *L) {
    // Guard agar tidak segmentation fault
    if((*L).first != NULL) {
        // Mengambil elemen yang akan dihapus
        elemen* hapus = (*L).first;
        
        // Menentukan first
        if(countElement(*L) == 1) {
            (*L).first = NULL;
        } else {
            (*L).first = (*L).first->next;
        }
        
        hapus->next = NULL;
        free(hapus);
    }
}

void delAfter(elemen* prev, list *L) {
    // Guard agar tidak segmentation fault
    if(prev != NULL) {
        // Mengambil elemen yang akan dihapus
        elemen* hapus = prev->next;

        // Mengecek kalau elemen valid
        if(hapus != NULL) {
            /*
                Menentukan next, kalau sudah tidak ada elemen
                maka set next dari prev ke null, sedangkan 
                kalau ada, set ke elemen setelah elemen ini.
            */
            if(hapus->next == NULL) {
                prev->next = NULL;
            } else {
                prev->next = hapus->next;
            }
            hapus->next = NULL;
            free(hapus);
        }
    }
}

void delLast(list *L) {
    // Guard agar tidak segmentation fault
    if((*L).first != NULL) {
        // Mengecek array kosong, kalau kosong langsung menghapus
        // di item pertama.

        if(countElement(*L) == 1) {
            delFirst(L);
        } else {
            // Ambil index pertama, lalu loop sampai ketemu index terakhir
            elemen* last = (*L).first;
            elemen* prev = NULL;
            while(last->next != NULL) {
                prev = last;
                last = last->next;
            }
            delAfter(prev, L);
        }
    }
}

/*
    Pada list dinamis, terdapat 2 cara
    untuk menukar data. 

    Cara pertama adalah dengan menukar pointer
    dari kedua elemen, sedangkan cara kedua adalah dengan
    menukar datanya. 
*/
void swap(elemen* from, elemen* to) {
    // Guard agar tidak segmentation fault
    if (from != NULL && to != NULL) {
        // Tukar nilai
        nilai temp = from->kontainer;
        from->kontainer = to->kontainer;
        to->kontainer = temp;
    }
}