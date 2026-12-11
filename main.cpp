#include "bank_sampah.h"

int main() {
     ListNasabah L;
    adrBST root;

    // Membuat Linked List nasabah
    createList(L);

    // Membuat BST
    createBST(root);

    // Mengisi data awal
    isiDataAwal(L, root);

    // Menjalankan menu utama
    menuUtama(L, root);

    return 0;

    return 0;
}
