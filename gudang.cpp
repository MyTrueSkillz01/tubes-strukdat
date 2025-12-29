#include "gudang.h"

void createList(ListGudang &L) {
    L.first = NULL;
}

adrRak createRak(string nama, string lokasi) {
    adrRak P = new ElmRak;
    P->namaRak = nama;
    P->lokasiRak = lokasi;
    P->listBarang = NULL;
    P->nextRak = NULL;
    return P;
}

adrBarang createBarang(string nama, int stok, string tglMasuk) {
    adrBarang P = new ElmBarang;
    P->namaBarang = nama;
    P->stok = stok;
    P->tanggalMasuk = tglMasuk;
    P->nextBarang = NULL;
    return P;
}

void insertRak(ListGudang &L, adrRak P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrRak Q = L.first;
        while (Q->nextRak != NULL) {
            Q = Q->nextRak;
        }
        Q->nextRak = P;
    }
}

adrRak searchRak(ListGudang L, string namaRak) {
    adrRak P = L.first;
    while (P != NULL) {
        if (P->namaRak == namaRak) {
            return P;
        }
        P = P->nextRak;
    }
    return NULL;
}

void insertBarang(ListGudang &L, string namaRak, adrBarang P) {
    adrRak rakTujuan = searchRak(L, namaRak);

    if (rakTujuan != NULL) {
        if (rakTujuan->listBarang == NULL) {
            rakTujuan->listBarang = P;
        } else {
            adrBarang Q = rakTujuan->listBarang;
            while (Q->nextBarang != NULL) {
                Q = Q->nextBarang;
            }
            Q->nextBarang = P;
        }
        cout << "[SUKSES] Barang " << P->namaBarang << " masuk ke Rak " << namaRak << "." << endl;
    } else {
        cout << "[ERROR] Rak " << namaRak << " tidak ditemukan!" << endl;
    }
}

void deleteBarang(ListGudang &L, string namaRak, string namaBarang, string tglKeluar) {
    adrRak rakTujuan = searchRak(L, namaRak);

    if (rakTujuan != NULL) {
        adrBarang P = rakTujuan->listBarang;
        adrBarang prev = NULL;
        bool found = false;

        while (P != NULL && !found) {
            if (P->namaBarang == namaBarang) {
                found = true;
            } else {
                prev = P;
                P = P->nextBarang;
            }
        }

        if (found) {
            cout << "\n======= RESI BARANG KELUAR =======" << endl;
            cout << "Item       : " << P->namaBarang << endl;
            cout << "Asal Rak   : " << rakTujuan->namaRak << endl;
            cout << "Tgl Masuk  : " << P->tanggalMasuk << endl;
            cout << "Tgl Keluar : " << tglKeluar << endl;
            cout << "==================================" << endl;

            if (prev == NULL) {
                rakTujuan->listBarang = P->nextBarang;
            } else {
                prev->nextBarang = P->nextBarang;
            }
            delete P;
        } else {
            cout << "[INFO] Barang tidak ditemukan di rak ini." << endl;
        }
    } else {
        cout << "[ERROR] Rak tidak ditemukan." << endl;
    }
}

void searchBarang(ListGudang L, string namaBarang) {
    adrRak P = L.first;
    bool ketemu = false;

    cout << "\n--- Hasil Pencarian: " << namaBarang << " ---" << endl;
    while (P != NULL) {
        adrBarang C = P->listBarang;
        while (C != NULL) {
            if (C->namaBarang == namaBarang) {
                cout << "- Ditemukan di Rak " << P->namaRak
                     << " (" << P->lokasiRak << ") | Stok: " << C->stok
                     << " | Masuk: " << C->tanggalMasuk << endl;
                ketemu = true;
            }
            C = C->nextBarang;
        }
        P = P->nextRak;
    }
    if (!ketemu) cout << "Barang tidak ditemukan di gudang." << endl;
}

