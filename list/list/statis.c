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
        temp = L.data[bantu].next;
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
        if(L.data[i].next == -2) {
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

        // Memasukkan data ke dalam kontainer
        (*L).data[baru].kontainer = temp;
        
        // Menentukan next dari elemen
        if((*L).first == -1) {
            (*L).data[baru].next = -1;
        } else {
            (*L).data[baru].next = (*L).first;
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

        // Memasukkan data ke dalam kontainer
        (*L).data[baru].kontainer = temp;
        
        // Menentukan next dari elemen
        if((*L).data[prev].next == -1) {
            (*L).data[baru].next = -1;
        } else {
            (*L).data[baru].next = (*L).data[prev].next;
        }
        
        (*L).data[prev].next = baru;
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
            while((*L).data[prev].next != -1) {
                prev = (*L).data[prev].next;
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
            (*L).first = (*L).data[hapus].next;
        }
        
        /*
            Mengeset index ke -2, agar dianggap kosong.

            Hal ini dilakukan karena pada list statis
            memory sudah diassign terlebih dahulu.
        */
        (*L).data[hapus].next = -2;
    } else {
        printf("list kosong\n");
    }
}

void delAfter(int prev, list *L) {
    // Guard agar tidak segmentation fault
    if((prev != -1) && (*L).data[prev].next != -1) {
        // Ambil index next dari prev
        int hapus = (*L).data[prev].next;

        // Menentukan next dari elemen
        if(hapus != -1) {
            if((*L).data[hapus].next == -1) {
                (*L).data[prev].next = -1;
            } else {
                (*L).data[prev].next = (*L).data[hapus].next;
            }
            (*L).data[hapus].next = -2;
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

            while((*L).data[hapus].next != -1) {
                prev = hapus;
                hapus = (*L).data[hapus].next;
            }
            delAfter(prev, L);
        }
    } else {
        printf("list kosong\n");
    }
}

/*
    Pada list statis, terdapat 2 cara
    untuk menukar data. 

    Cara pertama adalah dengan menukar next dari prev dan
    kedua elemen, sedangkan cara kedua adalah dengan
    menukar datanya. 
*/
void swap(int from, int to, list *L) {
    // Cek kalau kedua elemen valid
    if (from != -2 && to != -2) {
        // Tukar elemen
        nilai temp = (*L).data[from].kontainer;
        (*L).data[from].kontainer = (*L).data[to].kontainer;
        (*L).data[to].kontainer = temp;
    }
}