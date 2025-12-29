#ifndef GUDANG_H_INCLUDED
#define GUDANG_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct ElmRak *adrRak;
typedef struct ElmBarang *adrBarang;

struct ElmBarang {
    string namaBarang;
    int stok;
    string tanggalMasuk;
    adrBarang nextBarang;
};

struct ElmRak {
    string namaRak;
    string lokasiRak;
    adrBarang listBarang;
    adrRak nextRak;
};

struct ListGudang {
    adrRak first;
};

void createList(ListGudang &L);

adrRak createRak(string nama, string lokasi);
adrBarang createBarang(string nama, int stok, string tglMasuk);

void insertRak(ListGudang &L, adrRak P);
adrRak searchRak(ListGudang L, string namaRak);

void insertBarang(ListGudang &L, string namaRak, adrBarang P);
void deleteBarang(ListGudang &L, string namaRak, string namaBarang, string tglKeluar);

void searchBarang(ListGudang L, string namaBarang);


void showAllRak(ListGudang L);
void showSpecificRak(ListGudang L, string nama);
void showMinMax(ListGudang L);

#endif // GUDANG_H_INCLUDED
