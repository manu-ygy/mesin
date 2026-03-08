/*
    === Library List Statis (Array of Struct) ===
    Dibuat oleh: manu-ygy (https://github.com/manu-ygy)

    Mesin dibuat berdasarkan kode Bu Rosa
    dan kode dari asistensi praktikum.

    Beberapa fungsi tambahan dibuat untuk mempermudah
    pengerjaan mesin, berdasarkan informasi yang diberikan
    pada saat pembelajaran.
*/

#include "statis.h"

/*
    Jumlah item maksimal yang dapat
    ditampung dalam msatu list
*/
const int MAX_ITEM = 10;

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
    int temp = L.first;
    while(temp != -1) {
        count++;
        temp = L.nilai[temp].next;
    }
    return count;
}

/*
    Fungsi untuk mencari elemen kosong (index = -2)

    Menggunakan sequential search karena 
    paling sederhana, dan masih cukup efisien jika
    jumlah itemnya sedikit. 
*/
int emptyElement(list L) {
    for(int i = 0; i < MAX_ITEM; i++) {
        if(L.nilai[i].next == -2) {
            return i;
        }
    }
    return -1;
}

/* 
 =======================
   Fungsi operasi list
 =======================
 */

void addFirst(nilai temp, list *L) {
    // Guard agar tidak segmentation fault
    if(countElement(*L) < MAX_ITEM) {
        // Ambil index elemen kosong
        int baru = emptyElement(*L);

        // Memasukkan nilai ke dalam kontainer
        (*L).nilai[baru].kontainer = temp;
        
        // Menentukan next dari elemen
        if((*L).first == -1) {
            (*L).nilai[baru].next = -1;
        } else {
            (*L).nilai[baru].next = (*L).first;
        }
        
        (*L).first = baru;
    } else {
        printf("sudah tidak dapat ditambah\n");
    }
}

void addAfter(int prev, nilai temp, list *L) {
    // Guard agar tidak segmentation fault
    if(countElement(*L) < MAX_ITEM) {
        // Ambil index elemen kosong
        int baru = emptyElement(*L);

        // Memasukkan nilai ke dalam kontainer
        (*L).nilai[baru].kontainer = temp;
        
        // Menentukan next dari elemen
        if((*L).nilai[prev].next == -1) {
            (*L).nilai[baru].next = -1;
        } else {
            (*L).nilai[baru].next = (*L).nilai[prev].next;
        }
        
        (*L).nilai[prev].next = baru;
    } else {
        printf("sudah tidak dapat ditambah\n");
    }
}

void addLast(nilai temp, list *L) {
    // Mengecek array kosong, kalau kosong langsung masukkan
    // di item pertama.
    if((*L).first == -1) {
        addFirst(temp, L);
    } else {
        // Guard agar tidak segmentation fault
        if(countElement(*L) < MAX_ITEM) {
            // Ambil index pertama, lalu loop sampai ketemu index terakhir
            int prev = (*L).first;
            while((*L).nilai[prev].next != -1) {
                prev = (*L).nilai[prev].next;
            }
            addAfter(prev, temp, L);
        } else {
            printf("sudah tidak dapat ditambah\n");
        }
    }
}

void delFirst(list *L) {
    // Guard agar tidak segmentation fault
    if((*L).first != -1) {
        // Ambil index elemen pertama
        int hapus = (*L).first;
        
        // Menentukan first
        if(countElement(*L) == 1) {
            (*L).first = -1;
        } else {
            (*L).first = (*L).nilai[hapus].next;
        }
        
        /*
            Mengeset index ke -2, agar dianggap kosong.

            Hal ini dilakukan karena pada list statis
            memory sudah diassign terlebih dahulu.
        */
        (*L).nilai[hapus].next = -2;
    } else {
        printf("list kosong\n");
    }
}

void delAfter(int prev, list *L) {
    // Guard agar tidak segmentation fault
    if((prev != -1) && (*L).nilai[prev].next != -1) {
        // Ambil index next dari prev
        int hapus = (*L).nilai[prev].next;

        // Menentukan next dari elemen
        if(hapus != -1) {
            if((*L).nilai[hapus].next == -1) {
                (*L).nilai[prev].next = -1;
            } else {
                (*L).nilai[prev].next = (*L).nilai[hapus].next;
            }
            (*L).nilai[hapus].next = -2;
        }
    }
}

void delLast(list *L) {
    // Guard agar tidak segmentation fault
    if((*L).first != -1) {
        // Mengecek array kosong, kalau kosong langsung menghapus
        // di item pertama.
        if(countElement(*L) == 1) {
            delFirst(L);
        } else {
            // Ambil index pertama, lalu loop sampai ketemu index terakhir
            int hapus = (*L).first;
            int prev = -1;

            while((*L).nilai[hapus].next != -1) {
                prev = hapus;
                hapus = (*L).nilai[hapus].next;
            }
            delAfter(prev, L);
        }
    } else {
        printf("list kosong\n");
    }
}

/*
    Pada list statis, terdapat 2 cara
    untuk menukar nilai. 

    Cara pertama adalah dengan menukar next dari prev dan
    kedua elemen, sedangkan cara kedua adalah dengan
    menukar nilainya. 
*/
void swap(int from, int to, list *L) {
    // Cek kalau kedua elemen valid
    if (from != -2 && to != -2) {
        // Tukar elemen
        nilai temp = (*L).nilai[from].kontainer;
        (*L).nilai[from].kontainer = (*L).nilai[to].kontainer;
        (*L).nilai[to].kontainer = temp;
    }
}