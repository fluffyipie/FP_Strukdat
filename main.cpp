#include <iostream>
#include <queue>
#include <vector>
#include "graph.h"

using namespace std;


// ==========================================
// BAGIAN PAKPOH: LACAK KONTAK DENGAN BFS
// ==========================================

void lacakKontakBFS(const Graph &g, int pasienPositif) {
    int n = (int)g.daftar.size();

    if (n == 0) {
        cout << "Data graf kosong.\n";
        return;
    }

    if (pasienPositif < 0 || pasienPositif >= n) {
        cout << "Data pasien tidak valid.\n";
        return;
    }

    vector<bool> visited(n, false);
    vector<int> level(n, -1);
    queue<int> q;

    visited[pasienPositif] = true;
    level[pasienPositif] = 0;
    q.push(pasienPositif);

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        for (int kontak : g.daftar[current].kontak) {
            if (kontak >= 0 && kontak < n && !visited[kontak]) {
                visited[kontak] = true;
                level[kontak] = level[current] + 1;
                q.push(kontak);
            }
        }
    }

    bool adaKontak = false;

    cout << "\nKontak dari pasien positif: "
         << g.daftar[pasienPositif].nama << "\n";

    for (int l = 1; l < n; l++) {
        bool ditemukan = false;

        for (int i = 0; i < n; i++) {
            if (level[i] == l) {
                if (!ditemukan) {
                    cout << "\nLevel " << l;

                    if (l == 1) cout << " - Kontak erat";
                    else if (l == 2) cout << " - Kontak tidak langsung";
                    else cout << " - Kontak lebih jauh";

                    cout << '\n';
                    ditemukan = true;
                    adaKontak = true;
                }

                cout << "- " << g.daftar[i].nama
                     << " (ID: " << g.daftar[i].id << ")\n";
            }
        }
    }

    if (!adaKontak) {
        cout << "Tidak ada kontak yang ditemukan.\n";
    }
}


void menuLacakKontak(const Graph &g) {
    if (g.daftar.empty()) {
        cout << "Belum ada data orang.\n";
        return;
    }

    string id;

    cout << "Masukkan ID pasien positif: ";
    getline(cin, id);

    int index = cariIndex(g, id);

    if (index == -1) {
        cout << "ID " << id << " belum terdaftar.\n";
        return;
    }

    lacakKontakBFS(g, index);
}


// ==========================================
// BAGIAN RISHTA: DATA DAN ANALISIS KONTAK
// ==========================================


// 1. FUNGSI BANTU: MENGHITUNG STATISTIK GRAF
void hitungStatistik(const Graph &g) {
    int jumlahOrang = g.daftar.size();
    int jumlahHubungan = 0;
    int jumlahSehat = 0, jumlahSuspek = 0, jumlahPositif = 0;

    // Menghitung hubungan dan jumlah orang berdasarkan status
    for (int i = 0; i < jumlahOrang; i++) {
        jumlahHubungan += g.daftar[i].kontak.size();

        if (g.daftar[i].status == sehat)
            jumlahSehat++;
        else if (g.daftar[i].status == suspek)
            jumlahSuspek++;
        else if (g.daftar[i].status == positif)
            jumlahPositif++;
    }

    // Setiap hubungan dihitung dua kali karena graf tidak berarah
    jumlahHubungan /= 2;

    cout << "\n=== STATISTIK GRAF ===\n";
    cout << "Jumlah orang    : " << jumlahOrang << "\n";
    cout << "Jumlah hubungan : " << jumlahHubungan << "\n";
    cout << "Jumlah sehat    : " << jumlahSehat << "\n";
    cout << "Jumlah suspek   : " << jumlahSuspek << "\n";
    cout << "Jumlah positif  : " << jumlahPositif << "\n";
}


// 2. FUNGSI BANTU: MENGURUTKAN JUMLAH KONTAK
void urutkanDerajat(const Graph &g) {
    int n = g.daftar.size();
    vector<int> urutan;

    // Menyimpan indeks setiap orang
    for (int i = 0; i < n; i++)
        urutan.push_back(i);

    // Bubble Sort dari jumlah kontak terbanyak
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (g.daftar[urutan[j]].kontak.size() <
                g.daftar[urutan[j + 1]].kontak.size()) {

                int temp = urutan[j];
                urutan[j] = urutan[j + 1];
                urutan[j + 1] = temp;
            }
        }
    }

    cout << "\n=== PERINGKAT JUMLAH KONTAK ===\n";

    // Menampilkan hasil pengurutan
    for (int i = 0; i < n; i++) {
        int idx = urutan[i];

        cout << i + 1 << ". " << g.daftar[idx].nama
             << " (ID: " << g.daftar[idx].id << ")"
             << " - " << g.daftar[idx].kontak.size()
             << " kontak\n";
    }
}


// 3. FUNGSI BANTU: MENDETEKSI KELOMPOK KONTAK
void cariKlaster(const Graph &g) {
    int n = g.daftar.size();
    vector<bool> visited(n, false);
    queue<int> q;
    int jumlahKlaster = 0;

    cout << "\n=== DETEKSI KELOMPOK KONTAK ===\n";

    // Memeriksa setiap orang yang belum dikunjungi
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            jumlahKlaster++;
            int jumlahPositif = 0;

            cout << "\nKelompok " << jumlahKlaster << ":\n";

            visited[i] = true;
            q.push(i);

            // BFS untuk mencari anggota dalam satu kelompok
            while (!q.empty()) {
                int sekarang = q.front();
                q.pop();

                cout << "- " << g.daftar[sekarang].nama
                     << " (" << g.daftar[sekarang].id << ")\n";

                // Menghitung jumlah orang positif
                if (g.daftar[sekarang].status == positif)
                    jumlahPositif++;

                // Mengunjungi kontak yang belum dikunjungi
                for (int k : g.daftar[sekarang].kontak) {
                    if (k >= 0 && k < n && !visited[k]) {
                        visited[k] = true;
                        q.push(k);
                    }
                }
            }

            cout << "Jumlah positif: " << jumlahPositif << "\n";
        }
    }

    cout << "\nJumlah kelompok: " << jumlahKlaster << "\n";
}


