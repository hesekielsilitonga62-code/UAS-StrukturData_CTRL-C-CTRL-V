#ifndef FITUR_7_H
#define FITUR_7_H

#include <cstdio>
#include <queue>
#include <sstream>
#include <tuple>

#include "graf.h"

using std::greater;
using std::priority_queue;

struct LangkahMST {
  EdgeLengkap e;
  bool diterima;
  int total;
};

struct HasilMST {
  vector<EdgeLengkap> edges;
  vector<LangkahMST> langkah;
  int total = 0;
  int komponen = 0;
  bool terhubung = false;
};

class UnionFind {
  vector<int> par, ran;

public:
  explicit UnionFind(int n) : par(n), ran(n, 0) {
    for (int i = 0; i < n; i++) par[i] = i;
  }
  int cari(int x) {
    while (par[x] != x) {
      par[x] = par[par[x]];
      x = par[x];
    }
    return x;
  }
  bool gabung(int a, int b) {
    a = cari(a);
    b = cari(b);
    if (a == b) return false;
    if (ran[a] < ran[b]) std::swap(a, b);
    par[b] = a;
    if (ran[a] == ran[b]) ran[a]++;
    return true;
  }
};

inline vector<EdgeLengkap> daftarEdge(const vector<vector<Edge>> &adj) {
  vector<EdgeLengkap> hasil;
  for (size_t u = 0; u < adj.size(); u++)
    for (const auto &e : adj[u])
      if ((int)u < e.to) hasil.push_back({(int)u, e.to, e.jarak});
  sort(hasil.begin(), hasil.end(),
       [](const EdgeLengkap &a, const EdgeLengkap &b) {
         if (a.w != b.w) return a.w < b.w;
         if (a.u != b.u) return a.u < b.u;
         return a.v < b.v;
       });
  return hasil;
}

inline HasilMST jalankanKruskal(const vector<vector<Edge>> &adj) {
  HasilMST res;
  int n = (int)adj.size();
  UnionFind uf(n);
  int sisa = n;
  for (const auto &e : daftarEdge(adj)) {
    bool ok = uf.gabung(e.u, e.v);
    if (ok) {
      res.edges.push_back(e);
      res.total += e.w;
      sisa--;
    }
    res.langkah.push_back({e, ok, res.total});
  }
  res.komponen = n == 0 ? 0 : sisa;
  res.terhubung = (n > 0 && sisa == 1);
  return res;
}

inline HasilMST jalankanPrim(const vector<vector<Edge>> &adj) {
  typedef std::tuple<int, int, int> T;
  HasilMST res;
  int n = (int)adj.size();
  vector<bool> visited(n, false);

  for (int s = 0; s < n; s++) {
    if (visited[s]) continue;
    res.komponen++;
    priority_queue<T, vector<T>, greater<T>> pq;
    visited[s] = true;
    for (const auto &e : adj[s]) pq.push(T(e.jarak, s, e.to));

    while (!pq.empty()) {
      int w = std::get<0>(pq.top());
      int u = std::get<1>(pq.top());
      int v = std::get<2>(pq.top());
      pq.pop();
      if (visited[v]) continue;
      visited[v] = true;
      res.edges.push_back({u, v, w});
      res.total += w;
      res.langkah.push_back({{u, v, w}, true, res.total});
      for (const auto &e : adj[v])
        if (!visited[e.to]) pq.push(T(e.jarak, v, e.to));
    }
  }
  res.terhubung = (n > 0 && res.komponen == 1);
  return res;
}

inline int totalSemuaJalur(const vector<vector<Edge>> &adj) {
  int t = 0;
  for (const auto &e : daftarEdge(adj)) t += e.w;
  return t;
}

const int JARAK_MAKS = 1000;

