#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <thread>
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

void fiturKosong(string jud) {
  judul(jud, "belum tersedia");
  warna(8);
  cout << "tekan tombol apa saja...";
  warna(7);
  getchCompat();
}

// ===================== MAIN =====================

int main() {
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

    char pil = getchCompat();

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
      fiturKosong("Jalur distribusi utama");
    else if (pil == '0') {
      clearScreen();
      cout << "Terima kasih!" << endl;
      break;
    }
  }
  return 0;
}
