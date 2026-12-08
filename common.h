#ifndef COMMON_H
#define COMMON_H

#include <cctype>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

using std::cin;
using std::cout;
using std::endl;
using std::left;
using std::right;
using std::setw;
using std::size_t;
using std::string;
using std::to_string;
using std::vector;
namespace chrono = std::chrono;
namespace this_thread = std::this_thread;

// ===================== DEPENDENSI CROSS-PLATFORM =====================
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

// ===================== MODEL DATA =====================
struct paket {
  int id;
  string bar;
  string kat;
  float bia;
};

inline vector<paket> dataPaket() {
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

// ===================== UTILITAS UI & FORMAT =====================
inline void warna(int kod) { setColor(kod); }

inline int warnaKat(const string &kat) {
  if (kat == "Elektronik") return 11;
  if (kat == "Dokumen") return 14;
  if (kat == "Pakaian") return 13;
  return 10;
}

inline string rupiah(float nil) {
  string str = to_string((long long)nil);
  string has = "";
  int cou = 0;
  for (int i = (int)str.size() - 1; i >= 0; i--) {
    has = str[i] + has;
    cou++;
    if (cou % 3 == 0 && i > 0)
      has = "." + has;
  }
  return "Rp " + has;
}

inline void judul(const string &jud, const string &sub) {
  clearScreen();
  warna(11);
  cout << jud << endl;
  warna(8);
  cout << sub << endl << endl;
  warna(7);
}

inline void opsi(char nom, const string &tek) {
  warna(14);
  cout << "  " << nom << "  ";
  warna(7);
  cout << tek << endl;
}

inline void tungguTombol() {
  warna(8);
  cout << endl << "tekan tombol apa saja...";
  warna(7);
  getchCompat();
}

inline void loading() {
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

inline void tabelTampil(const vector<paket> &lis) {
  if (lis.empty()) {
    warna(12);
    cout << "Tidak ada paket yang cocok." << endl;
    warna(7);
    return;
  }

  float tot = 0;
  warna(15);
  cout << "  " << left << setw(6) << "ID" << setw(30) << "BARANG"
       << setw(13) << "KATEGORI" << right << setw(12) << "BIAYA" << endl;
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
  int lebarTotal = 61 - 6 - (int)to_string(lis.size()).length();
  cout << right << setw(lebarTotal > 0 ? lebarTotal : 1) << rupiah(tot) << endl;
  warna(7);
}

// ===================== UTILITAS STRING & INPUT =====================
inline string kapitil(string inp) {
  if (inp.empty()) return inp;
  inp[0] = (char)toupper((unsigned char)inp[0]);
  for (size_t i = 1; i < inp.length(); ++i) {
    inp[i] = (char)tolower((unsigned char)inp[i]);
  }
  return inp;
}

inline bool parseIntKetat(const string &tok, int &out) {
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

inline bool bacaID(string tek, int &has) {
  size_t aw = tek.find_first_not_of(" \t");
  if (aw == string::npos) return false;
  size_t ak = tek.find_last_not_of(" \t");
  tek = tek.substr(aw, ak - aw + 1);
  if (tek[0] == '-') return false;
  return parseIntKetat(tek, has);
}

inline int bacaInt(const string &prompt) {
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

inline float bacaFloat(const string &prompt) {
  while (true) {
    cout << prompt;
    float v;
    if (cin >> v) {
      cin.ignore(10000, '\n');
      return v;
    }
    cin.clear();
    cin.ignore(10000, '\n');
    warna(12);
    cout << "Input tidak valid, masukkan angka.\n";
    warna(7);
  }
}

#endif