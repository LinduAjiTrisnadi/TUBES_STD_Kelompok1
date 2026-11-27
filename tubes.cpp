#include "list h"
#include <iostream>

void createListNasabah(List_Nasabah &L){
  L.first = nullptr;
}

void createListSetoran(List_setoran &L){
  L.first = nullptr;
}

Adr_Nasabah newElmNasabah(infotype_Nasabah x){
  Adr_Nasabah p;
  p = new Elm_Nasabah;
  p->info = x;
  p->next = nullptr;
  createListSetoran(p->Setoran);
  return p;
}

Adr_Setoran newElmSetoran(infotype_Setoran x){
  Adr_Setoran p;
  p = new Elm_Setoran;
  p->info = x;
  p->next = nullptr;
  return p;
}

void insertLastNasabah(List_Nasabah &L, Adr_Nasabah p){
  Adr_Nasabah q;
  if (L.first == nullptr){
    L.first = p;
  }else {
    q = L.first;
    while (q->next != nullptr){
      q = q->next;
      q->next = p;
    }
  }
}

void insertLastSetoran(List_Setoran &L, Adr_Setoran p){
  Adr_setoran q;
  if (L.first == nullptr){
    L.first = p;
  }else {
    q = L.first;
    while (q->next != nullptr){
      q = q->next;
      q->next = p;
    }
  }
}

Adr_Nasabah findNasabah(List_Nasabah &L, string id){
  Adr_Nasabah p;
  p = L.first;
  while (p != nullptr){
    if (p->info.id == id){
      return p;
    }
     p = p->next;
  }
  return nullptr;
}

bool Minimum(Adr_Nasabah p, Adr_nasabah q){
  bool found;
  found = false;
    if (a->info.saldo != b->info.saldo) {
        if (a->info.saldo < b->info.saldo) {
            found = true;
        }
    } else {
        if (a->info.id < b->info.id) {
            found = true;
        }
    }
    return found;
}
