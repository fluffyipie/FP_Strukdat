#pragma once

#include <cctype>
#include <iostream>
#include <string>
#include <vector>

// Vertex = individu, edge = hubungan paparan, yaitu kedua individu
// pernah berada dalam konteks pertemuan yang sama di lingkungan kampus.
// Atribut edge disederhanakan menjadi satu konteks pertemuan berupa teks
// bebas (misalnya "kuliah bersama di Ruang 2.1"), tanpa tanggal dan
// durasi, agar fokus program tetap pada Graph dan BFS.
// Program tidak menyimpan status kesehatan/diagnosis siapa pun.

enum Kategori { mahasiswa = 1, dosen = 2, tenagaKependidikan = 3 };

// Satu edge pada Adjacency List.
struct HubunganPaparan {
    int tetangga;          // indeks individu di ujung lain edge
    std::string konteks;   // konteks pertemuan, teks bebas
};

struct Individu {
    std::string id;
    std::string nama;
    Kategori kategori;
    std::vector<HubunganPaparan> hubungan;  // Adjacency List
};

struct Graph {
    std::vector<Individu> daftar;
};

// Circular Queue manual berbasis array (vector sebagai array dinamis).
// Prinsipnya FIFO: yang pertama masuk, pertama keluar.
// - front menunjuk elemen terdepan, rear menunjuk posisi kosong berikutnya.
// - Keduanya bergerak melingkar dengan modulo kapasitas, sehingga ruang
//   yang sudah kosong setelah dequeue dapat dipakai lagi tanpa menggeser
//   elemen lain.
// - Queue kosong bila jumlah == 0 dan penuh bila jumlah == kapasitas.
// Kapasitas sebesar jumlah vertex sudah cukup untuk BFS di program ini,
// karena setiap vertex ditandai visited sebelum enqueue sehingga tiap
// vertex hanya masuk Queue paling banyak satu kali.
struct CircularQueue {
    std::vector<int> data;
    int front;
    int rear;
    int jumlah;
    int kapasitas;

    explicit CircularQueue(int kapasitasQueue = 1)
        : front(0), rear(0), jumlah(0),
          kapasitas(kapasitasQueue > 0 ? kapasitasQueue : 1) {
        data.assign(kapasitas, -1);
    }

    bool kosong() const { return jumlah == 0; }
    bool penuh() const { return jumlah == kapasitas; }

    bool enqueue(int nilai) {
        if (penuh()) return false;
        data[rear] = nilai;
        rear = (rear + 1) % kapasitas;
        jumlah++;
        return true;
    }

    // Mengeluarkan elemen terdepan. Pemanggil memastikan Queue tidak kosong;
    // nilai -1 dikembalikan bila Queue kosong.
    int dequeue() {
        if (kosong()) return -1;
        int nilai = data[front];
        front = (front + 1) % kapasitas;
        jumlah--;
        return nilai;
    }
};

inline std::string trim(const std::string &teks) {
    size_t awal = 0;
    while (awal < teks.size() && std::isspace((unsigned char)teks[awal])) awal++;
    size_t akhir = teks.size();
    while (akhir > awal && std::isspace((unsigned char)teks[akhir - 1])) akhir--;
    return teks.substr(awal, akhir - awal);
}

inline std::string namaKategori(Kategori kategori) {
    if (kategori == dosen) return "Dosen";
    if (kategori == tenagaKependidikan) return "Tenaga Kependidikan";
    return "Mahasiswa";
}

inline int cariIndex(const Graph &g, const std::string &id) {
    for (int i = 0; i < (int)g.daftar.size(); i++) {
        if (g.daftar[i].id == id) return i;
    }
    return -1;
}

inline int tambahIndividu(Graph &g, const std::string &id,
                          const std::string &nama, Kategori kategori) {
    if (id.empty() || nama.empty()) return -1;
    if (cariIndex(g, id) != -1) return -1;  // ID sudah dipakai

    Individu individu;
    individu.id = id;
    individu.nama = nama;
    individu.kategori = kategori;
    g.daftar.push_back(individu);
    return (int)g.daftar.size() - 1;
}