inline bool validasiBarisEdge(const string &baris,
                              const vector<vector<Edge>> &adj,
                              EdgeLengkap &out, string &err) {
  std::istringstream iss(baris);
  vector<string> tok;
  string t;
  while (iss >> t) tok.push_back(t);

  if (tok.size() != 3) {
    err = "Format harus tepat 3 angka: <titik asal> <titik tujuan> <jarak>.";
    return false;
  }
  int a, b, w;
  if (!parseIntKetat(tok[0], a) || !parseIntKetat(tok[1], b) ||
      !parseIntKetat(tok[2], w)) {
    err = "Semua nilai harus berupa bilangan bulat.";
    return false;
  }
  int n = (int)adj.size();
  if (a < 0 || a >= n || b < 0 || b >= n) {
    err = "Nomor titik harus antara 0 sampai " + to_string(n - 1) + ".";
    return false;
  }
  if (a == b) {
    err = "Jalur tidak boleh menghubungkan titik ke dirinya sendiri.";
    return false;
  }
  if (w < 1 || w > JARAK_MAKS) {
    err = "Jarak harus antara 1 sampai " + to_string(JARAK_MAKS) + " km.";
    return false;
  }
  if (adaEdge(adj, a, b)) {
    err = "Jalur " + to_string(a) + " - " + to_string(b) + " sudah ada.";
    return false;
  }
  out = {a, b, w};
  return true;
}

inline void tampilTabelLangkah(const string &judulTabel, const HasilMST &h) {
  warna(15);
  cout << "  " << judulTabel << endl;
  warna(8);
  cout << "  " << string(62, '-') << endl;
  warna(15);
  cout << "  " << left << setw(8) << "LANGKAH" << setw(14) << "JALUR" << right
       << setw(10) << "JARAK" << "  " << left << setw(18) << "STATUS" << right
       << setw(8) << "TOTAL" << endl;
  warna(8);
  cout << "  " << string(62, '-') << endl;

  int no = 1;
  for (const auto &l : h.langkah) {
    warna(8);
    cout << "  " << left << setw(8) << no++;
    warna(7);
    cout << setw(14) << (to_string(l.e.u) + " - " + to_string(l.e.v)) << right
         << setw(7) << l.e.w << " km" << "  ";
    if (l.diterima) {
      warna(10);
      cout << left << setw(18) << "DITERIMA";
    } else {
      warna(12);
      cout << left << setw(18) << "DITOLAK (siklus)";
    }
    warna(11);
    cout << right << setw(5) << l.total << " km" << endl;
  }
  warna(8);
  cout << "  " << string(62, '-') << endl;
  warna(7);
}

inline void tampilTabelHasilMST(const HasilMST &h) {
  warna(15);
  cout << "  Jalur Distribusi Utama (MST)" << endl;
  warna(8);
  cout << "  " << string(46, '-') << endl;
  warna(15);
  cout << "  " << left << setw(6) << "NO" << setw(14) << "TITIK A"
       << setw(14) << "TITIK B" << right << setw(10) << "JARAK" << endl;
  warna(8);
  cout << "  " << string(46, '-') << endl;

  int no = 1;
  for (const auto &e : h.edges) {
    int a = std::min(e.u, e.v), b = std::max(e.u, e.v);
    warna(8);
    cout << "  " << left << setw(6) << no++;
    warna(a == 0 ? 11 : 14);
    cout << setw(14) << ("Titik " + to_string(a));
    warna(b == 0 ? 11 : 14);
    cout << setw(14) << ("Titik " + to_string(b));
    warna(7);
    cout << right << setw(7) << e.w << " km" << endl;
  }
  warna(8);
  cout << "  " << string(46, '-') << endl;
  warna(15);
  cout << "  " << left << setw(34) << "TOTAL JARAK" << right << setw(7)
       << h.total << " km" << endl;
  warna(7);

  if (!h.terhubung) {
    warna(12);
    cout << endl
         << "  Peringatan: graf tidak terhubung (" << h.komponen
         << " komponen). Hasil berupa minimum spanning forest." << endl;
    warna(7);
  }
}

inline void tampilPerbandingan(const vector<vector<Edge>> &adj,
                               const HasilMST &k, const HasilMST &p) {
  int semua = totalSemuaJalur(adj);
  int jumlahJalur = (int)daftarEdge(adj).size();

  warna(15);
  cout << "  " << left << setw(28) << "KRITERIA" << right << setw(12)
       << "KRUSKAL" << setw(12) << "PRIM" << endl;
  warna(8);
  cout << "  " << string(52, '-') << endl;

  auto baris = [&](const string &nama, const string &a, const string &b) {
    warna(8);
    cout << "  " << left << setw(28) << nama;
    warna(7);
    cout << right << setw(12) << a << setw(12) << b << endl;
  };
  baris("Jalur terpilih", to_string(k.edges.size()),
        to_string(p.edges.size()));
  baris("Total jarak (km)", to_string(k.total), to_string(p.total));
  baris("Jalur yang ditinjau", to_string(k.langkah.size()),
        to_string(p.langkah.size()));
  baris("Struktur data", "Union-Find", "Priority Q");
  warna(8);
  cout << "  " << string(52, '-') << endl;

  warna(7);
  cout << "  Total seluruh jalur (" << jumlahJalur << " jalur) : " << semua
       << " km" << endl;
  cout << "  Total jalur MST                : " << k.total << " km" << endl;
  if (semua > 0) {
    int hemat = semua - k.total;
    warna(10);
    cout << "  Penghematan                    : " << hemat << " km ("
         << std::fixed << std::setprecision(1) << (100.0 * hemat / semua)
         << "%)" << endl;
    cout.unsetf(std::ios::floatfield);
  }
  warna(k.total == p.total ? 10 : 12);
  cout << "  "
       << (k.total == p.total
               ? "Kedua algoritma menghasilkan total jarak yang sama."
               : "PERINGATAN: total kedua algoritma berbeda!")
       << endl;
  warna(7);
}

