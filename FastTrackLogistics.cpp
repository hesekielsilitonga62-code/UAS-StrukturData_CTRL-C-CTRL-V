#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using std::cin;
using std::cout;
using std::endl;
using std::greater;
using std::left;
using std::numeric_limits;
using std::pair;
using std::priority_queue;
using std::queue;
using std::reverse;
using std::right;
using std::setw;
using std::size_t;
using std::sort;
using std::string;
using std::to_string;
using std::unordered_map;
using std::vector;
namespace chrono = std::chrono;
namespace this_thread = std::this_thread;

// ===================== dependensi cross platform =====================
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <conio.h>
#include <windows.h>

inline int getchCompat() { return _getch(); }
inline void clearScreen() { system("cls"); }
inline void setColor(int k) {
  SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), k);
}
#else
#include <cstdio>
#include <termios.h>
#include <unistd.h>

inline int getchCompat() {
  struct termios oldt, newt;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  int ch = getchar();
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  return ch;
}

inline void clearScreen() { std::cout << "\033[2J\033[H" << std::flush; }

inline void setColor(int k) {
  static const char *ansi[16] = {
      "\033[0m",  "\033[34m", "\033[32m", "\033[36m", "\033[31m", "\033[35m",
      "\033[33m", "\033[37m", "\033[90m", "\033[94m", "\033[92m", "\033[96m",
      "\033[91m", "\033[95m", "\033[93m", "\033[97m"};
  if (k >= 0 && k < 16)
    std::cout << ansi[k];
  std::cout.flush();
}
#endif
// ===========================================================

struct paket {
  int id;
  string bar;
  string kat;
  float bia;
};

vector<paket> dataPaket() {
  return {{101, "Laptop Kerja 14 Inch", "Elektronik", 45000},
          {102, "Monitor LED 24 Inch", "Elektronik", 65000},
          {103, "Keyboard Mechanical", "Elektronik", 25000},
          {104, "Powerbank 20.000 mAh", "Elektronik", 20000},
          {105, "Printer Inkjet", "Elektronik", 75000},
          {106, "Berkas Kontrak Kerja", "Dokumen", 15000},
          {107, "Ijazah & Transkrip", "Dokumen", 18000},
          {108, "Sertifikat Tanah", "Dokumen", 22000},
          {109, "Buku Katalog Produk", "Dokumen", 12000},
          {110, "Dokumen Pajak Tahunan", "Dokumen", 16000},
          {111, "Jaket Denim Tebal", "Pakaian", 28000},
          {112, "Sepatu Lari Olahraga", "Pakaian", 32000},
          {113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000},
          {114, "Tas Ransel Gunung", "Pakaian", 40000},
          {115, "Kaos Polos (1 Lusin)", "Pakaian", 35000},
          {116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000},
          {117, "Kue Kering Lebaran", "Makanan", 30000},
          {118, "Madu Hutan Murni", "Makanan", 26000},
          {119, "Keripik Pisang Cokelat", "Makanan", 14000},
          {120, "Rendang Kemasan Vakum", "Makanan", 28000}};
}

void warna(int kod) { setColor(kod); }

int warnaKat(string kat) {
  if (kat == "Elektronik") return 11;
  if (kat == "Dokumen") return 14;
  if (kat == "Pakaian") return 13;
  return 10;
}

string rupiah(float nil) {
  string str = to_string((long long)nil);
  string has = "";
  int cou = 0;
  for (int i = str.size() - 1; i >= 0; i--) {
    has = str[i] + has;
    cou++;
    if (cou % 3 == 0 && i > 0)
      has = "." + has;
  }
  return "Rp " + has;
}

void judul(string jud, string sub) {
  clearScreen();
  warna(11);
  cout << jud << endl;
  warna(8);
  cout << sub << endl << endl;
  warna(7);
}

void opsi(char nom, string tek) {
  warna(14);
  cout << "  " << nom << "  ";
  warna(7);
  cout << tek << endl;
}

// ===================== FITUR 2: HASHING =====================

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

int muatData(vector<paket> &daf, HashPaket &tab) {
  daf = dataPaket();
  int gag = 0;
  for (const auto &pak : daf) {
    if (!tab.tambah(pak)) gag++;
  }
  return gag;
}

