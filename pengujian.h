#ifndef PENGUJIAN_H
#define PENGUJIAN_H

#include "fitur7.h"

static int gLulus = 0, gGagal = 0;

#define CEK(kond, nama)                                                        \
  do {                                                                         \
    if (kond) {                                                                \
      gLulus++;                                                                \
      cout << "  [LULUS] " << nama << endl;                                    \
    } else {                                                                   \
      gGagal++;                                                                \
      cout << "  [GAGAL] " << nama << "  (baris " << __LINE__ << ")" << endl;  \
    }                                                                          \
  } while (0)

inline bool strukturMSTValid(const vector<vector<Edge>> &adj,
                             const HasilMST &h) {
  int n = (int)adj.size();
  UnionFind uf(n);
  for (const auto &e : h.edges) {
    if (!adaEdge(adj, e.u, e.v))
      return false;
    if (!uf.gabung(e.u, e.v))
      return false;
  }
  return (int)h.edges.size() == n - h.komponen;
}

inline int bruteForceMST(const vector<vector<Edge>> &adj) {
  int n = (int)adj.size();
  vector<EdgeLengkap> es = daftarEdge(adj);
  int m = (int)es.size(), best = -1;
  for (int mask = 0; mask < (1 << m); mask++) {
    if (__builtin_popcount(mask) != n - 1)
      continue;
    UnionFind uf(n);
    int tot = 0;
    bool ok = true;
    for (int i = 0; i < m && ok; i++)
      if (mask & (1 << i)) {
        ok = uf.gabung(es[i].u, es[i].v);
        tot += es[i].w;
      }
    if (ok && (best < 0 || tot < best))
      best = tot;
  }
  return best;
}

inline vector<vector<Edge>> grafAcak(int n, int m, unsigned &seed) {
  vector<vector<Edge>> adj(n);
  auto rnd = [&]() {
    seed = seed * 1103515245u + 12345u;
    return (seed >> 16) & 0x7fff;
  };
  for (int i = 1; i < n; i++)
    tambahEdge(adj, {(int)(rnd() % i), i, (int)(rnd() % 20) + 1});
  for (int k = 0; k < m; k++) {
    int a = rnd() % n, b = rnd() % n;
    if (a == b || adaEdge(adj, a, b))
      continue;
    tambahEdge(adj, {a, b, (int)(rnd() % 20) + 1});
  }
  return adj;
}