inline void modeGrafKustom() {
  vector<vector<Edge>> adj(JUMLAH_KOTA);
  judul("Graf kustom", "masukkan jalur antar titik 0 - 9");
  warna(7);
  cout << "Format: <asal> <tujuan> <jarak km>   contoh: 0 1 4" << endl;
  cout << "Ketik 'selesai' untuk menghitung, 'batal' untuk kembali." << endl
       << endl;

  while (true) {
    warna(14);
    cout << "[" << daftarEdge(adj).size() << " jalur] > ";
    warna(7);
    string baris;
    if (!std::getline(cin, baris)) return;

    size_t aw = baris.find_first_not_of(" \t\r");
    if (aw == string::npos) {
      warna(12);
      cout << "Input kosong, coba lagi." << endl;
      warna(7);
      continue;
    }
    size_t ak = baris.find_last_not_of(" \t\r");
    string rapi = baris.substr(aw, ak - aw + 1);
    string kecil = rapi;
    for (auto &c : kecil) c = (char)tolower((unsigned char)c);

    if (kecil == "batal") {
      warna(8);
      cout << "Dibatalkan." << endl;
      warna(7);
      return;
    }
    if (kecil == "selesai") break;

    EdgeLengkap e;
    string err;
    if (!validasiBarisEdge(rapi, adj, e, err)) {
      warna(12);
      cout << "  " << err << endl;
      warna(7);
      continue;
    }
    tambahEdge(adj, e);
    warna(10);
    cout << "  Jalur " << e.u << " - " << e.v << " (" << e.w
         << " km) ditambahkan." << endl;
    warna(7);
  }

  cout << endl;
  if (daftarEdge(adj).empty()) {
    warna(12);
    cout << "Belum ada jalur yang dimasukkan." << endl;
    warna(7);
    return;
  }
  HasilMST k = jalankanKruskal(adj);
  tampilTabelLangkah("Langkah Kruskal", k);
  cout << endl;
  tampilTabelHasilMST(k);
}

inline void fitur7_MST(const vector<vector<Edge>> &adj) {
  while (true) {
    judul("Jalur distribusi utama", "minimum spanning tree (Kruskal & Prim)");
    opsi('1', "Algoritma Kruskal (tabel langkah)");
    opsi('2', "Algoritma Prim dari Titik 0 (tabel langkah)");
    opsi('3', "Bandingkan Kruskal vs Prim");
    opsi('4', "Hitung MST dari graf kustom (input sendiri)");
    opsi('0', "Kembali");
    cout << endl << "> ";

    int ch = getchCompat();
    if (ch == EOF) return;
    char pil = (char)ch;
    cout << pil << endl << endl;

    if (pil == '0') return;

    if (pil == '1') {
      HasilMST k = jalankanKruskal(adj);
      tampilTabelLangkah("Langkah Kruskal (jalur diurutkan by jarak)", k);
      cout << endl;
      tampilTabelHasilMST(k);
    } else if (pil == '2') {
      HasilMST p = jalankanPrim(adj);
      tampilTabelLangkah("Langkah Prim (mulai dari Titik 0)", p);
      cout << endl;
      tampilTabelHasilMST(p);
    } else if (pil == '3') {
      tampilPerbandingan(adj, jalankanKruskal(adj), jalankanPrim(adj));
    } else if (pil == '4') {
      modeGrafKustom();
    } else {
      warna(12);
      cout << "Pilihan tidak ada." << endl;
      warna(7);
    }

    tungguTombol();
  }
}

#endif
