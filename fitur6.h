#ifndef FITUR_6_H
#define FITUR_6_H

#include <limits>
#include <queue>
#include <utility>

#include "graf.h"

using std::greater;
using std::numeric_limits;
using std::pair;
using std::priority_queue;
using std::reverse;

struct HasilDijkstra {
  vector<int> dist;
  vector<int> parent;
};

inline HasilDijkstra jalankanDijkstra(const vector<vector<Edge>> &adj,
                                      int mulai) {
  const int INF = numeric_limits<int>::max();
  HasilDijkstra res;
  res.dist.assign(JUMLAH_KOTA, INF);
  res.parent.assign(JUMLAH_KOTA, -1);

  priority_queue<pair<int, int>, vector<pair<int, int>>,
                 greater<pair<int, int>>>
      pq;

  res.dist[mulai] = 0;
  pq.push({0, mulai});

  while (!pq.empty()) {
    int d = pq.top().first;
    int u = pq.top().second;
    pq.pop();

    if (d > res.dist[u]) continue;

    for (const auto &e : adj[u]) {
      if (res.dist[u] != INF && res.dist[u] + e.jarak < res.dist[e.to]) {
        res.dist[e.to] = res.dist[u] + e.jarak;
        res.parent[e.to] = u;
        pq.push({res.dist[e.to], e.to});
      }
    }
  }
  return res;
}

inline vector<int> rekonstruksiRute(const vector<int> &parent, int tujuan) {
  vector<int> rute;
  for (int v = tujuan; v != -1; v = parent[v]) {
    rute.push_back(v);
  }
  reverse(rute.begin(), rute.end());
  return rute;
}

inline int cariBobotEdge(const vector<vector<Edge>> &adj, int u, int v) {
  for (const auto &e : adj[u]) {
    if (e.to == v) return e.jarak;
  }
  return 0;
}

inline void tampilRuteDetail(const vector<vector<Edge>> &adj,
                             const HasilDijkstra &h, int tujuan) {
  if (h.dist[tujuan] == numeric_limits<int>::max()) {
    warna(12);
    cout << "Tidak ada jalur menuju " << namaTitik(tujuan) << "." << endl;
    warna(7);
    return;
  }

  vector<int> rute = rekonstruksiRute(h.parent, tujuan);
  int totalJarak = h.dist[tujuan];
  float ongkos = totalJarak * TARIF_PER_KM;

  warna(15);
  cout << "  Hasil Perhitungan Rute Terpendek" << endl;
  warna(8);
  cout << "  " << string(50, '-') << endl;

  warna(8);
  cout << "  " << left << setw(16) << "Asal";
  warna(11);
  cout << namaTitik(0) << endl;

  warna(8);
  cout << "  " << left << setw(16) << "Tujuan";
  warna(14);
  cout << namaTitik(tujuan) << endl;

  warna(8);
  cout << "  " << left << setw(16) << "Rute";
  for (size_t i = 0; i < rute.size(); i++) {
    warna(rute[i] == 0 ? 11 : 10);
    cout << rute[i];
    if (i + 1 < rute.size()) {
      int w = cariBobotEdge(adj, rute[i], rute[i + 1]);
      warna(8);
      cout << " --(" << w << " km)--> ";
    }
  }
  cout << endl;

  warna(8);
  cout << "  " << left << setw(16) << "Total Jarak";
  warna(7);
  cout << totalJarak << " km" << endl;

  warna(8);
  cout << "  " << left << setw(16) << "Tarif";
  warna(7);
  cout << rupiah(TARIF_PER_KM) << " / km" << endl;

  warna(8);
  cout << "  " << left << setw(16) << "Ongkos Kirim";
  warna(10);
  cout << rupiah(ongkos) << endl;

  warna(8);
  cout << "  " << string(50, '-') << endl;
  warna(7);
}

inline void tampilSemuaRute(const HasilDijkstra &h) {
  warna(15);
  cout << "  " << left << setw(10) << "TUJUAN" << setw(24) << "RUTE TERPENDEK"
       << right << setw(10) << "JARAK" << setw(16) << "ONGKOS KIRIM" << endl;
  warna(8);
  cout << "  " << string(60, '-') << endl;

  for (int i = 1; i < JUMLAH_KOTA; i++) {
    vector<int> rute = rekonstruksiRute(h.parent, i);
    string ruteStr = "";
    for (size_t j = 0; j < rute.size(); j++) {
      ruteStr += to_string(rute[j]);
      if (j + 1 < rute.size()) ruteStr += " -> ";
    }

    warna(14);
    cout << "  " << left << setw(10) << ("Titik " + to_string(i));
    warna(7);
    cout << setw(24) << ruteStr;
    warna(11);
    cout << right << setw(7) << h.dist[i] << " km";
    warna(10);
    cout << setw(16) << rupiah(h.dist[i] * TARIF_PER_KM) << endl;
  }
  warna(8);
  cout << "  " << string(60, '-') << endl;
  warna(7);
}

inline void fitur6_ShortestPath(const vector<vector<Edge>> &adj) {
  HasilDijkstra h = jalankanDijkstra(adj, 0);

  while (true) {
    judul("Rute terpendek & ongkos kirim",
          "algoritma Dijkstra dari Titik 0 (tarif Rp 4.000/km)");
    opsi('1', "Hitung rute & ongkos kirim ke kota tujuan");
    opsi('2', "Lihat tabel rute terpendek ke semua kota (1 - 9)");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = (char)getchCompat();
    cout << pil << endl << endl;

    if (pil == '0') return;

    if (pil == '1') {
      tampilKoneksiGraf(adj);
      cout << endl;
      int tujuan = bacaInt("Pilih kota tujuan (1 - 9, atau 0 untuk batal): ");
      cout << endl;
      if (tujuan == 0) {
        warna(8);
        cout << "Dibatalkan." << endl;
        warna(7);
      } else if (tujuan < 1 || tujuan >= JUMLAH_KOTA) {
        warna(12);
        cout << "Kota tujuan tidak valid. Pilih antara 1 sampai 9." << endl;
        warna(7);
      } else {
        tampilRuteDetail(adj, h, tujuan);
      }
    } else if (pil == '2') {
      tampilSemuaRute(h);
    } else {
      warna(12);
      cout << "Pilihan tidak ada." << endl;
      warna(7);
    }

    tungguTombol();
  }
}

#endif
