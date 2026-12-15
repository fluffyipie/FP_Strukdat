#include <iostream>
#include <string>
#include <vector>
#include "graph.h"

using namespace std;

// Sistem Pelacakan Kontak Penyakit Tuberkulosis (TBC) di Lingkungan
// Kampus Menggunakan Graph dan Algoritma BFS.
//
// Program ini adalah simulasi pembelajaran: hasil BFS menunjukkan jarak
// individu dari kasus indeks dalam jaringan hubungan paparan, bukan
// tingkat risiko medis, bukan diagnosis, dan bukan pengganti investigasi
// kontak oleh tenaga kesehatan.
//
// Queue diimplementasikan manual sebagai Circular Queue berbasis array
// (lihat graph.h), berprinsip FIFO, agar konsisten dengan BAB II dan
// BAB III dokumen.


// ==========================================
// BAGIAN PAKPOH: LACAK KONTAK DENGAN BFS
// ==========================================

void lacakKontakBFS(const Graph &g, int kasusIndeks) {
    const int BATAS_JARAK = 2;  // hanya jarak 1 dan jarak 2
    int n = (int)g.daftar.size();

    if (n == 0) {
        cout << "Data graf kosong.\n";
        return;
    }
    if (kasusIndeks < 0 || kasusIndeks >= n) {
        cout << "Kasus indeks tidak valid.\n";
        return;
    }

    vector<bool> visited(n, false);
    vector<int> jarak(n, -1);
    vector<int> parent(n, -1);
    vector<HubunganPaparan> edgeDariParent(n, {-1, ""});
    vector<int> urutanPenemuan;
    bool adaLebihJauh = false;
    CircularQueue q(n);

    // Vertex ditandai visited sebelum dimasukkan ke Queue (FIFO)
    // agar tidak diproses berulang.
    visited[kasusIndeks] = true;
    jarak[kasusIndeks] = 0;
    q.enqueue(kasusIndeks);
    urutanPenemuan.push_back(kasusIndeks);

    while (!q.kosong()) {
        int sekarang = q.dequeue();

        for (const HubunganPaparan &h : g.daftar[sekarang].hubungan) {
            int tetangga = h.tetangga;
            if (tetangga < 0 || tetangga >= n || visited[tetangga]) continue;

            if (jarak[sekarang] >= BATAS_JARAK) {
                adaLebihJauh = true;
                continue;
            }

            visited[tetangga] = true;
            jarak[tetangga] = jarak[sekarang] + 1;
            parent[tetangga] = sekarang;
            edgeDariParent[tetangga] = h;
            q.enqueue(tetangga);
            urutanPenemuan.push_back(tetangga);
        }
    }

    cout << "\nKasus indeks: " << g.daftar[kasusIndeks].nama
         << " (ID: " << g.daftar[kasusIndeks].id << ") ["
         << namaKategori(g.daftar[kasusIndeks].kategori) << "]\n";
    if (urutanPenemuan.size() == 1) {
        cout << "Tidak ada kontak yang ditemukan.\n";
        return;
    }

    vector<int> jumlahPerJarak(BATAS_JARAK + 1, 0);
    for (int idx : urutanPenemuan)
        if (jarak[idx] > 0) jumlahPerJarak[jarak[idx]]++;

    int jarakTampil = 0;
    for (int idx : urutanPenemuan) {
        if (jarak[idx] == 0) continue;

        if (jarak[idx] != jarakTampil) {
            jarakTampil = jarak[idx];
            cout << "\nJarak " << jarakTampil;
            if (jarakTampil == 1)
                cout << " - Kontak langsung (perlu ditinjau)";
            else
                cout << " - Jejaring kontak lanjutan";
            cout << " - " << jumlahPerJarak[jarakTampil] << " individu\n";
        }

        const HubunganPaparan &h = edgeDariParent[idx];
        cout << "- " << g.daftar[idx].nama
             << " (ID: " << g.daftar[idx].id << ") ["
             << namaKategori(g.daftar[idx].kategori) << "] melalui "
             << g.daftar[parent[idx]].nama
             << " (ID: " << g.daftar[parent[idx]].id << "), konteks: "
             << h.konteks << "\n";
    }

    cout << "\nTotal individu ditemukan: "
         << urutanPenemuan.size() - 1 << "\n";
    if (adaLebihJauh) {
        cout << "Catatan: pelacakan dibatasi sampai jarak "
             << BATAS_JARAK
             << ", individu yang lebih jauh tidak ditampilkan.\n";
    }
    cout << "Hasil ini menunjukkan jarak dalam jaringan hubungan paparan, "
         << "bukan tingkat risiko atau diagnosis.\n";
}

