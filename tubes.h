#ifndef TUBES_H
#define TUBES_H

#include <string>
using namespace std;

typedef struct Setoran *adrSetoran;
typedef struct Nasabah *adrNasabah;

struct Setoran {
    string kode, jenis, tanggal;
    float berat;
    float hargaPerKg;
    adrSetoran next;
};

struct Nasabah {
    string id, nama, rtrw;
    float saldo;
    adrSetoran firstSetoran;
    adrNasabah next;
};

struct ListNasabah {
    adrNasabah first;
    adrNasabah last;
};

typedef struct NodeBST *adrBST;

struct NodeBST {
    adrNasabah data;
    adrBST left, right;
};

bool isAngka(string s);
bool isReal(string s);
int teksKeInt(string s);
float teksKeFloat(string s);
int bacaInt(string pesan);
float bacaFloat(string pesan);

void menuUtama(ListNasabah &L, adrBST &root);
void menuNasabah(ListNasabah &L, adrBST &root);
void menuSetoran(ListNasabah &L, adrBST &root);
void menuBST(adrBST root);
void isiDataAwal(ListNasabah &L, adrBST &root);

void cetakNasabah(adrNasabah p);
void cetakSetoran(adrSetoran s);
void cetakBarisBST(adrNasabah p);

void createList(ListNasabah &L);
adrNasabah alokasiNasabah(string id, string nama, string rtrw);
adrSetoran alokasiSetoran(string kode, string jenis, float berat, float hargaPerKg, string tanggal);
void insertLastNasabah(ListNasabah &L, adrNasabah p);
void insertFirstSetoran(adrNasabah p, adrSetoran s);

void deleteNasabah(ListNasabah &L, string id, adrNasabah &p);

void deleteSetoran(adrNasabah p, string kode, adrSetoran &s);

adrNasabah findNasabah(ListNasabah L, string id);
adrSetoran findSetoran(adrNasabah p, string kode);
adrSetoran findSetoranGlobal(ListNasabah L, string kode, adrNasabah &pemilik);
bool isRelasi(ListNasabah L, string id, string kode);

void showAllNasabah(ListNasabah L);
void showAllSetoran(ListNasabah L);
int countNasabah(ListNasabah L);
int countSetoran(adrNasabah p);

void createBST(adrBST &root);
adrBST alokasiNodeBST(adrNasabah p);

void insertBST(adrBST &root, adrNasabah p);

void deleteBST(adrBST &root, float saldo, string id);

adrBST searchBST(adrBST root, float saldo, string id);

void inOrder(adrBST root);
void preOrder(adrBST root);
void postOrder(adrBST root);
void reverseInOrder(adrBST root);

adrBST minBST(adrBST root);
adrBST maxBST(adrBST root);
int tinggiBST(adrBST root);
int jumlahNodeBST(adrBST root);

void updateSaldoDanBST(adrBST &root, adrNasabah p, float saldoBaru);

void catatSetoran(ListNasabah &L, adrBST &root, string idNasabah, string kode, string jenis, float berat, float hargaPerKg, string tanggal, bool &ok);

void tarikSaldo(ListNasabah &L, adrBST &root, string idNasabah, float jumlah, bool &ok);

void tampilPeringkat(adrBST root);

float totalBeratJenis(ListNasabah L, string jenis);
int jumlahSetoranRTRW(ListNasabah L, string rtrw);
void tampilStatistik(ListNasabah L);

void hapusNasabahTerpadu(ListNasabah &L, adrBST &root, string id, bool &ok);


#endif
