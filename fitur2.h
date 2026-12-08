#ifndef FITUR_2_H
#define FITUR_2_H

#include "common.h"

struct simpul {
  paket dat;
  simpul *nex;
};

class HashPaket {
public:
  static const int UKU = 20;

private:
  simpul *buc[UKU];
  int jum;

public:
  HashPaket() {
    for (int i = 0; i < UKU; i++) buc[i] = nullptr;
    jum = 0;
  }

  ~HashPaket() {
    for (int i = 0; i < UKU; i++) {
      simpul *cur = buc[i];
      while (cur != nullptr) {
        simpul *hap = cur;
        cur = cur->nex;
        delete hap;
      }
    }
  }

  HashPaket(const HashPaket &) = delete;
  HashPaket &operator=(const HashPaket &) = delete;

  int fungsiHash(int id) const { return id % UKU; }
  int banyak() const { return jum; }

  bool tambah(const paket &pak) {
    int idx = fungsiHash(pak.id);

    for (simpul *cur = buc[idx]; cur != nullptr; cur = cur->nex) {
      if (cur->dat.id == pak.id) return false;
    }

    simpul *baru = new simpul{pak, nullptr};
    if (buc[idx] == nullptr) {
      buc[idx] = baru;
    } else {
      simpul *cur = buc[idx];
      while (cur->nex != nullptr) cur = cur->nex;
      cur->nex = baru;
    }
    jum++;
    return true;
  }

  const paket *cari(int id, int &idx, int &pos) const {
    idx = fungsiHash(id);
    pos = 0;
    for (simpul *cur = buc[idx]; cur != nullptr; cur = cur->nex) {
      pos++;
      if (cur->dat.id == id) return &cur->dat;
    }
    return nullptr;
  }

  void tampilStruktur() const {
    warna(15);
    cout << "  " << left << setw(8) << "BUCKET" << "ISI (ID paket)" << endl;
    warna(8);
    cout << "  " << string(50, '-') << endl;

    int kol = 0;
    for (int i = 0; i < UKU; i++) {
      warna(8);
      cout << "  " << left << setw(8) << i;

      if (buc[i] == nullptr) {
        warna(8);
        cout << "(kosong)" << endl;
        continue;
      }

      kol++;
      for (simpul *cur = buc[i]; cur != nullptr; cur = cur->nex) {
        warna(warnaKat(cur->dat.kat));
        cout << cur->dat.id;
        if (cur->nex != nullptr) {
          warna(8);
          cout << " -> ";
        }
      }
      cout << endl;
    }

    warna(8);
    cout << "  " << string(50, '-') << endl;
    cout << "  " << jum << " paket, " << kol << " dari " << UKU
         << " bucket terisi" << endl;
    warna(7);
  }
};

inline int muatData(vector<paket> &daf, HashPaket &tab) {
  daf = dataPaket();
  int gag = 0;
  for (const auto &pak : daf) {
    if (!tab.tambah(pak)) gag++;
  }
  return gag;
}

inline void detailPaket(const paket &pak, int idx, int pos) {
  warna(15);
  cout << "Paket ditemukan" << endl;
  warna(8);
  cout << string(40, '-') << endl;

  warna(8); cout << left << setw(12) << "ID";
  warna(7); cout << pak.id << endl;

  warna(8); cout << left << setw(12) << "Barang";
  warna(7); cout << pak.bar << endl;

  warna(8); cout << left << setw(12) << "Kategori";
  warna(warnaKat(pak.kat));
  cout << pak.kat << endl;

  warna(8); cout << left << setw(12) << "Biaya";
  warna(7); cout << rupiah(pak.bia) << endl;

  warna(8);
  cout << string(40, '-') << endl;
  cout << "hash(" << pak.id << ") = " << pak.id << " % " << HashPaket::UKU
       << " = bucket " << idx << ", urutan ke-" << pos << " di chain" << endl;
  warna(7);
}

inline void fitur2_Hash(const HashPaket &tab) {
  while (true) {
    judul("Cari paket by ID", "hash table");
    opsi('1', "Cari berdasarkan ID / nomor resi");
    opsi('2', "Lihat struktur hash table");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = (char)getchCompat();
    cout << pil << endl << endl;

    if (pil == '0') return;

    if (pil == '1') {
      cout << "Masukkan ID paket: ";
      string inp;
      getline(cin, inp);
      cout << endl;

      int id;
      if (!bacaID(inp, id)) {
        warna(12);
        cout << "ID tidak valid. Masukkan angka saja." << endl;
        warna(7);
      } else {
        int idx, pos;
        const paket *has = tab.cari(id, idx, pos);
        if (has != nullptr) {
          detailPaket(*has, idx, pos);
        } else {
          warna(12);
          cout << "Paket dengan ID " << id << " tidak ditemukan." << endl;
          warna(8);
          cout << "(dicek di bucket " << idx << ")" << endl;
          warna(7);
        }
      }
    } else if (pil == '2') {
      tab.tampilStruktur();
    } else {
      cout << "Pilihan tidak ada." << endl;
    }

    tungguTombol();
  }
}

#endif