void menuLacakKontak(const Graph &g) {
    if (g.daftar.empty()) {
        cout << "Belum ada data individu.\n";
        return;
    }

    string id;
    cout << "Masukkan ID kasus indeks: ";
    if (!getline(cin, id)) return;
    id = trim(id);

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

void hitungStatistik(const Graph &g) {
    int jumlahIndividu = (int)g.daftar.size();
    int jumlahHubungan = 0;
    int jumlahMahasiswa = 0, jumlahDosen = 0, jumlahTendik = 0;

    for (int i = 0; i < jumlahIndividu; i++) {
        jumlahHubungan += (int)g.daftar[i].hubungan.size();
        if (g.daftar[i].kategori == mahasiswa) jumlahMahasiswa++;
        else if (g.daftar[i].kategori == dosen) jumlahDosen++;
        else jumlahTendik++;
    }

    // Setiap hubungan tercatat di kedua ujungnya karena graf tidak berarah
    jumlahHubungan /= 2;

    cout << "\n=== STATISTIK GRAF ===\n";
    cout << "Jumlah individu          : " << jumlahIndividu << "\n";
    cout << "Jumlah hubungan paparan  : " << jumlahHubungan << "\n";
    cout << "Jumlah mahasiswa         : " << jumlahMahasiswa << "\n";
    cout << "Jumlah dosen             : " << jumlahDosen << "\n";
    cout << "Jumlah tenaga kependidikan: " << jumlahTendik << "\n";
}

void urutkanDerajat(const Graph &g) {
    int n = (int)g.daftar.size();
    vector<int> urutan;
    for (int i = 0; i < n; i++) urutan.push_back(i);

    // Bubble Sort dari jumlah hubungan terbanyak
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (g.daftar[urutan[j]].hubungan.size() <
                g.daftar[urutan[j + 1]].hubungan.size()) {
                int temp = urutan[j];
                urutan[j] = urutan[j + 1];
                urutan[j + 1] = temp;
            }
        }
    }

    cout << "\n=== PERINGKAT JUMLAH HUBUNGAN PAPARAN ===\n";
    for (int i = 0; i < n; i++) {
        int idx = urutan[i];
        cout << i + 1 << ". " << g.daftar[idx].nama
             << " (ID: " << g.daftar[idx].id << ") - "
             << g.daftar[idx].hubungan.size() << " hubungan\n";
    }
}

void cariKlaster(const Graph &g) {
    int n = (int)g.daftar.size();
    vector<bool> visited(n, false);
    CircularQueue q(n);
    int jumlahKelompok = 0;

    cout << "\n=== KELOMPOK TERHUBUNG ===\n";

    for (int i = 0; i < n; i++) {
        if (visited[i]) continue;
        jumlahKelompok++;
        cout << "\nKelompok " << jumlahKelompok << ":\n";

        visited[i] = true;
        q.enqueue(i);
        while (!q.kosong()) {
            int sekarang = q.dequeue();
            cout << "- " << g.daftar[sekarang].nama
                 << " (" << g.daftar[sekarang].id << ") ["
                 << namaKategori(g.daftar[sekarang].kategori) << "]\n";

            for (const HubunganPaparan &h : g.daftar[sekarang].hubungan) {
                int k = h.tetangga;
                if (k >= 0 && k < n && !visited[k]) {
                    visited[k] = true;
                    q.enqueue(k);
                }
            }
        }
    }

    cout << "\nJumlah kelompok: " << jumlahKelompok << "\n";
}

