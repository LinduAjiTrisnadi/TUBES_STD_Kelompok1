#include <iostream>
#include "tubes.h"
using namespace std;

bool isAngka(string s) {
    bool valid;
    int i, n;

    n = s.length();
    valid = (n > 0 && n <= 9);
    i = 0;
    while (valid && i < n) {
        if (s[i] < '0' || s[i] > '9') {
            valid = false;
        }
        i++;
    }
    return valid;
}

bool isReal(string s) {
    bool valid;
    int i, n, titik, digit;

    n = s.length();
    valid = (n > 0 && n <= 12);
    titik = 0;
    digit = 0;
    i = 0;
    while (valid && i < n) {
        if (s[i] == '.') {
            titik++;
        } else if (s[i] >= '0' && s[i] <= '9') {
            digit++;
        } else {
            valid = false;
        }
        i++;
    }
    if (titik > 1 || digit == 0) {
        valid = false;
    }
    return valid;
}


int teksKeInt(string s) {
    int hasil, i, n;

    hasil = 0;
    n = s.length();
    i = 0;
    while (i < n) {
        hasil = hasil * 10 + (s[i] - '0');
        i++;
    }
    return hasil;
}


float teksKeFloat(string s) {
    float hasil, faktor;
    bool setelahTitik;
    int i, n;

    hasil = 0;
    faktor = 1;
    setelahTitik = false;
    n = s.length();
    i = 0;
    while (i < n) {
        if (s[i] == '.') {
            setelahTitik = true;
        } else if (!setelahTitik) {
            hasil = hasil * 10 + (s[i] - '0');
        } else {
            faktor = faktor / 10;
            hasil = hasil + (s[i] - '0') * faktor;
        }
        i++;
    }
    return hasil;
}

int bacaInt(string pesan) {
    string teks;
    bool valid;

    valid = false;
    while (!valid) {
        cout << pesan;
        cin >> teks;
        if (isAngka(teks)) {
            valid = true;
        } else {
            cout << "Input harus berupa angka bulat (tanpa huruf/spasi)!" << endl;
        }
    }
    return teksKeInt(teks);
}


float bacaFloat(string pesan) {
    string teks;
    bool valid;

    valid = false;
    while (!valid) {
        cout << pesan;
        cin >> teks;
        if (isReal(teks)) {
            valid = true;
        } else {
            cout << "Input harus berupa angka (desimal pakai titik, misal 2.5)!" << endl;
        }
    }
    return teksKeFloat(teks);
}

void cetakNasabah(adrNasabah p) {
    cout << p->id << " | " << p->nama << " | RT/RW " << p->rtrw
         << " | saldo " << p->saldo
         << " | setoran " << countSetoran(p) << endl;
}

void cetakSetoran(adrSetoran s) {
    cout << s->kode << " | " << s->jenis << " | " << s->berat << " kg x "
         << s->hargaPerKg << " | " << s->tanggal << endl;
}

void cetakBarisBST(adrNasabah p) {
    cout << "  " << p->id << " | " << p->nama << " | RT/RW " << p->rtrw
         << " | saldo " << p->saldo << endl;
}

