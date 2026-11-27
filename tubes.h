#ifndef BANK_SAMPAH_H
#define BANK_SAMPAH_H

#include <string>
using namespace std;

/* =====================================================================
   BANK SAMPAH KELURAHAN
   MLL-00 (1-N): Nasabah (parent) -> Setoran (child)
   BST peringkat nasabah, key = saldo
   ===================================================================== */

/* ---------------------------------------------------------------------
   BAGIAN 1 - TIPE BENTUKAN MLL
   Insert parent : insert LAST  (urutan pendaftaran)
   Insert child  : insert FIRST (setoran terbaru di depan)
   --------------------------------------------------------------------- */
typedef struct Setoran *adrSetoran;
typedef struct Nasabah *adrNasabah;

struct Setoran {
    string kode, jenis, tanggal;      // tanggal format YYYYMMDD
    float berat;                      // kg
    float hargaPerKg;
    adrSetoran next;
};

struct Nasabah {
    string id, nama, rtrw;
    float saldo;
    adrSetoran firstSetoran;          // list child milik nasabah ini
    adrNasabah next;
};

struct ListNasabah {
    adrNasabah first;
    adrNasabah last;
};

/* ---------------------------------------------------------------------
   BAGIAN 2 - TIPE BENTUKAN BST
   Node menyimpan POINTER ke Nasabah (bukan salinan data).
   Key kembar: saldo yang SAMA ditaruh di subtree KANAN.
   Pencocokan saat search/delete memakai pasangan (saldo, id).
   --------------------------------------------------------------------- */
typedef struct NodeBST *adrBST;

struct NodeBST {
    adrNasabah data;                  // key = data->saldo
    adrBST left, right;
};

/* =====================================================================
   OPERASI MLL
   ===================================================================== */

/* ---------- Primitif ---------- */
// I.S. sembarang; F.S. L kosong (first = last = NULL)
void createList(ListNasabah &L);

// I.S. sembarang; F.S. mengembalikan elemen baru (saldo 0, list setoran kosong)
adrNasabah alokasiNasabah(string id, string nama, string rtrw);
adrSetoran alokasiSetoran(string kode, string jenis, float berat, float hargaPerKg, string tanggal);

// I.S. L mungkin kosong; F.S. p menjadi elemen terakhir L
void insertLastNasabah(ListNasabah &L, adrNasabah p);

// I.S. p valid; F.S. s menjadi setoran pertama milik p
void insertFirstSetoran(adrNasabah p, adrSetoran s);

// I.S. L terdefinisi, id ada atau tidak; F.S. nasabah beserta SEMUA
// setorannya terhapus dari L, hasil di p (NULL jika tidak ada).
// Catatan: hapus dulu node BST-nya sebelum memanggil ini.
void deleteNasabah(ListNasabah &L, string id, adrNasabah &p);

// I.S. nasabah p valid; F.S. setoran berkode 'kode' terlepas dari p
// (s = NULL jika tidak ditemukan)
void deleteSetoran(adrNasabah p, string kode, adrSetoran &s);

/* ---------- Pencarian ---------- */
// mengembalikan alamat nasabah berID 'id', atau NULL
adrNasabah findNasabah(ListNasabah L, string id);
// mengembalikan alamat setoran berkode 'kode' milik p, atau NULL
adrSetoran findSetoran(adrNasabah p, string kode);
// mencari setoran 'kode' di seluruh nasabah; pemiliknya di 'pemilik'
adrSetoran findSetoranGlobal(ListNasabah L, string kode, adrNasabah &pemilik);
// true jika setoran 'kode' milik nasabah 'id'
bool isRelasi(ListNasabah L, string id, string kode);

/* ---------- Tampilan & hitung ---------- */
// I.S. L terdefinisi; F.S. seluruh nasabah beserta setorannya tercetak
void showAllNasabah(ListNasabah L);
// I.S. L terdefinisi; F.S. seluruh setoran beserta pemiliknya tercetak
void showAllSetoran(ListNasabah L);
int countNasabah(ListNasabah L);
int countSetoran(adrNasabah p);