bool bacaID(string tek, int &has) {
  size_t aw = tek.find_first_not_of(" \t");
  if (aw == string::npos) return false;
  size_t ak = tek.find_last_not_of(" \t");
  tek = tek.substr(aw, ak - aw + 1);

  if (tek.size() > 9) return false;
  for (char c : tek) {
    if (!isdigit((unsigned char)c)) return false;
  }
  has = stoi(tek);
  return true;
}

void detailPaket(const paket &pak, int idx, int pos) {
  warna(15);
  cout << "Paket ditemukan" << endl;
  warna(8);
  cout << string(40, '-') << endl;

  warna(8);
  cout << left << setw(12) << "ID";
  warna(7);
  cout << pak.id << endl;

  warna(8);
  cout << left << setw(12) << "Barang";
  warna(7);
  cout << pak.bar << endl;

  warna(8);
  cout << left << setw(12) << "Kategori";
  warna(warnaKat(pak.kat));
  cout << pak.kat << endl;

  warna(8);
  cout << left << setw(12) << "Biaya";
  warna(7);
  cout << rupiah(pak.bia) << endl;

  warna(8);
  cout << string(40, '-') << endl;
  cout << "hash(" << pak.id << ") = " << pak.id << " % " << HashPaket::UKU
       << " = bucket " << idx << ", urutan ke-" << pos << " di chain" << endl;
  warna(7);
}

void fitur2_Hash(const HashPaket &tab) {
  while (true) {
    judul("Cari paket by ID", "hash table");
    opsi('1', "Cari berdasarkan ID / nomor resi");
    opsi('2', "Lihat struktur hash table");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = getchCompat();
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

    warna(8);
    cout << endl << "tekan tombol apa saja...";
    warna(7);
    getchCompat();
  }
}

// ===================== FITUR 1 & 3: SORTING & SEARCHING =====================

void loading() {
  clearScreen();
  warna(11);
  cout << "Fast Track Logistics";
  warna(8);
  for (int i = 0; i < 5; i++) {
    cout << ".";
    this_thread::sleep_for(chrono::milliseconds(500));
  }
  cout << endl << endl;
  warna(7);
  cout << "Selamat datang!" << endl;
  this_thread::sleep_for(chrono::milliseconds(1500));
}

void tabelTampil(vector<paket> lis) {
  if (lis.empty()) {
    warna(12);
    cout << "Tidak ada paket yang cocok." << endl;
    warna(7);
    return;
  }

  float tot = 0;
  warna(15);
  cout << "  " << left << setw(6) << "ID" << setw(30) << "BARANG" << setw(13)
       << "KATEGORI" << right << setw(12) << "BIAYA" << endl;
  warna(8);
  cout << "  " << string(61, '-') << endl;

  for (const auto &pak : lis) {
    warna(8);
    cout << "  " << left << setw(6) << pak.id;
    warna(7);
    cout << setw(30) << pak.bar;
    warna(warnaKat(pak.kat));
    cout << setw(13) << pak.kat;
    warna(7);
    cout << right << setw(12) << rupiah(pak.bia) << endl;
    tot += pak.bia;
  }

  warna(8);
  cout << "  " << string(61, '-') << endl;
  cout << "  " << lis.size() << " paket";
  warna(15);
  cout << right << setw(61 - 6 - to_string(lis.size()).length()) << rupiah(tot)
       << endl;
  warna(7);
}

string kapitil(string inp) {
  if (inp.empty()) return inp;
  inp[0] = toupper(inp[0]);
  for (size_t i = 1; i < inp.length(); ++i) {
    inp[i] = tolower(inp[i]);
  }
  return inp;
}

