#include "common.h"
#include "fitur1.h"
#include "fitur2.h"
#include "fitur3.h"
#include "fitur4.h"
#include "fitur5.h"
#include "fitur6.h"
#include "fitur7.h"
#include "graf.h"
#include "pengujian.h"

int main(int argc, char **argv) {
  if (argc > 1 && string(argv[1]) == "--test") return jalankanPengujian();

  loading();

  vector<paket> daf;
  HashPaket tab;
  int gag = muatData(daf, tab);

  if (gag > 0) {
    warna(12);
    cout << gag << " paket ditolak karena ID duplikat." << endl;
    warna(7);
    this_thread::sleep_for(chrono::milliseconds(1500));
  }

  vector<paket> manifest;
  unordered_map<string, transaksi> riwayat;
  int counterTrx = 1;
  vector<vector<Edge>> graf = bangunGraf();

  while (true) {
    judul("Fast Track Logistics", "ada yang bisa dibantu?");
    opsi('1', "Urutkan daftar paket");
    opsi('2', "Cari paket by ID");
    opsi('3', "Cari paket");
    opsi('4', "Manifest & riwayat transaksi");
    opsi('5', "Penelusuran cabang");
    opsi('6', "Rute terpendek & ongkos kirim");
    opsi('7', "Jalur distribusi utama");
    opsi('0', "Keluar");
    cout << endl << "> ";

    int ch = getchCompat();
    if (ch == EOF) break;
    char pil = (char)ch;

    if (pil == '1')
      fitur1_Sorting(daf);
    else if (pil == '2')
      fitur2_Hash(tab);
    else if (pil == '3')
      fitur3_Searching(daf);
    else if (pil == '4')
      fitur4_Manifest(daf, manifest, riwayat, counterTrx);
    else if (pil == '5')
      fitur5_Traversal(graf);
    else if (pil == '6')
      fitur6_ShortestPath(graf);
    else if (pil == '7')
      fitur7_MST(graf);
    else if (pil == '0') {
      clearScreen();
      cout << "Terima kasih!" << endl;
      break;
    }
  }
  return 0;
}
