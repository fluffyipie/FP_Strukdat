void lacakKontakBFS(int pasienPositif) {

  int n = graph.size();

  if (n == 0) {
    cout << "Data graf kosong." << endl;
    return;
  }

  if (pasienPositif < 0 || pasienPositif >= n) {
    cout << "ID pasien tidak valid (harus 0 sampai " << n - 1 << ")." << endl;
    return;
  }

  vector<bool> visited(n, false);
  vector<int> level(n, -1);

  queue<int> q;

  // Pasien positif sebagai titik awal

  visited[pasienPositif] = true;
  level[pasienPositif] = 0;

  q.push(pasienPositif);

  while (!q.empty()) {

    int current = q.front();
    q.pop();

    // Periksa semua kontak
    for (int kontak : graph[current]) {

      // Abaikan indeks kontak yang di luar rentang simpul graf
      if (kontak < 0 || kontak >= n) {
        continue;
      }

      // Jika belum pernah dikunjungi
      if (!visited[kontak]) {

        visited[kontak] = true;

        level[kontak] = level[current] + 1;

        q.push(kontak);
      }
    }
  }

  // Tampilkan hasil
  bool adaKontak = false;

  for (int l = 1; l < n; l++) {

    bool ditemukan = false;

    for (int i = 0; i < n; i++) {

      if (level[i] == l) {

        if (!ditemukan) {

          cout << "\nLevel " << l;

          if (l == 1) {
            cout << " - Kontak erat";
          } else if (l == 2) {
            cout << " - Kontak tidak langsung";
          } else {
            cout << " - Kontak lebih jauh";
          }

          cout << endl;

          ditemukan = true;
          adaKontak = true;
        }

        cout << "- " << i << endl;
      }
    }
  }

  if (!adaKontak) {
    cout << "Tidak ada kontak yang ditemukan untuk pasien " << pasienPositif
         << "." << endl;
  }
}