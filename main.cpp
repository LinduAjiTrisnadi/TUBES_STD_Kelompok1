#include "bank_sampah.h"

int main() {
    ListNasabah L;
    adrBST root;

    createList(L);
    createBST(root);
    isiDataAwal(L, root);   // hapus baris ini jika ingin mulai dari data kosong
    menuUtama(L, root);

    return 0;
}