/* =====================================================================
   OPERASI BST
   ===================================================================== */

/* ---------- Primitif ---------- */
// F.S. root = NULL
void createBST(adrBST &root);
adrBST alokasiNodeBST(adrNasabah p);

// I.S. root mungkin kosong; F.S. p masuk ke BST (saldo >= node -> kanan)
void insertBST(adrBST &root, adrNasabah p);

// I.S. root mungkin kosong; F.S. node dengan saldo & id sesuai terhapus
// (kasus daun, satu anak, dua anak -> pengganti: minimum subtree kanan)
void deleteBST(adrBST &root, float saldo, string id);

// mengembalikan node dengan saldo & id sesuai, atau NULL
adrBST searchBST(adrBST root, float saldo, string id);

/* ---------- Traversal ---------- */
void inOrder(adrBST root);          // saldo naik
void preOrder(adrBST root);
void postOrder(adrBST root);
void reverseInOrder(adrBST root);   // saldo turun (papan peringkat)

/* ---------- Informasi ---------- */
adrBST minBST(adrBST root);         // NULL jika kosong
adrBST maxBST(adrBST root);
int tinggiBST(adrBST root);         // pohon kosong = 0
int jumlahNodeBST(adrBST root);

/* =====================================================================
   FUNGSIONALITAS KHUSUS (wajib), masing-masing subprogram sendiri
   ===================================================================== */

// Prosedur bantu: SATU-SATUNYA tempat saldo diubah.
// I.S. p ada di BST dengan saldo lama; F.S. saldo p = saldoBaru dan
// posisi p di BST diperbarui (hapus node lama -> ubah saldo -> insert lagi)
void updateSaldoDanBST(adrBST &root, adrNasabah p, float saldoBaru);

// 1. Catat setoran
// I.S. L, root terdefinisi; F.S. jika nasabah 'idNasabah' ada, setoran baru
// masuk list child (insert first), saldo += berat * hargaPerKg, BST diperbarui.
// ok = false jika nasabah tidak ada atau kode setoran sudah dipakai.
void catatSetoran(ListNasabah &L, adrBST &root, string idNasabah, string kode, string jenis, float berat, float hargaPerKg, string tanggal, bool &ok);

// 2. Tarik saldo
// F.S. jika saldo >= jumlah: saldo berkurang dan BST diperbarui, ok = true;
// jika tidak, data tidak berubah dan ok = false.
void tarikSaldo(ListNasabah &L, adrBST &root, string idNasabah,
                float jumlah, bool &ok);

// 3. Papan peringkat (reverse in-order, saldo tertinggi dulu)
void tampilPeringkat(adrBST root);

// 4. Statistik
// F.S. jenis sampah dengan total berat terbanyak dan RT/RW dengan
// jumlah setoran terbanyak tercetak (penelusuran seluruh MLL).
void tampilStatistik(ListNasabah L);

// Penghapusan terpadu: hapus node BST dulu, baru hapus dari MLL
void hapusNasabahTerpadu(ListNasabah &L, adrBST &root, string id, bool &ok);

/* =====================================================================
   ANTARMUKA MENU (implementasi di bank_sampah.cpp)
   ===================================================================== */
// I.S. L dan root terdefinisi; F.S. menu utama berjalan sampai pengguna keluar
void menuUtama(ListNasabah &L, adrBST &root);
void menuNasabah(ListNasabah &L, adrBST &root);
void menuSetoran(ListNasabah &L, adrBST &root);
void menuBST(adrBST root);
// I.S. L dan root kosong; F.S. terisi 3 nasabah dan 4 setoran contoh
void isiDataAwal(ListNasabah &L, adrBST &root);

#endif