void tampilGraf(const Graph &g) {
    if (g.daftar.empty()) {
        cout << "\nBelum ada data individu.\n";
        return;
    }

    cout << "\n=== DATA DAN ANALISIS KONTAK ===\n";
    cout << "\n=== ADJACENCY LIST HUBUNGAN PAPARAN ===\n";

    for (int i = 0; i < (int)g.daftar.size(); i++) {
        cout << "\n" << g.daftar[i].id << " - " << g.daftar[i].nama
             << " [" << namaKategori(g.daftar[i].kategori) << "]\n";

        if (g.daftar[i].hubungan.empty()) {
            cout << "  Belum ada hubungan paparan\n";
        } else {
            for (const HubunganPaparan &h : g.daftar[i].hubungan) {
                int k = h.tetangga;
                if (k < 0 || k >= (int)g.daftar.size()) continue;
                cout << "  -> " << g.daftar[k].nama
                     << " (ID: " << g.daftar[k].id << "), konteks: "
                     << h.konteks << "\n";
            }
        }
        cout << "Jumlah hubungan: " << g.daftar[i].hubungan.size() << "\n";
    }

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
        cout << "Belum ada data individu.\n";
        return;
    }

    string idAwal, idTujuan;
    cout << "Masukkan ID individu asal: ";
    if (!getline(cin, idAwal)) return;
    idAwal = trim(idAwal);
    int awal = cariIndex(g, idAwal);
    if (awal == -1) {
        cout << "ID " << idAwal << " belum terdaftar.\n";
        return;
    }

    cout << "Masukkan ID individu tujuan: ";
    if (!getline(cin, idTujuan)) return;
    idTujuan = trim(idTujuan);
    int tujuan = cariIndex(g, idTujuan);
    if (tujuan == -1) {
        cout << "ID " << idTujuan << " belum terdaftar.\n";
        return;
    }

    if (awal == tujuan) {
        cout << "Individu asal dan tujuan sama: " << g.daftar[awal].nama
             << " (" << g.daftar[awal].id << "). Jumlah sisi: 0\n";
        return;
    }

    vector<bool> visited(n, false);
    vector<int> parent(n, -1);
    CircularQueue q(n);

    visited[awal] = true;
    q.enqueue(awal);

    while (!q.kosong() && !visited[tujuan]) {
        int sekarang = q.dequeue();

        for (const HubunganPaparan &h : g.daftar[sekarang].hubungan) {
            int tetangga = h.tetangga;
            if (tetangga >= 0 && tetangga < n && !visited[tetangga]) {
                visited[tetangga] = true;
                parent[tetangga] = sekarang;
                q.enqueue(tetangga);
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

    cout << "Jalur dengan jumlah sisi tersedikit: ";
    for (int i = (int)jalur.size() - 1; i >= 0; i--) {
        cout << g.daftar[jalur[i]].nama
             << " (" << g.daftar[jalur[i]].id << ")";
        if (i > 0) cout << " -> ";
    }
    cout << "\nJumlah sisi: " << jalur.size() - 1 << "\n";
}


// ==========================================
// BAGIAN AWAL: MENU TAMBAH INDIVIDU DAN HUBUNGAN
// ==========================================

void tambahIndividuDanHubungan(Graph &g) {
    while (true) {
        cout << "\n=== TAMBAH INDIVIDU DAN HUBUNGAN PAPARAN ===\n";
        cout << "1. Tambah individu baru\n";
        cout << "2. Tambah hubungan paparan antar dua individu\n";
        cout << "0. Kembali ke menu utama\n";
        cout << "Pilihan: ";

        string pilihan;
        if (!getline(cin, pilihan)) return;
        pilihan = trim(pilihan);

        if (pilihan == "1") {
            inputIndividuBaru(g);
        } else if (pilihan == "2") {
            inputHubunganBaru(g);
        } else if (pilihan == "0") {
            return;
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }
}


// Data contoh sesuai ilustrasi dokumen: A-B, A-C, B-D, B-E, C-F.
// Dari A sebagai kasus indeks, jarak 1 adalah B dan C, sedangkan
// jarak 2 adalah D, E, dan F. Seluruh data ini simulasi untuk demo.
void muatDataContoh(Graph &g) {
    if (!g.daftar.empty()) {
        cout << "Data contoh hanya dapat dimuat saat data masih kosong, "
             << "agar tidak tercampur dengan data yang sudah diinput.\n";
        return;
    }

    tambahIndividu(g, "A", "Individu A", mahasiswa);
    tambahIndividu(g, "B", "Individu B", mahasiswa);
    tambahIndividu(g, "C", "Individu C", dosen);
    tambahIndividu(g, "D", "Individu D", mahasiswa);
    tambahIndividu(g, "E", "Individu E", tenagaKependidikan);
    tambahIndividu(g, "F", "Individu F", mahasiswa);

    int a = cariIndex(g, "A");
    int b = cariIndex(g, "B");
    int c = cariIndex(g, "C");
    int d = cariIndex(g, "D");
    int e = cariIndex(g, "E");
    int f = cariIndex(g, "F");

    tambahHubungan(g, a, b, "kuliah bersama di Ruang 2.1");
    tambahHubungan(g, a, c, "kuliah bersama di Ruang 2.1");
    tambahHubungan(g, b, d, "belajar bersama di perpustakaan");
    tambahHubungan(g, b, e, "praktikum di laboratorium komputer");
    tambahHubungan(g, c, f, "bimbingan di ruang dosen");

    cout << "Data contoh A sampai F berhasil dimuat "
         << "(A-B, A-C, B-D, B-E, C-F).\n";
    cout << "Untuk demo, pilih menu 3 lalu masukkan ID kasus indeks A.\n";
}


// ==========================================
// MAIN PROGRAM
// ==========================================

int main() {
    Graph g;
    string pilihan;

    cout << "=== SISTEM PELACAKAN KONTAK TBC DI LINGKUNGAN KAMPUS ===\n";
    cout << "Simulasi Graph dan BFS untuk pembelajaran; bukan alat "
         << "diagnosis atau pengganti investigasi kontak tenaga kesehatan.\n";

    while (true) {
        cout << "\n=== MENU UTAMA ===\n";
        cout << "1. Tambah individu dan hubungan paparan\n";
        cout << "2. Tampilkan data dan analisis kontak\n";
        cout << "3. Lacak kontak dari kasus indeks dengan BFS\n";
        cout << "4. Cari jalur tersedikit sisi antara dua individu\n";
        cout << "5. Muat data contoh A sampai F untuk demo\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        if (!getline(cin, pilihan)) break;
        pilihan = trim(pilihan);

        if (pilihan == "1") {
            tambahIndividuDanHubungan(g);
        } else if (pilihan == "2") {
            tampilGraf(g);
        } else if (pilihan == "3") {
            menuLacakKontak(g);
        } else if (pilihan == "4") {
            cariJalurTerpendek(g);
        } else if (pilihan == "5") {
            muatDataContoh(g);
        } else if (pilihan == "0") {
            break;
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }

    cout << "Program selesai. Jumlah individu terdaftar: "
         << g.daftar.size() << endl;
    return 0;
}
