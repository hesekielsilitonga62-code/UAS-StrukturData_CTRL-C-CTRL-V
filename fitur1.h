#ifndef FITUR_1_H
#define FITUR_1_H

#include "common.h"

inline int partition(vector<paket> &daf, int low, int hig, int mod) {
  paket piv = daf[hig];
  int ind = low - 1;

  for (int i = low; i < hig; i++) {
    bool kon = false;
    if (mod == 1) {
      if (kapitil(daf[i].kat) < kapitil(piv.kat)) kon = true;
    } else if (mod == 2) {
      if (daf[i].bia < piv.bia) kon = true;
    } else if (mod == 3) {
      if (daf[i].bia > piv.bia) kon = true;
    } else if (mod == 4) {
      if (kapitil(daf[i].bar) < kapitil(piv.bar)) kon = true;
    }

    if (kon) {
      ind++;
      paket term = daf[ind];
      daf[ind] = daf[i];
      daf[i] = term;
    }
  }

  paket term = daf[ind + 1];
  daf[ind + 1] = daf[hig];
  daf[hig] = term;
  return ind + 1;
}

inline void quickSort(vector<paket> &daf, int low, int hig, int mod) {
  if (low < hig) {
    int piv = partition(daf, low, hig, mod);
    quickSort(daf, low, piv - 1, mod);
    quickSort(daf, piv + 1, hig, mod);
  }
}

inline void fitur1_Sorting(vector<paket> daf) {
  while (true) {
    judul("Urutkan paket", "quick sort");
    opsi('1', "Kategori, A sampai Z");
    opsi('2', "Biaya, termurah dulu");
    opsi('3', "Biaya, termahal dulu");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = (char)getchCompat();
    cout << pil << endl << endl;

    if (pil == '0') return;

    if (pil == '1' || pil == '2' || pil == '3') {
      int mod = pil - '0';
      if (!daf.empty()) {
        quickSort(daf, 0, (int)daf.size() - 1, mod);
      }
      tabelTampil(daf);
    } else {
      cout << "Pilihan tidak ada." << endl;
    }

    tungguTombol();
  }
}

#endif