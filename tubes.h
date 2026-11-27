#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>
#define Nil NULL
using namespace std;
typedef struct Infotype_Setoran {
    string kode;
    string jenis;
    float berat;
    int harga_per_kg;
    string tanggal;
};

typedef struct Elm_Setoran *Adr_Setoran;
typedef struct Elm_Setoran {
    Infotype_Setoran info;
    Adr_Setoran next;
};

typedef struct List_Setoran {
    Adr_Setoran first;
};

typedef struct Infotype_Nasabah {
    string id;
    string nama;
    string rtrw;
    int saldo;
};

typedef struct Elm_Nasabah *Adr_Nasabah;
typedef struct Elm_Nasabah {
    Infotype_Nasabah info;
    Adr_Nasabah next;
    List_Setoran setoran;
};

typedef struct List_Nasabah {
    Adr_Nasabah first;
};

void createListNasabah(List_Nasabah &L);
void createListSetoran(List_Setoran &L);
Adr_Nasabah newElmNasabah(Infotype_Nasabah x);
Adr_Setoran newElmSetoran(Infotype_Setoran x);
void insertLastNasabah(List_Nasabah &L, Adr_Nasabah P);
void insertLastSetoran(List_Setoran &L, Adr_Setoran P);
Adr_Nasabah findNasabah(List_Nasabah L, string id);
bool Minimum(Adr_Nasabah p, Adr_nasabah q);

#endif // TUBES_H_INCLUDED
