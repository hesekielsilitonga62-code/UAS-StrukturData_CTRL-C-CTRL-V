#ifndef FITUR_3_H
#define FITUR_3_H

#include "common.h"
#include "fitur1.h"

// Menyatukan binary search + ekspansi rentang untuk nama barang (tipe 1) dan kategori (tipe 2)
inline vector<paket> cariTeksBinary(vector<paket> &daf, const string &kunci, int tipe) {
  vector<paket> has;
  if (daf.empty()) return has;

  string target = kapitil(kunci);
  int sortMod = (tipe == 1) ? 4 : 1;
  quickSort(daf, 0, (int)daf.size() - 1, sortMod);

  auto ambilNilai = [&](const paket &p) -> string {
    string raw = kapitil(tipe == 1 ? p.bar : p.kat);
    return (tipe == 1) ? raw.substr(0, target.length()) : raw;
  };

  int low = 0, hig = (int)daf.size() - 1;
  int ket = -1;

  while (low <= hig) {
    int mid = (low + hig) / 2;
    string pembanding = (tipe == 1) ? kapitil(daf[mid].bar) : kapitil(daf[mid].kat);
    string cocok = ambilNilai(daf[mid]);

    if (cocok == target) {
      ket = mid;
      break;
    } else if (pembanding < target) {
      low = mid + 1;
    } else {
      hig = mid - 1;
    }
  }

  if (ket != -1) {
    int kir = ket;
    while (kir >= 0 && ambilNilai(daf[kir]) == target) {
      kir--;
    }
    int kan = kir + 1;
    while (kan < (int)daf.size() && ambilNilai(daf[kan]) == target) {
      has.push_back(daf[kan]);
      kan++;
    }
  }

  return has;
}

inline void fitur3_Searching(vector<paket> daf) {
  while (true) {
    judul("Cari paket", "binary search");
    opsi('1', "Nama barang");
    opsi('2', "Kategori");
    opsi('3', "Rentang biaya");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = (char)getchCompat();
    cout << pil << endl << endl;

    if (pil == '0') return;

    if (pil == '1' || pil == '2') {
      string car;
      if (pil == '1') {
        cout << "Nama atau awalan barang: ";
      } else {
        cout << "Kategori (Elektronik / Dokumen / Pakaian / Makanan): ";
      }
      getline(cin, car);

      vector<paket> has = cariTeksBinary(daf, car, pil - '0');
      cout << endl;
      tabelTampil(has);

    } else if (pil == '3') {
      float baw = bacaFloat("Biaya terendah (Rp): ");
      float ata = bacaFloat("Biaya tertinggi (Rp): ");

      vector<paket> has;
      if (!daf.empty()) {
        quickSort(daf, 0, (int)daf.size() - 1, 2);
        int low = 0, hig = (int)daf.size() - 1;
        int pos = (int)daf.size();

        while (low <= hig) {
          int mid = (low + hig) / 2;
          if (daf[mid].bia >= baw) {
            pos = mid;
            hig = mid - 1;
          } else {
            low = mid + 1;
          }
        }

        for (int i = pos; i < (int)daf.size() && daf[i].bia <= ata; i++) {
          has.push_back(daf[i]);
        }
      }
      cout << endl;
      tabelTampil(has);

    } else {
      cout << "Pilihan tidak ada." << endl;
    }

    tungguTombol();
  }
}

#endif