#ifndef GRAF_H
#define GRAF_H

#include <algorithm>
#include "common.h"

using std::sort;

struct Edge {
  int to;
  int jarak;
};

struct EdgeLengkap {
  int u;
  int v;
  int w;
};

const int JUMLAH_KOTA = 10;
const float TARIF_PER_KM = 4000.0f;

inline string namaTitik(int id) {
  if (id == 0) return "Titik 0 (Gudang Pusat)";
  return "Titik " + to_string(id) + " (Cabang " + to_string(id) + ")";
}

inline bool adaEdge(const vector<vector<Edge>> &adj, int u, int v) {
  for (const auto &e : adj[u]) {
    if (e.to == v) return true;
  }
  return false;
}

inline void tambahEdge(vector<vector<Edge>> &adj, const EdgeLengkap &e) {
  adj[e.u].push_back({e.v, e.w});
  adj[e.v].push_back({e.u, e.w});
  sort(adj[e.u].begin(), adj[e.u].end(),
       [](const Edge &a, const Edge &b) { return a.to < b.to; });
  sort(adj[e.v].begin(), adj[e.v].end(),
       [](const Edge &a, const Edge &b) { return a.to < b.to; });
}

inline vector<vector<Edge>> bangunGraf() {
  vector<vector<Edge>> adj(JUMLAH_KOTA);

  const EdgeLengkap jalur[] = {
      {0, 1, 4}, {0, 2, 6}, {0, 3, 5}, {1, 4, 7}, {1, 5, 3}, {2, 3, 2},
      {2, 6, 8}, {3, 5, 6}, {3, 6, 4}, {4, 7, 5}, {4, 8, 9}, {5, 7, 4},
      {5, 9, 10}, {6, 9, 3}, {7, 8, 2}, {8, 9, 6}};

  for (const auto &e : jalur) {
    tambahEdge(adj, e);
  }
  return adj;
}

inline void tampilKoneksiGraf(const vector<vector<Edge>> &adj) {
  warna(15);
  cout << "  " << left << setw(24) << "TITIK" << "TERHUBUNG KE (jarak)"
       << endl;
  warna(8);
  cout << "  " << string(58, '-') << endl;
  for (int i = 0; i < JUMLAH_KOTA; i++) {
    warna(i == 0 ? 11 : 14);
    cout << "  " << left << setw(24) << namaTitik(i);
    warna(7);
    for (size_t j = 0; j < adj[i].size(); j++) {
      cout << adj[i][j].to << " (" << adj[i][j].jarak << " km)";
      if (j + 1 < adj[i].size()) cout << ", ";
    }
    cout << endl;
  }
  warna(8);
  cout << "  " << string(58, '-') << endl;
  warna(7);
}

#endif