int partition(vector<paket> &daf, int low, int hig, int mod) {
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

void quickSort(vector<paket> &daf, int low, int hig, int mod) {
  if (low < hig) {
    int piv = partition(daf, low, hig, mod);
    quickSort(daf, low, piv - 1, mod);
    quickSort(daf, piv + 1, hig, mod);
  }
}

void fitur1_Sorting(vector<paket> daf) {
  while (true) {
    judul("Urutkan paket", "quick sort");
    opsi('1', "Kategori, A sampai Z");
    opsi('2', "Biaya, termurah dulu");
    opsi('3', "Biaya, termahal dulu");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = getchCompat();
    cout << pil << endl << endl;

    if (pil == '1') {
      quickSort(daf, 0, daf.size() - 1, 1);
      tabelTampil(daf);
    } else if (pil == '2') {
      quickSort(daf, 0, daf.size() - 1, 2);
      tabelTampil(daf);
    } else if (pil == '3') {
      quickSort(daf, 0, daf.size() - 1, 3);
      tabelTampil(daf);
    } else if (pil == '0') {
      return;
    } else {
      cout << "Pilihan tidak ada." << endl;
    }

    warna(8);
    cout << endl << "tekan tombol apa saja...";
    warna(7);
    getchCompat();
  }
}

void fitur3_Searching(vector<paket> daf) {
  while (true) {
    judul("Cari paket", "binary search");
    opsi('1', "Nama barang");
    opsi('2', "Kategori");
    opsi('3', "Rentang biaya");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = getchCompat();
    cout << pil << endl << endl;

    if (pil == '0') return;

    vector<paket> has;

    if (pil == '1') {
      string car;
      cout << "Nama atau awalan barang: ";
      getline(cin, car);
      car = kapitil(car);

      quickSort(daf, 0, daf.size() - 1, 4);
      int low = 0, hig = daf.size() - 1;
      int ket = -1;

      while (low <= hig) {
        int mid = (low + hig) / 2;
        string nam = kapitil(daf[mid].bar);
        string awa = nam.substr(0, car.length());

        if (awa == car) {
          ket = mid;
          break;
        } else if (nam < car) {
          low = mid + 1;
        } else {
          hig = mid - 1;
        }
      }

      if (ket != -1) {
        int kir = ket;
        while (kir >= 0 &&
               kapitil(daf[kir].bar).substr(0, car.length()) == car) {
          kir--;
        }
        int kan = kir + 1;
        while (kan < (int)daf.size() &&
               kapitil(daf[kan].bar).substr(0, car.length()) == car) {
          has.push_back(daf[kan]);
          kan++;
        }
      }
      cout << endl;
      tabelTampil(has);

    } else if (pil == '2') {
      string car;
      cout << "Kategori (Elektronik / Dokumen / Pakaian / Makanan): ";
      getline(cin, car);
      car = kapitil(car);

      quickSort(daf, 0, daf.size() - 1, 1);
      int low = 0, hig = daf.size() - 1;
      int ket = -1;

      while (low <= hig) {
        int mid = (low + hig) / 2;
        string kat = kapitil(daf[mid].kat);

        if (kat == car) {
          ket = mid;
          break;
        } else if (kat < car) {
          low = mid + 1;
        } else {
          hig = mid - 1;
        }
      }

      if (ket != -1) {
        int kir = ket;
        while (kir >= 0 && kapitil(daf[kir].kat) == car) {
          kir--;
        }
        int kan = kir + 1;
        while (kan < (int)daf.size() && kapitil(daf[kan].kat) == car) {
          has.push_back(daf[kan]);
          kan++;
        }
      }
      cout << endl;
      tabelTampil(has);

    } else if (pil == '3') {
      float baw, ata;
      cout << "Biaya terendah (Rp): ";
      cin >> baw;
      cout << "Biaya tertinggi (Rp): ";
      cin >> ata;
      cin.ignore();

      quickSort(daf, 0, daf.size() - 1, 2);
      int low = 0, hig = daf.size() - 1;
      int pos = daf.size();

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
      cout << endl;
      tabelTampil(has);

    } else {
      cout << "Pilihan tidak ada." << endl;
    }

    warna(8);
    cout << endl << "tekan tombol apa saja...";
    warna(7);
    getchCompat();
  }
}

// ===================== FITUR 4: MANIFEST & RIWAYAT =====================

struct transaksi {
  string id;
  vector<paket> items;
  float total;
  string waktu;
};

string waktuSekarang() {
  time_t now = time(nullptr);
  tm *lt = localtime(&now);
  char buf[32];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", lt);
  return string(buf);
}

string idTransaksiBaru(int n) {
  string s = to_string(n);
  while (s.size() < 4) s = "0" + s;
  return "TRX-" + s;
}

bool adaDiManifest(const vector<paket> &m, int id) {
  for (const auto &p : m)
    if (p.id == id) return true;
  return false;
}

int bacaInt(string prompt) {
  while (true) {
    cout << prompt;
    int v;
    if (cin >> v) {
      cin.ignore(10000, '\n');
      return v;
    }
    cin.clear();
    cin.ignore(10000, '\n');
    warna(12);
    cout << "Input tidak valid, coba lagi.\n";
    warna(7);
  }
}

void tampilManifest(const vector<paket> &m) {
  judul("Manifest Kurir", to_string(m.size()) + " paket dalam muatan");
  if (m.empty()) {
    warna(12);
    cout << "Manifest kosong. Tambahkan paket dulu.\n";
    warna(7);
    return;
  }
  tabelTampil(m);
}

void tambahManifest(const vector<paket> &semua, vector<paket> &m) {
  judul("Tambah ke Manifest", "pilih paket dari daftar di bawah");
  tabelTampil(semua);
  cout << endl;
  int id = bacaInt("ID paket (0 untuk batal): ");
  if (id == 0) return;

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

void hapusManifest(vector<paket> &m) {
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
  if (id == 0) return;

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

void prosesPengiriman(vector<paket> &m, unordered_map<string, transaksi> &r,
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
  for (const auto &p : m) total += p.bia;

  warna(15);
  cout << "\n  Total biaya: ";
  warna(10);
  cout << rupiah(total) << endl;
  warna(7);

  cout << "\nKonfirmasi proses? (y/n): ";
  char c = getchCompat();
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

void lihatRiwayat(const unordered_map<string, transaksi> &r) {
  judul("Riwayat Transaksi", to_string(r.size()) + " transaksi tercatat");
  if (r.empty()) {
    warna(12);
    cout << "Belum ada transaksi.\n";
    warna(7);
    return;
  }

  vector<string> ids;
  for (const auto &kv : r) ids.push_back(kv.first);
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

void detailTransaksi(const unordered_map<string, transaksi> &r) {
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
  for (auto &c : id) c = toupper(c);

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

void fitur4_Manifest(const vector<paket> &semua, vector<paket> &manifest,
                     unordered_map<string, transaksi> &riwayat, int &counter) {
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

    char pil = getchCompat();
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

    warna(8);
    cout << endl << "tekan tombol apa saja...";
    warna(7);
    getchCompat();
  }
}

// ===================== GRAF JARINGAN CABANG (FITUR 5 & 6) =====================

struct Edge {
  int to;
  int jarak;
};

const int JUMLAH_KOTA = 10;
const float TARIF_PER_KM = 4000.0f;

string namaTitik(int id) {
  if (id == 0) return "Titik 0 (Gudang Pusat)";
  return "Titik " + to_string(id) + " (Cabang " + to_string(id) + ")";
}

vector<vector<Edge>> bangunGraf() {
  vector<vector<Edge>> adj(JUMLAH_KOTA);

  auto tambahJalur = [&](int u, int v, int w) {
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
  };

  // Sesuai graf Versi A (FastTrack Logistics)
  tambahJalur(0, 1, 4);
  tambahJalur(0, 2, 6);
  tambahJalur(0, 3, 5);
  tambahJalur(1, 4, 7);
  tambahJalur(1, 5, 3);
  tambahJalur(2, 3, 2);
  tambahJalur(2, 6, 8);
  tambahJalur(3, 5, 6);
  tambahJalur(3, 6, 4);
  tambahJalur(4, 7, 5);
  tambahJalur(4, 8, 9);
  tambahJalur(5, 7, 4);
  tambahJalur(5, 9, 10);
  tambahJalur(6, 9, 3);
  tambahJalur(7, 8, 2);
  tambahJalur(8, 9, 6);

  for (int i = 0; i < JUMLAH_KOTA; i++) {
    sort(adj[i].begin(), adj[i].end(),
         [](const Edge &a, const Edge &b) { return a.to < b.to; });
  }
  return adj;
}

void tampilKoneksiGraf(const vector<vector<Edge>> &adj) {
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

// ===================== FITUR 5: TRAVERSAL GRAF (BFS & DFS) =====================

vector<int> jalankanBFS(const vector<vector<Edge>> &adj, int mulai,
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

void dfsRekursif(const vector<vector<Edge>> &adj, int u, vector<bool> &visited,
                 vector<int> &urutan) {
  visited[u] = true;
  urutan.push_back(u);

  for (const auto &e : adj[u]) {
    if (!visited[e.to]) {
      dfsRekursif(adj, e.to, visited, urutan);
    }
  }
}

vector<int> jalankanDFS(const vector<vector<Edge>> &adj, int mulai) {
  vector<bool> visited(JUMLAH_KOTA, false);
  vector<int> urutan;
  dfsRekursif(adj, mulai, visited, urutan);
  return urutan;
}

void cetakUrutanTraversal(const string &label, const vector<int> &urutan) {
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

void fitur5_Traversal(const vector<vector<Edge>> &adj) {
  while (true) {
    judul("Penelusuran cabang", "traversal graf (BFS & DFS) dari Titik 0");
    opsi('1', "Simulasi BFS (jangkauan terdekat / per level)");
    opsi('2', "Simulasi DFS (penelusuran jalur mendalam)");
    opsi('3', "Bandingkan BFS & DFS + lihat peta koneksi");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = getchCompat();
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

    warna(8);
    cout << endl << "tekan tombol apa saja...";
    warna(7);
    getchCompat();
  }
}

// ===================== FITUR 6: SHORTEST PATH & ONGKOS KIRIM =====================

struct HasilDijkstra {
  vector<int> dist;
  vector<int> parent;
};

HasilDijkstra jalankanDijkstra(const vector<vector<Edge>> &adj, int mulai) {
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

vector<int> rekonstruksiRute(const vector<int> &parent, int tujuan) {
  vector<int> rute;
  for (int v = tujuan; v != -1; v = parent[v]) {
    rute.push_back(v);
  }
  reverse(rute.begin(), rute.end());
  return rute;
}

int cariBobotEdge(const vector<vector<Edge>> &adj, int u, int v) {
  for (const auto &e : adj[u]) {
    if (e.to == v) return e.jarak;
  }
  return 0;
}

void tampilRuteDetail(const vector<vector<Edge>> &adj, const HasilDijkstra &h,
                      int tujuan) {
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

void tampilSemuaRute(const HasilDijkstra &h) {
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

void fitur6_ShortestPath(const vector<vector<Edge>> &adj) {
  HasilDijkstra h = jalankanDijkstra(adj, 0);

  while (true) {
    judul("Rute terpendek & ongkos kirim",
          "algoritma Dijkstra dari Titik 0 (tarif Rp 4.000/km)");
    opsi('1', "Hitung rute & ongkos kirim ke kota tujuan");
    opsi('2', "Lihat tabel rute terpendek ke semua kota (1 - 9)");
    opsi('0', "Kembali");
    cout << endl << "> ";

    char pil = getchCompat();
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

    warna(8);
    cout << endl << "tekan tombol apa saja...";
    warna(7);
    getchCompat();
  }
}

// ===================== FITUR 7: JALUR DISTRIBUSI UTAMA (MST) =====================
// Minimum Spanning Tree: kumpulan jalur dengan total jarak terkecil yang tetap
// menghubungkan seluruh cabang. Diimplementasikan dengan Kruskal (Union-Find)
// dan Prim (priority queue). Jika graf tidak terhubung, hasilnya berupa
// minimum spanning forest (satu pohon per komponen).

struct EdgeLengkap {
  int u;
  int v;
  int w;
};

struct LangkahMST {
  EdgeLengkap e;
  bool diterima;
  int total; // total jarak berjalan setelah langkah ini
};

struct HasilMST {
  vector<EdgeLengkap> edges;   // jalur terpilih
  vector<LangkahMST> langkah;  // log langkah (untuk tabel)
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
      par[x] = par[par[x]]; // path halving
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

// Daftar edge unik (u < v), terurut by (w, u, v) agar hasil deterministik.
vector<EdgeLengkap> daftarEdge(const vector<vector<Edge>> &adj) {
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

HasilMST jalankanKruskal(const vector<vector<Edge>> &adj) {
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

HasilMST jalankanPrim(const vector<vector<Edge>> &adj) {
  typedef std::tuple<int, int, int> T; // (bobot, dari, ke)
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

int totalSemuaJalur(const vector<vector<Edge>> &adj) {
  int t = 0;
  for (const auto &e : daftarEdge(adj)) t += e.w;
  return t;
}

// ---------- Validasi input ----------

const int JARAK_MAKS = 1000;

// Parse bilangan bulat ketat: opsional '-', hanya digit, maks 9 digit.
bool parseIntKetat(const string &tok, int &out) {
  if (tok.empty()) return false;
  size_t i = 0;
  bool neg = false;
  if (tok[0] == '-') {
    neg = true;
    i = 1;
  }
  if (i >= tok.size() || tok.size() - i > 9) return false;
  long long v = 0;
  for (; i < tok.size(); i++) {
    if (!isdigit((unsigned char)tok[i])) return false;
    v = v * 10 + (tok[i] - '0');
  }
  out = (int)(neg ? -v : v);
  return true;
}

bool adaEdge(const vector<vector<Edge>> &adj, int u, int v) {
  for (const auto &e : adj[u])
    if (e.to == v) return true;
  return false;
}

// Validasi satu baris "u v jarak" terhadap graf yang sudah ada.
bool validasiBarisEdge(const string &baris, const vector<vector<Edge>> &adj,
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

void tambahEdge(vector<vector<Edge>> &adj, const EdgeLengkap &e) {
  adj[e.u].push_back({e.v, e.w});
  adj[e.v].push_back({e.u, e.w});
  sort(adj[e.u].begin(), adj[e.u].end(),
       [](const Edge &a, const Edge &b) { return a.to < b.to; });
  sort(adj[e.v].begin(), adj[e.v].end(),
       [](const Edge &a, const Edge &b) { return a.to < b.to; });
}

// ---------- Tampilan tabel ----------

void tampilTabelLangkah(const string &judulTabel, const HasilMST &h) {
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

void tampilTabelHasilMST(const HasilMST &h) {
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

void tampilPerbandingan(const vector<vector<Edge>> &adj, const HasilMST &k,
                        const HasilMST &p) {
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
  cout << "  " << (k.total == p.total
                       ? "Kedua algoritma menghasilkan total jarak yang sama."
                       : "PERINGATAN: total kedua algoritma berbeda!")
       << endl;
  warna(7);
}

// Input graf kustom dengan validasi per baris.
void modeGrafKustom() {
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

void fitur7_MST(const vector<vector<Edge>> &adj) {
  while (true) {
    judul("Jalur distribusi utama", "minimum spanning tree (Kruskal & Prim)");
    opsi('1', "Algoritma Kruskal (tabel langkah)");
    opsi('2', "Algoritma Prim dari Titik 0 (tabel langkah)");
    opsi('3', "Bandingkan Kruskal vs Prim");
    opsi('4', "Hitung MST dari graf kustom (input sendiri)");
    opsi('0', "Kembali");
    cout << endl << "> ";

    int ch = getchCompat();
    if (ch == EOF) return; // stdin habis: keluar agar tidak loop selamanya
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

    warna(8);
    cout << endl << "tekan tombol apa saja...";
    warna(7);
    getchCompat();
  }
}

// ===================== PENGUJIAN (jalankan dengan: ./app --test) =====================

static int gLulus = 0, gGagal = 0;

#define CEK(kond, nama)                                                       \
  do {                                                                        \
    if (kond) {                                                               \
      gLulus++;                                                               \
      cout << "  [LULUS] " << nama << endl;                                   \
    } else {                                                                  \
      gGagal++;                                                               \
      cout << "  [GAGAL] " << nama << "  (baris " << __LINE__ << ")" << endl; \
    }                                                                         \
  } while (0)

// Cek hasil benar-benar pohon/hutan perentang: tidak ada siklus & jumlah edge.
static bool strukturMSTValid(const vector<vector<Edge>> &adj,
                             const HasilMST &h) {
  int n = (int)adj.size();
  UnionFind uf(n);
  for (const auto &e : h.edges) {
    if (!adaEdge(adj, e.u, e.v)) return false;     // edge harus ada di graf
    if (!uf.gabung(e.u, e.v)) return false;        // tidak boleh siklus
  }
  return (int)h.edges.size() == n - h.komponen;
}

// Brute force: bobot minimum spanning tree dengan mencoba semua subset edge.
static int bruteForceMST(const vector<vector<Edge>> &adj) {
  int n = (int)adj.size();
  vector<EdgeLengkap> es = daftarEdge(adj);
  int m = (int)es.size(), best = -1;
  for (int mask = 0; mask < (1 << m); mask++) {
    if (__builtin_popcount(mask) != n - 1) continue;
    UnionFind uf(n);
    int tot = 0;
    bool ok = true;
    for (int i = 0; i < m && ok; i++)
      if (mask & (1 << i)) {
        ok = uf.gabung(es[i].u, es[i].v);
        tot += es[i].w;
      }
    if (ok && (best < 0 || tot < best)) best = tot;
  }
  return best; // -1 jika tidak ada spanning tree
}

static vector<vector<Edge>> grafAcak(int n, int m, unsigned &seed) {
  vector<vector<Edge>> adj(n);
  auto rnd = [&]() {
    seed = seed * 1103515245u + 12345u;
    return (seed >> 16) & 0x7fff;
  };
  // rantai dulu agar terhubung, lalu tambah edge acak
  for (int i = 1; i < n; i++)
    tambahEdge(adj, {(int)(rnd() % i), i, (int)(rnd() % 20) + 1});
  for (int k = 0; k < m; k++) {
    int a = rnd() % n, b = rnd() % n;
    if (a == b || adaEdge(adj, a, b)) continue;
    tambahEdge(adj, {a, b, (int)(rnd() % 20) + 1});
  }
  return adj;
}

int jalankanPengujian() {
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
    for (auto &l : k.langkah) tolak += !l.diterima;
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
      int n = 2 + t % 5; // 2..6 titik
      vector<vector<Edge>> g = grafAcak(n, 6, seed);
      HasilMST k = jalankanKruskal(g), p = jalankanPrim(g);
      if (k.total != p.total) semuaSama = false;
      if (!strukturMSTValid(g, k) || !strukturMSTValid(g, p)) semuaValid = false;
      if (daftarEdge(g).size() <= 14 && k.total != bruteForceMST(g))
        semuaBrute = false;
    }
    CEK(semuaSama, "200 graf acak: total Kruskal == Prim");
    CEK(semuaValid, "200 graf acak: struktur selalu valid");
    CEK(semuaBrute, "200 graf acak: total == hasil brute force");

    bool besar = true;
    for (int t = 0; t < 50; t++) {
      vector<vector<Edge>> g = grafAcak(10, 20, seed);
      if (jalankanKruskal(g).total != jalankanPrim(g).total) besar = false;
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
    CEK(!validasiBarisEdge("2 3 5x", g, e, err), "angka bercampur huruf ditolak");
    CEK(!validasiBarisEdge("2 3 4.5", g, e, err), "desimal ditolak");
    CEK(!validasiBarisEdge("2 3 99999999999", g, e, err),
        "angka terlalu besar (overflow) ditolak");
    CEK(!validasiBarisEdge("-1 3 5", g, e, err), "titik negatif ditolak");
    CEK(!validasiBarisEdge("2 10 5", g, e, err), "titik di luar rentang (10)");
    CEK(!validasiBarisEdge("3 3 5", g, e, err), "self-loop ditolak");
    CEK(!validasiBarisEdge("2 3 0", g, e, err), "jarak 0 ditolak");
    CEK(!validasiBarisEdge("2 3 -4", g, e, err), "jarak negatif ditolak");
    CEK(!validasiBarisEdge("2 3 1001", g, e, err), "jarak > batas ditolak");
    CEK(validasiBarisEdge("2 3 1000", g, e, err), "jarak = batas atas diterima");
    CEK(!validasiBarisEdge("0 1 9", g, e, err), "jalur duplikat ditolak");
    CEK(!validasiBarisEdge("1 0 9", g, e, err),
        "jalur duplikat (arah terbalik) ditolak");
    CEK(!err.empty(), "pesan error terisi saat ditolak");
  }

  cout << "\n=== Hasil: " << gLulus << " lulus, " << gGagal << " gagal ===" << endl;
  return gGagal == 0 ? 0 : 1;
}

void fiturKosong(string jud) {
  judul(jud, "belum tersedia");
  warna(8);
  cout << "tekan tombol apa saja...";
  warna(7);
  getchCompat();
}

// ===================== MAIN =====================

int main(int argc, char **argv) {
  if (argc > 1 && string(argv[1]) == "--test") return jalankanPengujian();

  loading();

  // Initialize both the array and the hash table
  vector<paket> daf;
  HashPaket tab;
  int gag = muatData(daf, tab);

  if (gag > 0) {
    warna(12);
    cout << gag << " paket ditolak karena ID duplikat." << endl;
    warna(7);
    this_thread::sleep_for(chrono::milliseconds(1500));
  }

  // Initialize feature 4 variables
  vector<paket> manifest;
  unordered_map<string, transaksi> riwayat;
  int counterTrx = 1;

  // Initialize graph for features 5 & 6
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