inline int jalankanPengujian() {
  cout << "=== Pengujian MST - Fast Track Logistics ===" << endl;

  cout << "\n[Union-Find]" << endl;
  {
    UnionFind uf(5);
    CEK(uf.cari(0) != uf.cari(1), "awalnya tiap titik terpisah");
    CEK(uf.gabung(0, 1), "gabung 0-1 berhasil");
    CEK(!uf.gabung(1, 0), "gabung ulang 1-0 ditolak (sudah satu set)");
    uf.gabung(2, 3);
    uf.gabung(1, 3);
    CEK(uf.cari(0) == uf.cari(2), "transitif: 0 dan 2 satu set");
    CEK(uf.cari(4) != uf.cari(0), "titik 4 tetap terpisah");
  }

  cout << "\n[Graf Versi A: Kruskal & Prim]" << endl;
  {
    vector<vector<Edge>> g = bangunGraf();
    CEK(daftarEdge(g).size() == 16, "graf Versi A memiliki 16 jalur unik");
    CEK(totalSemuaJalur(g) == 84, "total seluruh jalur = 84 km");

    HasilMST k = jalankanKruskal(g), p = jalankanPrim(g);
    CEK(k.terhubung && p.terhubung, "graf terhubung (1 komponen)");
    CEK(k.edges.size() == 9 && p.edges.size() == 9, "MST punya 9 edge (V-1)");
    CEK(k.total == 32, "total Kruskal = 32 km");
    CEK(p.total == 32, "total Prim = 32 km");
    CEK(strukturMSTValid(g, k), "struktur Kruskal valid (tanpa siklus)");
    CEK(strukturMSTValid(g, p), "struktur Prim valid (tanpa siklus)");
    CEK(k.langkah.size() == 16, "Kruskal meninjau semua 16 jalur");
    int tolak = 0;
    for (auto &l : k.langkah)
      tolak += !l.diterima;
    CEK(tolak == 7, "Kruskal menolak 7 jalur (16 - 9)");
    CEK(k.langkah.back().total == k.total, "total berjalan akhir = total MST");
    CEK(bruteForceMST(g) == 32, "brute force (semua subset 9 edge) = 32 km");
  }

  cout << "\n[Kasus tepi]" << endl;
  {
    vector<vector<Edge>> kosong(JUMLAH_KOTA);
    HasilMST k = jalankanKruskal(kosong), p = jalankanPrim(kosong);
    CEK(k.edges.empty() && k.total == 0, "graf tanpa jalur: MST kosong");
    CEK(k.komponen == JUMLAH_KOTA && p.komponen == JUMLAH_KOTA,
        "graf tanpa jalur: 10 komponen");
    CEK(!k.terhubung && !p.terhubung, "graf tanpa jalur: tidak terhubung");

    vector<vector<Edge>> tak(JUMLAH_KOTA);
    tambahEdge(tak, {0, 1, 5});
    tambahEdge(tak, {1, 2, 3});
    tambahEdge(tak, {0, 2, 9});
    tambahEdge(tak, {5, 6, 4});
    HasilMST k2 = jalankanKruskal(tak), p2 = jalankanPrim(tak);
    CEK(k2.komponen == 7 && p2.komponen == 7, "graf terputus: 7 komponen");
    CEK(k2.total == 12 && p2.total == 12, "graf terputus: hutan total 12 km");
    CEK(!k2.terhubung, "graf terputus ditandai tidak terhubung");
    CEK(strukturMSTValid(tak, k2) && strukturMSTValid(tak, p2),
        "hutan perentang valid");

    vector<vector<Edge>> satu(2);
    tambahEdge(satu, {0, 1, 7});
    CEK(jalankanKruskal(satu).total == 7 && jalankanPrim(satu).total == 7,
        "dua titik satu jalur: total 7");

    vector<vector<Edge>> sama(4);
    tambahEdge(sama, {0, 1, 2});
    tambahEdge(sama, {1, 2, 2});
    tambahEdge(sama, {2, 3, 2});
    tambahEdge(sama, {0, 3, 2});
    tambahEdge(sama, {0, 2, 2});
    CEK(jalankanKruskal(sama).total == 6 && jalankanPrim(sama).total == 6,
        "bobot semua sama: total 6");

    vector<vector<Edge>> nol;
    HasilMST kn = jalankanKruskal(nol), pn = jalankanPrim(nol);
    CEK(kn.edges.empty() && pn.edges.empty() && !kn.terhubung,
        "graf 0 titik tidak crash");
  }

  cout << "\n[Acak: Kruskal = Prim = Brute Force]" << endl;
  {
    unsigned seed = 12345;
    bool semuaSama = true, semuaValid = true, semuaBrute = true;
    for (int t = 0; t < 200; t++) {
      int n = 2 + t % 5;
      vector<vector<Edge>> g = grafAcak(n, 6, seed);
      HasilMST k = jalankanKruskal(g), p = jalankanPrim(g);
      if (k.total != p.total)
        semuaSama = false;
      if (!strukturMSTValid(g, k) || !strukturMSTValid(g, p))
        semuaValid = false;
      if (daftarEdge(g).size() <= 14 && k.total != bruteForceMST(g))
        semuaBrute = false;
    }
    CEK(semuaSama, "200 graf acak: total Kruskal == Prim");
    CEK(semuaValid, "200 graf acak: struktur selalu valid");
    CEK(semuaBrute, "200 graf acak: total == hasil brute force");

    bool besar = true;
    for (int t = 0; t < 50; t++) {
      vector<vector<Edge>> g = grafAcak(10, 20, seed);
      if (jalankanKruskal(g).total != jalankanPrim(g).total)
        besar = false;
    }
    CEK(besar, "50 graf acak 10 titik: Kruskal == Prim");
  }

  cout << "\n[Validasi input]" << endl;
  {
    vector<vector<Edge>> g(JUMLAH_KOTA);
    tambahEdge(g, {0, 1, 4});
    EdgeLengkap e;
    string err;
    CEK(validasiBarisEdge("2 3 5", g, e, err) && e.u == 2 && e.v == 3 &&
            e.w == 5,
        "input valid '2 3 5' diterima");
    CEK(validasiBarisEdge("  2 \t 3   5  ", g, e, err),
        "spasi/tab berlebih diterima");
    CEK(!validasiBarisEdge("", g, e, err), "baris kosong ditolak");
    CEK(!validasiBarisEdge("2 3", g, e, err), "kurang dari 3 nilai ditolak");
    CEK(!validasiBarisEdge("2 3 5 7", g, e, err), "lebih dari 3 nilai ditolak");
    CEK(!validasiBarisEdge("a b c", g, e, err), "huruf ditolak");
    CEK(!validasiBarisEdge("2 3 5x", g, e, err),
        "angka bercampur huruf ditolak");
    CEK(!validasiBarisEdge("2 3 4.5", g, e, err), "desimal ditolak");
    CEK(!validasiBarisEdge("2 3 99999999999", g, e, err),
        "angka terlalu besar (overflow) ditolak");
    CEK(!validasiBarisEdge("-1 3 5", g, e, err), "titik negatif ditolak");
    CEK(!validasiBarisEdge("2 10 5", g, e, err), "titik di luar rentang (10)");
    CEK(!validasiBarisEdge("3 3 5", g, e, err), "self-loop ditolak");
    CEK(!validasiBarisEdge("2 3 0", g, e, err), "jarak 0 ditolak");
    CEK(!validasiBarisEdge("2 3 -4", g, e, err), "jarak negatif ditolak");
    CEK(!validasiBarisEdge("2 3 1001", g, e, err), "jarak > batas ditolak");
    CEK(validasiBarisEdge("2 3 1000", g, e, err),
        "jarak = batas atas diterima");
    CEK(!validasiBarisEdge("0 1 9", g, e, err), "jalur duplikat ditolak");
    CEK(!validasiBarisEdge("1 0 9", g, e, err),
        "jalur duplikat (arah terbalik) ditolak");
    CEK(!err.empty(), "pesan error terisi saat ditolak");
  }

  cout << "\n=== Hasil: " << gLulus << " lulus, " << gGagal
       << " gagal ===" << endl;
  return gGagal == 0 ? 0 : 1;
}

#endif
