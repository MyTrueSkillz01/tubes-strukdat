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
        cout << "[SUKSES] Barang " << P->namaBarang << " (Tgl: " << P->tanggalMasuk << ") masuk ke Rak " << namaRak << "." << endl;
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

void traversePreOrder(ListGudang L) {
    adrRak P = L.first;
    if (P == NULL) { cout << "Gudang Kosong." << endl; return; }

    cout << "\n=== TRAVERSAL PRE-ORDER (Rak -> Barang) ===" << endl;
    while (P != NULL) {
        cout << "[RAK: " << P->namaRak << " - " << P->lokasiRak << "]" << endl;

        adrBarang C = P->listBarang;
        if (C == NULL) cout << "   (Kosong)" << endl;
        while (C != NULL) {
            cout << "   -> " << C->namaBarang << " (Stok: " << C->stok << ")" << endl;
            C = C->nextBarang;
        }
        cout << "--------------------------------" << endl;
        P = P->nextRak;
    }
}

void traversePostOrder(ListGudang L) {
    adrRak P = L.first;
    if (P == NULL) { cout << "Gudang Kosong." << endl; return; }

    cout << "\n=== TRAVERSAL POST-ORDER (Barang -> Rak) ===" << endl;
    while (P != NULL) {
        adrBarang C = P->listBarang;
        if (C == NULL) {
            cout << "   (Tidak ada barang)" << endl;
        } else {
            while (C != NULL) {
                cout << "   -> Item: " << C->namaBarang << " [Masuk: " << C->tanggalMasuk << "]" << endl;
                C = C->nextBarang;
            }
        }

        cout << "   ^-- Adalah isi dari RAK: " << P->namaRak << endl;
        cout << "--------------------------------" << endl;
        P = P->nextRak;
    }
}

void traverseInOrder(ListGudang L) {
    adrRak P = L.first;
    if (P == NULL) { cout << "Gudang Kosong." << endl; return; }

    cout << "\n=== TRAVERSAL IN-ORDER (Anak 1 -> Rak -> Sisa Anak) ===" << endl;
    while (P != NULL) {
        adrBarang C = P->listBarang;
        cout << "[ RAK: " << P->namaRak << " ]" << endl;

        if (C != NULL) {
            cout << "   1. " << C->namaBarang << " (Stok: " << C->stok << ")" << endl;
            C = C->nextBarang;
        }

        int i = 2;
        while (C != NULL) {
            cout << "   " << i << ". " << C->namaBarang << " (Stok: " << C->stok << ")" << endl;
            C = C->nextBarang;
            i++;
        }
        cout << "--------------------------------" << endl;
        P = P->nextRak;
    }
}
