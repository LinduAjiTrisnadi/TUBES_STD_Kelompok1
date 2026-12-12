#include "tubes.h"

int main() {
     ListNasabah L;
    adrBST root;

    createList(L);

    createBST(root);

    isiDataAwal(L, root);

    menuUtama(L, root);

    return 0;
}
