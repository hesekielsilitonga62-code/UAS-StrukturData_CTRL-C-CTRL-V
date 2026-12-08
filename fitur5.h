#ifndef FITUR_5_H
#define FITUR_5_H

#include <queue>
#include "graf.h"

using std::queue;

inline vector<int> jalankanBFS(const vector<vector<Edge>> &adj, int mulai,
                               vector<int> &level) {
  vector<bool> visited(JUMLAH_KOTA, false);
  level.assign(JUMLAH_KOTA, -1);
  vector<int> urutan;
  queue<int> q;

  visited[mulai] = true;
  level[mulai] = 0;
  q.push(mulai);

  while (!q.empty()) {
    int u = q.front();
    q.pop();
    urutan.push_back(u);

    for (const auto &e : adj[u]) {
      if (!visited[e.to]) {
        visited[e.to] = true;
        level[e.to] = level[u] + 1;
        q.push(e.to);
      }
    }
  }
  return urutan;
}

inline void dfsRekursif(const vector<vector<Edge>> &adj, int u,
                        vector<bool> &visited, vector<int> &urutan) {
  visited[u] = true;
  urutan.push_back(u);

  for (const auto &e : adj[u]) {
    if (!visited[e.to]) {
      dfsRekursif(adj, e.to, visited, urutan);
    }
  }
}

inline vector<int> jalankanDFS(const vector<vector<Edge>> &adj, int mulai) {
  vector<bool> visited(JUMLAH_KOTA, false);
  vector<int> urutan;
  dfsRekursif(adj, mulai, visited, urutan);
  return urutan;
}

inline void cetakUrutanTraversal(const string &label,
                                 const vector<int> &urutan) {
  warna(15);
  cout << "  " << label << ":" << endl << "  ";
  for (size_t i = 0; i < urutan.size(); i++) {
    warna(urutan[i] == 0 ? 11 : 10);
    cout << urutan[i];
    if (i + 1 < urutan.size()) {
      warna(8);
      cout << " -> ";
    }
  }
  cout << endl;
  warna(7);
}

inline void fitur5_Traversal(const vector<vector<Edge>> &adj) {
  while (true) {
    judul("Penelusuran cabang", "traversal graf (BFS & DFS) dari Titik 0");
    opsi('1', "Simulasi BFS (jangkauan terdekat / per level)");
    opsi('2', "Simulasi DFS (penelusuran jalur mendalam)");
    opsi('3', "Bandingkan BFS & DFS + lihat peta koneksi");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = (char)getchCompat();
    cout << pil << endl << endl;

    if (pil == '0') return;

    if (pil == '1') {
      vector<int> level;
      vector<int> urutan = jalankanBFS(adj, 0, level);
      cetakUrutanTraversal("Urutan Kunjungan BFS", urutan);
      cout << endl;
      warna(15);
      cout << "  Detail per tahap (level):" << endl;
      warna(8);
      cout << "  " << string(40, '-') << endl;
      for (size_t i = 0; i < urutan.size(); i++) {
        int u = urutan[i];
        warna(8);
        cout << "  Langkah " << setw(2) << (i + 1) << " : ";
        warna(u == 0 ? 11 : 7);
        cout << left << setw(24) << namaTitik(u);
        warna(14);
        cout << "[Level " << level[u] << "]" << endl;
      }
      warna(7);
    } else if (pil == '2') {
      vector<int> urutan = jalankanDFS(adj, 0);
      cetakUrutanTraversal("Urutan Kunjungan DFS", urutan);
      cout << endl;
      warna(15);
      cout << "  Detail langkah kunjungan:" << endl;
      warna(8);
      cout << "  " << string(40, '-') << endl;
      for (size_t i = 0; i < urutan.size(); i++) {
        int u = urutan[i];
        warna(8);
        cout << "  Langkah " << setw(2) << (i + 1) << " : ";
        warna(u == 0 ? 11 : 7);
        cout << namaTitik(u) << endl;
      }
      warna(7);
    } else if (pil == '3') {
      tampilKoneksiGraf(adj);
      cout << endl;
      vector<int> level;
      vector<int> bfs = jalankanBFS(adj, 0, level);
      vector<int> dfs = jalankanDFS(adj, 0);
      cetakUrutanTraversal("BFS (Breadth-First Search)", bfs);
      cout << endl;
      cetakUrutanTraversal("DFS (Depth-First Search)  ", dfs);
    } else {
      warna(12);
      cout << "Pilihan tidak ada." << endl;
      warna(7);
    }

    tungguTombol();
  }
}

#endif