// 4. FUNGSI UTAMA MENU 2: MENAMPILKAN GRAF DAN ANALISIS
void tampilGraf(const Graph &g) {
    if (g.daftar.empty()) {
        cout << "\nBelum ada data orang.\n";
        return;
    }

    cout << "\n=== DATA DAN ANALISIS KONTAK ===\n";
    cout << "\n=== DATA GRAF (ADJACENCY LIST) ===\n";

    // Menampilkan data orang, status, dan hubungan kontak
    for (int i = 0; i < g.daftar.size(); i++) {
        cout << "\n" << g.daftar[i].id
             << " - " << g.daftar[i].nama;

        if (g.daftar[i].status == positif)
            cout << " [POSITIF]";
        else if (g.daftar[i].status == suspek)
            cout << " [SUSPEK]";
        else
            cout << " [SEHAT]";

        cout << "\nKontak: ";

        if (g.daftar[i].kontak.empty()) {
            cout << "Belum ada kontak";
        } else {
            for (int j = 0; j < g.daftar[i].kontak.size(); j++) {
                int k = g.daftar[i].kontak[j];

                if (k >= 0 && k < g.daftar.size()) {
                    cout << g.daftar[k].nama;

                    if (j < g.daftar[i].kontak.size() - 1)
                        cout << ", ";
                }
            }
        }

        cout << "\nJumlah kontak: "
             << g.daftar[i].kontak.size() << "\n";
    }

    // Memanggil tiga fungsi bantuan secara otomatis
    hitungStatistik(g);
    urutkanDerajat(g);
    cariKlaster(g);
}


// ==========================================
// BAGIAN YUDHA: MENCARI JALUR TERPENDEK
// ==========================================

void cariJalurTerpendek(const Graph &g) {
    int n = (int)g.daftar.size();
    if (n == 0) {
        cout << "Belum ada data orang.\n";
        return;
    }

    string idAwal, idTujuan;
    cout << "Masukkan ID orang asal: ";
    getline(cin, idAwal);
    int awal = cariIndex(g, idAwal);
    if (awal == -1) {
        cout << "ID " << idAwal << " belum terdaftar.\n";
        return;
    }

    cout << "Masukkan ID orang tujuan: ";
    getline(cin, idTujuan);
    int tujuan = cariIndex(g, idTujuan);
    if (tujuan == -1) {
        cout << "ID " << idTujuan << " belum terdaftar.\n";
        return;
    }

    vector<bool> visited(n, false);
    vector<int> parent(n, -1);
    queue<int> q;

    visited[awal] = true;
    q.push(awal);

    while (!q.empty() && !visited[tujuan]) {
        int sekarang = q.front();
        q.pop();

        for (int kontak : g.daftar[sekarang].kontak) {
            if (kontak >= 0 && kontak < n && !visited[kontak]) {
                visited[kontak] = true;
                parent[kontak] = sekarang;
                q.push(kontak);
            }
        }
    }

    if (!visited[tujuan]) {
        cout << "Tidak ada hubungan antara " << g.daftar[awal].nama
             << " dan " << g.daftar[tujuan].nama << ".\n";
        return;
    }

    vector<int> jalur;
    for (int sekarang = tujuan; sekarang != -1; sekarang = parent[sekarang])
        jalur.push_back(sekarang);

    cout << "Jalur terpendek: ";
    for (int i = (int)jalur.size() - 1; i >= 0; i--) {
        cout << g.daftar[jalur[i]].nama << " (" << g.daftar[jalur[i]].id << ")";
        if (i > 0) cout << " -> ";
    }
    cout << "\nJumlah langkah: " << jalur.size() - 1 << "\n";
}


// ==========================================
// BAGIAN AWAL: MENU TAMBAH ORANG DAN KONTAK
// ==========================================

void tambahOrangDanKontak(Graph &g) {
    while (true) {
        cout << "\n=== TAMBAH ORANG DAN KONTAK ===\n";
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


// ==========================================
// MAIN PROGRAM
// ==========================================

int main() {
    Graph g;
    string pilihan;

    while (true) {
        cout << "\n=== MENU UTAMA ===\n";
        cout << "1. Tambah orang dan kontak\n";
        cout << "2. Tampilkan data dan analisis kontak\n";
        cout << "3. Lacak kontak dengan BFS\n";
        cout << "4. Cari jalur terpendek antara dua orang\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        getline(cin, pilihan);

        if (pilihan == "1") {
            tambahOrangDanKontak(g);
        } else if (pilihan == "2") {
            tampilGraf(g);
        } else if (pilihan == "3") {
            menuLacakKontak(g);
        } else if (pilihan == "4") {
            cariJalurTerpendek(g);
        } else if (pilihan == "0") {
            break;
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }

    cout << "Jumlah orang: " << g.daftar.size() << endl;
    return 0;
}