inline bool sudahTerhubung(const Graph &g, int a, int b) {
    int n = (int)g.daftar.size();
    if (a < 0 || b < 0 || a >= n || b >= n) return false;
    for (const HubunganPaparan &h : g.daftar[a].hubungan) {
        if (h.tetangga == b) return true;
    }
    return false;
}

// Edge tidak berarah: kedua individu berbagi konteks paparan yang sama.
// Itu tidak berarti keduanya pasti terinfeksi.
inline bool tambahHubungan(Graph &g, int a, int b,
                           const std::string &konteks) {
    int n = (int)g.daftar.size();
    if (a < 0 || b < 0 || a >= n || b >= n) return false;
    if (a == b) return false;  // tidak ada self-loop
    if (sudahTerhubung(g, a, b)) return false;
    if (konteks.empty()) return false;

    HubunganPaparan keB = {b, konteks};
    HubunganPaparan keA = {a, konteks};
    g.daftar[a].hubungan.push_back(keB);
    g.daftar[b].hubungan.push_back(keA);
    return true;
}

inline void inputIndividuBaru(Graph &g) {
    std::string id, nama, pilihKategori;

    std::cout << "ID individu : ";
    if (!std::getline(std::cin, id)) return;
    id = trim(id);
    if (id.empty()) {
        std::cout << "ID tidak boleh kosong.\n";
        return;
    }
    if (cariIndex(g, id) != -1) {
        std::cout << "ID " << id << " sudah terdaftar.\n";
        return;
    }

    std::cout << "Nama        : ";
    if (!std::getline(std::cin, nama)) return;
    nama = trim(nama);
    if (nama.empty()) {
        std::cout << "Nama tidak boleh kosong.\n";
        return;
    }

    std::cout << "Kategori (1=mahasiswa, 2=dosen, 3=tenaga kependidikan): ";
    if (!std::getline(std::cin, pilihKategori)) return;
    pilihKategori = trim(pilihKategori);
    if (pilihKategori != "1" && pilihKategori != "2" && pilihKategori != "3") {
        std::cout << "Pilihan tidak valid.\n";
        return;
    }

    Kategori kategori = mahasiswa;
    if (pilihKategori == "2") kategori = dosen;
    else if (pilihKategori == "3") kategori = tenagaKependidikan;

    if (tambahIndividu(g, id, nama, kategori) == -1) {
        std::cout << "Gagal menambah individu.\n";
        return;
    }
    std::cout << "Berhasil menambah " << nama
              << " [" << namaKategori(kategori) << "]\n";
}

inline void inputHubunganBaru(Graph &g) {
    if (g.daftar.size() < 2) {
        std::cout << "Minimal harus ada 2 individu terdaftar.\n";
        return;
    }

    std::string idA, idB, konteks;

    std::cout << "ID individu pertama : ";
    if (!std::getline(std::cin, idA)) return;
    idA = trim(idA);
    int a = cariIndex(g, idA);
    if (a == -1) {
        std::cout << "ID " << idA << " belum terdaftar.\n";
        return;
    }

    std::cout << "ID individu kedua   : ";
    if (!std::getline(std::cin, idB)) return;
    idB = trim(idB);
    int b = cariIndex(g, idB);
    if (b == -1) {
        std::cout << "ID " << idB << " belum terdaftar.\n";
        return;
    }

    if (a == b) {
        std::cout << "Individu tidak bisa terhubung dengan dirinya sendiri.\n";
        return;
    }
    if (sudahTerhubung(g, a, b)) {
        std::cout << g.daftar[a].nama << " dan " << g.daftar[b].nama
                  << " sudah tercatat memiliki hubungan paparan.\n";
        return;
    }

    std::cout << "Keterangan interaksi (mis. kuliah bersama di Ruang 201): ";
    if (!std::getline(std::cin, konteks)) return;
    konteks = trim(konteks);
    if (konteks.empty()) {
        std::cout << "Keterangan interaksi tidak boleh kosong.\n";
        return;
    }

    if (!tambahHubungan(g, a, b, konteks)) {
        std::cout << "Gagal menambah hubungan paparan.\n";
        return;
    }
    std::cout << "Berhasil: " << g.daftar[a].nama << " <-> "
              << g.daftar[b].nama
              << ", keterangan interaksi: " << konteks << "\n";
}