void menuUtama(ListNasabah &L, adrBST &root) {
    int pilih;
    bool keluar;
    string id;
    float jumlah;
    bool ok;

    keluar = false;
    while (!keluar) {
        cout << endl;
        cout << "=== BANK SAMPAH KELURAHAN ===" << endl;
        cout << "1. Kelola Nasabah" << endl;
        cout << "2. Kelola Setoran" << endl;
        cout << "3. Tarik Saldo" << endl;
        cout << "4. Peringkat & Info BST" << endl;
        cout << "5. Statistik" << endl;
        cout << "0. Keluar" << endl;
        pilih = bacaInt("\nPilih Menu: ");

        if (pilih == 1) {
            menuNasabah(L, root);
        } else if (pilih == 2) {
            menuSetoran(L, root);
        } else if (pilih == 3) {
            cout << "ID nasabah : "; cin >> id;
            jumlah = bacaFloat("Jumlah tarik: ");
            tarikSaldo(L, root, id, jumlah, ok);
            if (ok) {
                cout << "Penarikan berhasil." << endl;
            } else {
                cout << "Gagal (nasabah tidak ada / saldo kurang)." << endl;
            }
        } else if (pilih == 4) {
            menuBST(root);
        } else if (pilih == 5) {
            tampilStatistik(L);
        } else if (pilih == 0) {
            cout << "Terima kasih." << endl;
            keluar = true;
        } else {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
}

void isiDataAwal(ListNasabah &L, adrBST &root) {
    adrNasabah p;
    bool ok;

    p = alokasiNasabah("N01", "Budi", "01/02");
    insertLastNasabah(L, p);
    insertBST(root, p);
    p = alokasiNasabah("N02", "Siti", "01/03");
    insertLastNasabah(L, p);
    insertBST(root, p);
    p = alokasiNasabah("N03", "Andi", "02/01");
    insertLastNasabah(L, p);
    insertBST(root, p);

    catatSetoran(L, root, "N01", "S001", "Plastik", 5, 3000, "20261101", ok);
    catatSetoran(L, root, "N02", "S002", "Kertas", 10, 2000, "20261102", ok);
    catatSetoran(L, root, "N03", "S003", "Kaca", 4, 1500, "20261103", ok);
}

void menuNasabah(ListNasabah &L, adrBST &root) {
    int pilih;
    bool keluar, ok;
    string id, nama, rtrw;
    adrNasabah p;

    keluar = false;
    while (!keluar) {
        cout << endl << "MENU NASABAH" << endl;
        cout << "1. Tambah nasabah" << endl;
        cout << "2. Hapus nasabah (beserta setorannya)" << endl;
        cout << "3. Cari nasabah" << endl;
        cout << "4. Tampilkan semua nasabah & setoran" << endl;
        cout << "5. Kembali" << endl;
        pilih = bacaInt("\nPilih Menu: ");

        if (pilih == 1) {
            cout << "ID: "; cin >> id;
             if (findNasabah(L, id) != nullptr) {
                cout << "ID sudah dipakai!" << endl;
            }
            cout << "Nama: "; cin >> nama;
            cout << "RT/RW: "; cin >> rtrw;
            p = alokasiNasabah(id, nama, rtrw);
            insertLastNasabah(L, p);
            insertBST(root, p);
            cout << "Nasabah ditambahkan." << endl;
        } else if (pilih == 2) {
            cout << "ID: "; cin >> id;
            hapusNasabahTerpadu(L, root, id, ok);
            if (ok) {
                cout << "Nasabah terhapus." << endl;
            } else {
                cout << "ID tidak ditemukan!" << endl;
            }
        } else if (pilih == 3) {
            cout << "ID: "; cin >> id;
            p = findNasabah(L, id);
            if (p != nullptr) {
                cout << p->id << " | " << p->nama << " | " << p->rtrw
                     << " | saldo " << p->saldo
                     << " | setoran " << countSetoran(p) << endl;
            } else {
                cout << "Nasabah tidak ditemukan!" << endl;
            }
        } else if (pilih == 4) {
            showAllNasabah(L);
        } else if (pilih == 5) {
            keluar = true;
        } else {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
}

void menuSetoran(ListNasabah &L, adrBST &root) {
    int pilih;
    bool keluar, ok;
    string id, kode, jenis, tanggal;
    float berat, harga;
    adrNasabah p;
    adrSetoran s;

    keluar = false;
    while (!keluar) {
        cout << endl << "MENU SETORAN" << endl;
        cout << "1. Catat setoran" << endl;
        cout << "2. Hapus setoran" << endl;
        cout << "3. Tampilkan semua setoran & pemiliknya" << endl;
        cout << "4. Cek setoran milik nasabah?" << endl;
        cout << "5. Kembali" << endl;
        pilih = bacaInt("\nPilih Menu: ");

        if (pilih == 1) {
            cout << "ID nasabah: "; cin >> id;
            cout << "Kode setoran: "; cin >> kode;
            cout << "Jenis sampah: "; cin >> jenis;
            berat = bacaFloat("Berat (kg): ");
            harga = bacaFloat("Harga per kg: ");
            cout << "Tanggal (YYYYMMDD): "; cin >> tanggal;
            catatSetoran(L, root, id, kode, jenis, berat, harga, tanggal, ok);
            if (ok) {
                p = findNasabah(L, id);
                cout << "Setoran dicatat. Saldo sekarang: " << p->saldo << endl;
            } else {
                cout << "Gagal (nasabah tidak ada / kode sudah dipakai)." << endl;
            }
        } else if (pilih == 2) {
            cout << "ID nasabah: "; cin >> id;
            cout << "Kode setoran: "; cin >> kode;
            p = findNasabah(L, id);
            if (p != nullptr) {
                deleteSetoran(p, kode, s);
                if (s != NULL) {
                    cout << "Setoran dihapus." << endl;
                } else {
                    cout << "Setoran tidak ditemukan!" << endl;
                }
            } else {
                cout << "Nasabah tidak ditemukan!" << endl;
            }
        } else if (pilih == 3) {
            showAllSetoran(L);
        } else if (pilih == 4) {
            cout << "ID nasabah: "; cin >> id;
            cout << "Kode setoran: "; cin >> kode;
            if (isRelasi(L, id, kode)) {
                cout << "Ya, setoran tersebut milik nasabah itu." << endl;
            } else {
                cout << "Tidak berelasi." << endl;
            }
        } else if (pilih == 5) {
            keluar = true;
        } else {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
}

void menuBST(adrBST root) {
    int pilih;
    bool keluar;
    adrBST m;

    keluar = false;
    while (!keluar) {
        cout << endl << "MENU PERINGKAT & BST" << endl;
        cout << "1. Papan peringkat (saldo tertinggi)" << endl;
        cout << "2. Traversal in-order" << endl;
        cout << "3. Traversal pre-order" << endl;
        cout << "4. Traversal post-order" << endl;
        cout << "5. Min, max, tinggi, jumlah node" << endl;
        cout << "6. Kembali" << endl;
        pilih = bacaInt("\nPilih Menu: ");

        if (pilih == 1) {
            tampilPeringkat(root);
        } else if (pilih == 2) {
            inOrder(root);
        } else if (pilih == 3) {
            preOrder(root);
        } else if (pilih == 4) {
            postOrder(root);
        } else if (pilih == 5) {
            m = minBST(root);
            if (m != NULL) {
                cout << "Min   : " << m->data->nama << " (" << m->data->saldo << ")" << endl;
                m = maxBST(root);
                cout << "Max   : " << m->data->nama << " (" << m->data->saldo << ")" << endl;
            } else {
                cout << "BST kosong." << endl;
            }
            cout << "Tinggi: " << tinggiBST(root) << endl;
            cout << "Node  : " << jumlahNodeBST(root) << endl;
        } else if (pilih == 6) {
            keluar = true;
        } else {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
}
void createList(ListNasabah &L){
    L.first = nullptr;
    L.last = nullptr;
}

adrNasabah alokasiNasabah(string id, string nama, string rtrw){
    adrNasabah p;
    p = new Nasabah;
    p->id = id;
    p->nama = nama;
    p->rtrw = rtrw;
    p->saldo = 0;
    p->firstSetoran = nullptr;
    p->next = nullptr;
    return p;
}
adrSetoran alokasiSetoran(string kode, string jenis, float berat, float hargaPerKg, string tanggal){
    adrSetoran s;
    s = new Setoran;
    s->kode = kode;
    s->jenis = jenis;
    s->berat = berat;
    s->hargaPerKg = hargaPerKg;
    s->tanggal = tanggal;
    s->next = nullptr;
    return s;
}

void insertLastNasabah(ListNasabah &L, adrNasabah p){
    if (L.first == nullptr) {
        L.first = p;
    } else {
        L.last->next = p;
    }
    L.last = p;
}

void insertFirstSetoran(adrNasabah p, adrSetoran s){
    s->next = p->firstSetoran;
    p->firstSetoran = s;
}

void deleteNasabah(ListNasabah &L, string id, adrNasabah &p){
    adrNasabah prev;
    prev = nullptr;
    p = L.first;
    while (p != nullptr && p->id != id) {
        prev = p;
        p = p->next;
    }
    if (p == nullptr) {
        return;
    }
    if (prev == nullptr) {
        L.first = p->next;
    }else {
        prev->next = p->next;
    }
    if (p == L.last) {
        L.last = prev;
        p->next = nullptr;
    }
}

void deleteSetoran(adrNasabah p, string kode, adrSetoran &s){
    adrSetoran prev;
    prev = nullptr;
    s = nullptr;
    if (p == nullptr) {
        return;
    }
    s = p->firstSetoran;
    while (s != nullptr && s->kode != kode) {
        prev = s;
        s = s->next;
    }
    if (s == nullptr){
      return;
    }
    if (prev == nullptr) {
        p->firstSetoran = s->next;
    }else {
        prev->next = s->next;
        s->next = nullptr;
    }
}

adrNasabah findNasabah(ListNasabah L, string id){
    adrNasabah p;
    p = L.first;
    while (p != nullptr && p->id != id) {
        p = p->next;
    }
    return p;
}

adrSetoran findSetoran(adrNasabah p, string kode){
    adrSetoran s;
    if (p == nullptr){
       return nullptr;
    }
    s = p->firstSetoran;
    while (s != nullptr && s->kode != kode) {
       s = s->next;
    }
    return s;
}

adrSetoran findSetoranGlobal(ListNasabah L, string kode, adrNasabah &pemilik){
    adrSetoran s;
    s = nullptr;
    pemilik = L.first;
    while (pemilik != nullptr && s == nullptr) {
        s = findSetoran(pemilik, kode);
        if (s == nullptr) {
            pemilik = pemilik->next;
        }
    }
    return s;
}

bool isRelasi(ListNasabah L, string id, string kode){
    adrNasabah p = findNasabah(L, id);
    adrSetoran s = findSetoran(p, kode);
    return s != nullptr;
}

void showAllNasabah(ListNasabah L){
    adrNasabah p;
     if (L.first == nullptr) {
        cout << "Belum ada nasabah." << endl;
        return;
    }
    p = L.first;
    while (p != nullptr) {
        cetakNasabah(p);
        p = p->next;
    }
}

void showAllSetoran(ListNasabah L){
     if (L.first == nullptr) {
        cout << "Belum ada nasabah." << endl;
        return;
    }

    adrNasabah p = L.first;
    while (p != nullptr) {
        cout << "\n[" << p->id << "] " << p->nama << endl;
        if (p->firstSetoran == nullptr) {
            cout << "  (belum ada setoran)" << endl;
        }
        adrSetoran s = p->firstSetoran;
        while (s != nullptr) {
            cout << "  ";
            cetakSetoran(s);
            s = s->next;
        }
        p = p->next;
    }
}
int countNasabah(ListNasabah L){
    int n;
    n = 0;
    adrNasabah p = L.first;
    while (p != nullptr) {
        n++;
        p = p->next;
    }
    return n;
}
int countSetoran(adrNasabah p){
    int n;
    n = 0;
    if (p != nullptr) {
        adrSetoran s = p->firstSetoran;
        while (s != nullptr) {
            n++;
            s = s->next;
        }
    }
    return n;
}

void createBST(adrBST &root) {
    root = nullptr;
}

adrBST alokasiNodeBST(adrNasabah p) {
    adrBST n;
    n = new NodeBST;
    n->data = p;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

void insertBST(adrBST &root, adrNasabah p) {
    if (root == NULL) {
        root = alokasiNodeBST(p);
    } else if (p->saldo < root->data->saldo) {
        insertBST(root->left, p);
    } else {
        insertBST(root->right, p);
    }
}

adrBST searchBST(adrBST root, float saldo, string id) {
    adrBST hasil;
    if (root == nullptr) {
        hasil = nullptr;
    } else if (saldo < root->data->saldo) {
        hasil = searchBST(root->left, saldo, id);
    } else if (saldo == root->data->saldo && root->data->id == id) {
        hasil = root;
    } else {
        hasil = searchBST(root->right, saldo, id);
    }
    return hasil;
}

adrBST minBST(adrBST root) {
    adrBST p;
    p = root;
    if (p != nullptr) {
        while (p->left != nullptr) {
            p = p->left;
        }
    }
    return p;
}

adrBST maxBST(adrBST root) {
    adrBST p;
    p = root;
    if (p != nullptr) {
        while (p->right != nullptr) {
            p = p->right;
        }
    }
    return p;
}

void deleteBST(adrBST &root, float saldo, string id) {
    adrBST hapus, pengganti;

    if (root != nullptr) {
        if (saldo < root->data->saldo) {
            deleteBST(root->left, saldo, id);
        } else if ((saldo == root->data->saldo) && (root->data->id == id)) {
            hapus = root;
            if ((root->left == nullptr) && (root->right == nullptr)) {
                root = NULL;
                delete hapus;
            } else if (root->left == nullptr) {
                root = root->right;
                delete hapus;
            } else if (root->right == nullptr) {
                root = root->left;
                delete hapus;
            } else {
                pengganti = minBST(root->right);
                root->data = pengganti->data;
                deleteBST(root->right, pengganti->data->saldo, pengganti->data->id);
            }
        } else {
            deleteBST(root->right, saldo, id);
        }
    }
}

void inOrder(adrBST root) {
    if (root != nullptr) {
        inOrder(root->left);
        cetakBarisBST(root->data);
        inOrder(root->right);
    }
}

void preOrder(adrBST root) {
    if (root != nullptr) {
        cetakBarisBST(root->data);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cetakBarisBST(root->data);
    }
}

void reverseInOrder(adrBST root) {
    if (root != nullptr) {
        reverseInOrder(root->right);
        cetakBarisBST(root->data);
        reverseInOrder(root->left);
    }
}


int tinggiBST(adrBST root) {
    int kiri, kanan, hasil;
    if (root == nullptr) {
        hasil = 0;
    } else {
        kiri = tinggiBST(root->left);
        kanan = tinggiBST(root->right);
        if (kiri > kanan) {
            hasil = 1 + kiri;
        } else {
            hasil = 1 + kanan;
        }
    }
    return hasil;
}

int jumlahNodeBST(adrBST root) {
    int hasil;
    if (root == nullptr) {
        hasil = 0;
    } else {
        hasil = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return hasil;
}

void updateSaldoDanBST(adrBST &root, adrNasabah p, float saldoBaru) {
    deleteBST(root, p->saldo, p->id);

    p->saldo = saldoBaru;

    insertBST(root, p);
}

void catatSetoran(ListNasabah &L, adrBST &root, string idNasabah, string kode, string jenis, float berat, float hargaPerKg, string tanggal, bool &ok) {
    adrNasabah p, pemilik;
    adrSetoran s;
    float saldoBaru;

    ok = false;

    p = findNasabah(L, idNasabah);

    if (p == nullptr) {
        return;
    }

    if (findSetoranGlobal(L, kode, pemilik) != nullptr) {
        return;
    }

    if (berat <= 0 || hargaPerKg <= 0) {
        return;
    }

    s = alokasiSetoran(kode, jenis, berat, hargaPerKg, tanggal);

    insertFirstSetoran(p, s);

    saldoBaru = p->saldo + (berat * hargaPerKg);

    updateSaldoDanBST(root, p, saldoBaru);

    ok = true;
}

void tarikSaldo(ListNasabah &L, adrBST &root, string idNasabah, float jumlah, bool &ok) {
    adrNasabah p;
    float saldoBaru;

    ok = false;

    p = findNasabah(L, idNasabah);

    if (p == nullptr) {
        return;
    }

    if (jumlah <= 0 || p->saldo < jumlah) {
        return;
    }

    saldoBaru = p->saldo - jumlah;

    updateSaldoDanBST(root, p, saldoBaru);

    ok = true;
}

void tampilPeringkat(adrBST root) {
    if (root == nullptr) {
        cout << "BST kosong." << endl;
        return;
    }

    cout << endl;
    cout << "===== PERINGKAT NASABAH =====" << endl;

    reverseInOrder(root);
}

float totalBeratJenis(ListNasabah L, string jenis) {
    float total;
    adrNasabah p;
    adrSetoran s;

    total = 0;
    p = L.first;
    while (p != nullptr) {
        s = p->firstSetoran;
        while (s != nullptr) {
            if (s->jenis == jenis) {
                total = total + s->berat;
            }
            s = s->next;
        }
        p = p->next;
    }
    return total;
}


int jumlahSetoranRTRW(ListNasabah L, string rtrw) {
    int total;
    adrNasabah p;

    total = 0;
    p = L.first;
    while (p != nullptr) {
        if (p->rtrw == rtrw) {
            total = total + countSetoran(p);
        }
        p = p->next;
    }
    return total;
}

void tampilStatistik(ListNasabah L) {
    adrNasabah p;
    adrSetoran s;
    int totalNasabah, totalSetoran;
    float totalSaldo;
    string jenisTerbanyak, rtrwTerbanyak;
    float beratMax, beratJenis;
    int setoranMax, setoranRtrw;

    totalNasabah = 0;
    totalSetoran = 0;
    totalSaldo = 0;
    jenisTerbanyak = "";
    rtrwTerbanyak = "";
    beratMax = 0;
    setoranMax = 0;

    p = L.first;
    while (p != nullptr) {
        totalNasabah++;
        totalSetoran += countSetoran(p);
        totalSaldo += p->saldo;

        s = p->firstSetoran;
        while (s != nullptr) {
            beratJenis = totalBeratJenis(L, s->jenis);
            if (beratJenis > beratMax) {
                beratMax = beratJenis;
                jenisTerbanyak = s->jenis;
            }
            s = s->next;
        }

        setoranRtrw = jumlahSetoranRTRW(L, p->rtrw);
        if (setoranRtrw > setoranMax) {
            setoranMax = setoranRtrw;
            rtrwTerbanyak = p->rtrw;
        }

        p = p->next;
    }

    cout << endl;
    cout << "===== STATISTIK BANK SAMPAH =====" << endl;
    cout << "Jumlah nasabah : " << totalNasabah << endl;
    cout << "Jumlah setoran : " << totalSetoran << endl;
    cout << "Total saldo    : Rp" << totalSaldo << endl;
    if (setoranMax > 0) {
        cout << "Jenis sampah terbanyak (berat) : " << jenisTerbanyak
             << " (" << beratMax << " kg)" << endl;
        cout << "RT/RW setoran terbanyak        : " << rtrwTerbanyak
             << " (" << setoranMax << " setoran)" << endl;
    } else {
        cout << "Jenis sampah terbanyak         : belum ada setoran" << endl;
        cout << "RT/RW setoran terbanyak        : belum ada setoran" << endl;
    }
}

void hapusNasabahTerpadu(ListNasabah &L, adrBST &root, string id, bool &ok) {
    adrNasabah p;
    adrSetoran s;
    adrSetoran hapus;

    ok = false;

    p = findNasabah(L, id);

    if (p == nullptr) {
        return;
    }

    deleteBST(root, p->saldo, p->id);

    s = p->firstSetoran;

    while (s != nullptr) {
        hapus = s;
        s = s->next;
        delete hapus;
    }

    p->firstSetoran = nullptr;

    deleteNasabah(L, id, p);

    delete p;

    p = nullptr;

    ok = true;
}
