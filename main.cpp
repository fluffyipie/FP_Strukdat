#include <iostream>
#include "graph.h"
using namespace std;

void tambahOrangDanKontak(Graph &g) {
    while (true) {
        cout << "\n=== TAMBAH DATA ORANG & KONTAK ===\n";
        cout << "1. Tambah orang baru\n";
        cout << "2. Tambah kontak antar dua orang\n";
        cout << "0. Kembali ke menu utama\n";
        cout << "Pilihan: ";

        string pilihan;
        getline(cin, pilihan);

        if (pilihan == "1") {
            inputOrangBaru(g);
        } else if (pilihan == "2") {
            inputKontakBaru(g);
        } else if (pilihan == "0") {
            return;
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }
}

int main() {
    Graph g;
    tambahOrangDanKontak(g);

    cout << "Jumlah orang: " << g.daftar.size() << endl;
    return 0;
}