void sortBarangByStok(adrBarang first) {
    if (first == NULL) return;

    bool swapped;
    adrBarang ptr1;
    adrBarang lptr = NULL;

    do {
        swapped = false;
        ptr1 = first;

        while (ptr1->nextBarang != lptr) {
            if (ptr1->stok < ptr1->nextBarang->stok) {
                string tempNama = ptr1->namaBarang;
                int tempStok = ptr1->stok;
                string tempTgl = ptr1->tanggalMasuk;

                ptr1->namaBarang = ptr1->nextBarang->namaBarang;
                ptr1->stok = ptr1->nextBarang->stok;
                ptr1->tanggalMasuk = ptr1->nextBarang->tanggalMasuk;

                ptr1->nextBarang->namaBarang = tempNama;
                ptr1->nextBarang->stok = tempStok;
                ptr1->nextBarang->tanggalMasuk = tempTgl;

                swapped = true;
            }
            ptr1 = ptr1->nextBarang;
        }
        lptr = ptr1;
    } while (swapped);
}


void showAllRak(ListGudang L) {
    adrRak P = L.first;
    if (P == NULL) { cout << "Gudang Kosong." << endl; return; }

    cout << "\n=== DAFTAR SEMUA RAK & BARANG (SORTED STOK) ===" << endl;
    while (P != NULL) {
        sortBarangByStok(P->listBarang);

        int count = 0;
        adrBarang Q = P->listBarang;
        while (Q != NULL) { count++; Q = Q->nextBarang; }

        cout << "[RAK: " << P->namaRak << " (" << P->lokasiRak << ")] -> Isi: " << count << " item" << endl;

        adrBarang C = P->listBarang;
        if (C == NULL) cout << "   (Rak Kosong)" << endl;
        while (C != NULL) {
            cout << "   -> " << C->namaBarang << " (Stok: " << C->stok << ")" << endl;
            C = C->nextBarang;
        }
        cout << "--------------------------------" << endl;
        P = P->nextRak;
    }
}

void showSpecificRak(ListGudang L, string nama) {
    adrRak P = searchRak(L, nama);

    if (P == NULL) {
        cout << "[INFO] Rak '" << nama << "' tidak ditemukan." << endl;
    } else {
        sortBarangByStok(P->listBarang);

        int count = 0;
        adrBarang Q = P->listBarang;
        while (Q != NULL) { count++; Q = Q->nextBarang; }

        cout << "\n=== DETAIL RAK: " << P->namaRak << " (SORTED STOK) ===" << endl;
        cout << "Lokasi      : " << P->lokasiRak << endl;
        cout << "Total Barang: " << count << endl;
        cout << "Daftar Isi  :" << endl;

        adrBarang C = P->listBarang;
        if (C == NULL) cout << "   (Kosong)" << endl;
        while (C != NULL) {
            cout << "   -> " << C->namaBarang
                 << " [Stok: " << C->stok
                 << " | Masuk: " << C->tanggalMasuk << "]" << endl;
            C = C->nextBarang;
        }
        cout << "================================" << endl;
    }
}

void showMinMax(ListGudang L) {
    adrRak P = L.first;
    if (P == NULL) { cout << "\n[INFO] Gudang Kosong." << endl; return; }

    int totalRak = 0;
    while (P != NULL) { totalRak++; P = P->nextRak; }

    struct DataRak { string nama; int jumlah; };
    DataRak* arrRak = new DataRak[totalRak];

    P = L.first;
    int idx = 0;
    while (P != NULL) {
        int count = 0;
        adrBarang C = P->listBarang;
        while (C != NULL) { count++; C = C->nextBarang; }
        arrRak[idx].nama = P->namaRak;
        arrRak[idx].jumlah = count;
        idx++;
        P = P->nextRak;
    }

    for (int i = 0; i < totalRak - 1; i++) {
        for (int j = 0; j < totalRak - i - 1; j++) {
            if (arrRak[j].jumlah > arrRak[j + 1].jumlah) {
                DataRak temp = arrRak[j];
                arrRak[j] = arrRak[j + 1];
                arrRak[j + 1] = temp;
            }
        }
    }

    cout << "\n=== STATISTIK STOK PER RAK (SORTED) ===" << endl;
    for (int i = 0; i < totalRak; i++) {
        cout << "   [Rak " << arrRak[i].nama << "]\t: " << arrRak[i].jumlah << " item" << endl;
    }
    cout << "----------------------------------" << endl;
    cout << ">> Rak dengan barang Terbanyak  : " << arrRak[0].nama << " (" << arrRak[0].jumlah << ")" << endl;
    cout << ">> Rak dengan barang Terdikit : " << arrRak[totalRak - 1].nama << " (" << arrRak[totalRak - 1].jumlah << ")" << endl;
    cout << "==================================" << endl;

    delete[] arrRak;
}
