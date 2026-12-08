#ifndef FITUR_4_H
#define FITUR_4_H

#include <algorithm>
#include <ctime>
#include <unordered_map>

#include "common.h"

using std::sort;
using std::unordered_map;

struct transaksi {
  string id;
  vector<paket> items;
  float total;
  string waktu;
};

inline string waktuSekarang() {
  time_t now = time(nullptr);
  tm *lt = localtime(&now);
  char buf[32];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", lt);
  return string(buf);
}

inline string idTransaksiBaru(int n) {
  string s = to_string(n);
  while (s.size() < 4)
    s = "0" + s;
  return "TRX-" + s;
}

inline bool adaDiManifest(const vector<paket> &m, int id) {
  for (const auto &p : m) {
    if (p.id == id)
      return true;
  }
  return false;
}

inline void tampilManifest(const vector<paket> &m) {
  judul("Manifest Kurir", to_string(m.size()) + " paket dalam muatan");
  if (m.empty()) {
    warna(12);
    cout << "Manifest kosong. Tambahkan paket dulu.\n";
    warna(7);
    return;
  }
  tabelTampil(m);
}

inline void tambahManifest(const vector<paket> &semua, vector<paket> &m) {
  judul("Tambah ke Manifest", "pilih paket dari daftar di bawah");
  tabelTampil(semua);
  cout << endl;
  int id = bacaInt("ID paket (0 untuk batal): ");
  if (id == 0)
    return;

  for (const auto &p : semua) {
    if (p.id == id) {
      if (adaDiManifest(m, id)) {
        warna(12);
        cout << "Paket sudah ada di manifest.\n";
      } else {
        m.push_back(p);
        warna(10);
        cout << "Paket \"" << p.bar << "\" ditambahkan.\n";
      }
      warna(7);
      return;
    }
  }
  warna(12);
  cout << "ID paket tidak ditemukan.\n";
  warna(7);
}

inline void hapusManifest(vector<paket> &m) {
  judul("Hapus dari Manifest", "paket yang dibatalkan");
  if (m.empty()) {
    warna(12);
    cout << "Manifest kosong.\n";
    warna(7);
    return;
  }
  tabelTampil(m);
  cout << endl;
  int id = bacaInt("ID paket yang dihapus (0 untuk batal): ");
  if (id == 0)
    return;

  for (size_t i = 0; i < m.size(); i++) {
    if (m[i].id == id) {
      warna(10);
      cout << "Paket \"" << m[i].bar << "\" dihapus dari manifest.\n";
      warna(7);
      m.erase(m.begin() + i);
      return;
    }
  }
  warna(12);
  cout << "ID tidak ada di manifest.\n";
  warna(7);
}

inline void prosesPengiriman(vector<paket> &m,
                             unordered_map<string, transaksi> &r,
                             int &counter) {
  judul("Proses Pengiriman", "konfirmasi manifest");
  if (m.empty()) {
    warna(12);
    cout << "Manifest kosong. Tidak ada yang bisa diproses.\n";
    warna(7);
    return;
  }
  tabelTampil(m);

  float total = 0;
  for (const auto &p : m)
    total += p.bia;

  warna(15);
  cout << "\n  Total biaya: ";
  warna(10);
  cout << rupiah(total) << endl;
  warna(7);

  cout << "\nKonfirmasi proses? (y/n): ";
  char c = (char)getchCompat();
  cout << c << endl;
  if (c != 'y' && c != 'Y') {
    warna(8);
    cout << "Dibatalkan.\n";
    warna(7);
    return;
  }

  transaksi t;
  t.id = idTransaksiBaru(counter++);
  t.items = m;
  t.total = total;
  t.waktu = waktuSekarang();

  r[t.id] = t;
  m.clear();

  warna(10);
  cout << "\nPengiriman diproses!\n";
  warna(15);
  cout << "  ID Transaksi: ";
  warna(14);
  cout << t.id << endl;
  warna(15);
  cout << "  Total       : ";
  warna(10);
  cout << rupiah(t.total) << endl;
  warna(7);
}

inline void lihatRiwayat(const unordered_map<string, transaksi> &r) {
  judul("Riwayat Transaksi", to_string(r.size()) + " transaksi tercatat");
  if (r.empty()) {
    warna(12);
    cout << "Belum ada transaksi.\n";
    warna(7);
    return;
  }

  vector<string> ids;
  for (const auto &kv : r)
    ids.push_back(kv.first);
  sort(ids.begin(), ids.end());

  warna(15);
  cout << "  " << left << setw(12) << "ID" << setw(22) << "WAKTU" << right
       << setw(6) << "ITEM" << setw(16) << "TOTAL" << endl;
  warna(8);
  cout << "  " << string(56, '-') << endl;

  for (const auto &id : ids) {
    const auto &t = r.at(id);
    warna(14);
    cout << "  " << left << setw(12) << t.id;
    warna(7);
    cout << setw(22) << t.waktu;
    warna(11);
    cout << right << setw(6) << t.items.size();
    warna(7);
    cout << setw(16) << rupiah(t.total) << endl;
  }
  warna(8);
  cout << "  " << string(56, '-') << endl;
  warna(7);
}

inline void detailTransaksi(const unordered_map<string, transaksi> &r) {
  judul("Detail Transaksi", "cari berdasarkan ID transaksi");
  if (r.empty()) {
    warna(12);
    cout << "Belum ada transaksi.\n";
    warna(7);
    return;
  }
  cout << "ID transaksi (contoh: TRX-0001): ";
  string id;
  getline(cin, id);
  if (id.empty()) {
    warna(12);
    cout << "Input kosong.\n";
    warna(7);
    return;
  }
  for (auto &c : id)
    c = (char)toupper((unsigned char)c);

  auto it = r.find(id);
  if (it == r.end()) {
    warna(12);
    cout << "\nID transaksi tidak ditemukan.\n";
    warna(7);
    return;
  }

  const transaksi &t = it->second;
  warna(15);
  cout << "\n  ID     : ";
  warna(14);
  cout << t.id << endl;
  warna(15);
  cout << "  Waktu  : ";
  warna(7);
  cout << t.waktu << endl;
  warna(15);
  cout << "  Status : ";
  warna(10);
  cout << "SELESAI" << endl;
  warna(15);
  cout << "  Total  : ";
  warna(10);
  cout << rupiah(t.total) << endl << endl;
  warna(7);
  tabelTampil(t.items);
}

inline void fitur4_Manifest(const vector<paket> &semua, vector<paket> &manifest,
                            unordered_map<string, transaksi> &riwayat,
                            int &counter) {
  while (true) {
    judul("Manifest & Riwayat", "modul pengiriman");
    opsi('1', "Tambah paket ke manifest");
    opsi('2', "Lihat manifest");
    opsi('3', "Hapus paket dari manifest");
    opsi('4', "Proses pengiriman");
    opsi('5', "Riwayat transaksi");
    opsi('6', "Detail transaksi by ID");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = (char)getchCompat();
    cout << pil << endl;

    if (pil == '0')
      return;
    else if (pil == '1')
      tambahManifest(semua, manifest);
    else if (pil == '2')
      tampilManifest(manifest);
    else if (pil == '3')
      hapusManifest(manifest);
    else if (pil == '4')
      prosesPengiriman(manifest, riwayat, counter);
    else if (pil == '5')
      lihatRiwayat(riwayat);
    else if (pil == '6')
      detailTransaksi(riwayat);
    else {
      warna(12);
      cout << "Pilihan tidak ada.\n";
      warna(7);
    }

    tungguTombol();
  }
}

#endif
