#include <iostream>
#include "gudang.h"

using namespace std;

int main() {
    ListGudang G;
    createList(G);

    int pilihan;
    string inNamaRak, inLokasi;
    string inNamaBarang, inTglMasuk, inTglKeluar;
    int inStok;

    do {
        cout << "\n=== APLIKASI GUDANG MLL ===" << endl;
        cout << "1. Tambah Rak" << endl;
        cout << "2. Barang Masuk + Tgl Masuk" << endl;
        cout << "3. Barang Keluar + Tgl Keluar" << endl;
        cout << "4. Cari Barang" << endl;
        cout << "5. Tampil Pre-Order" << endl;
        cout << "6. Tampil Post-Order" << endl;
        cout << "7. Tampil In-Order" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        switch(pilihan) {
        case 1:
            cout << "Nama Rak (tanpa spasi): "; cin >> inNamaRak;
            cout << "Lokasi Rak: "; cin >> inLokasi;
            insertRak(G, createRak(inNamaRak, inLokasi));
            break;

        case 2:
            cout << "Masuk ke Rak (Nama): "; cin >> inNamaRak;
            if (searchRak(G, inNamaRak) == NULL) {
                cout << "Rak tidak ditemukan!" << endl;
            } else {
                cout << "Nama Barang: "; cin >> inNamaBarang;
                cout << "Stok: "; cin >> inStok;
                cout << "Tgl Masuk (dd/mm/yyyy): "; cin >> inTglMasuk;
                insertBarang(G, inNamaRak, createBarang(inNamaBarang, inStok, inTglMasuk));
            }
            break;

        case 3:
            cout << "Ambil dari Rak (Nama): "; cin >> inNamaRak;
            cout << "Nama Barang: "; cin >> inNamaBarang;
            cout << "Tgl Keluar (dd/mm/yyyy): "; cin >> inTglKeluar;
            deleteBarang(G, inNamaRak, inNamaBarang, inTglKeluar);
            break;

        case 4:
            cout << "Cari Barang: "; cin >> inNamaBarang;
            searchBarang(G, inNamaBarang);
            break;

        case 5:
            traversePreOrder(G);
            break;

        case 6:
            traversePostOrder(G);
            break;

        case 7:
            traverseInOrder(G);
            break;

        case 0:
            cout << "Terima kasih." << endl;
            break;

        default:
            cout << "Pilihan salah." << endl;
        }

    } while (pilihan != 0);

    return 0;
}
