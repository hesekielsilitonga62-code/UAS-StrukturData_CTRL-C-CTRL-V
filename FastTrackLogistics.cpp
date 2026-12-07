#define NOMINMAX
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <cctype>
#include <conio.h>
#include <windows.h>
 
using namespace std;
 
struct paket {
    int id;
    string bar;
    string kat;
    float bia;
};
 
vector<paket> dataPaket() {
    return {
        {101, "Laptop Kerja 14 Inch",           "Elektronik",   45000},
        {102, "Monitor LED 24 Inch",            "Elektronik",   65000},
        {103, "Keyboard Mechanical",            "Elektronik",   25000},
        {104, "Powerbank 20.000 mAh",           "Elektronik",   20000},
        {105, "Printer Inkjet",                 "Elektronik",   75000},
        {106, "Berkas Kontrak Kerja",           "Dokumen",      15000},
        {107, "Ijazah & Transkrip",             "Dokumen",      18000},
        {108, "Sertifikat Tanah",               "Dokumen",      22000},
        {109, "Buku Katalog Produk",            "Dokumen",      12000},
        {110, "Dokumen Pajak Tahunan",          "Dokumen",      16000},
        {111, "Jaket Denim Tebal",              "Pakaian",      28000},
        {112, "Sepatu Lari Olahraga",           "Pakaian",      32000},
        {113, "Kemeja Batik Lengan Panjang",    "Pakaian",      18000},
        {114, "Tas Ransel Gunung",              "Pakaian",      40000},
        {115, "Kaos Polos (1 Lusin)",           "Pakaian",      35000},
        {116, "Kopi Biji Gayo 1 Kg",            "Makanan",      24000},
        {117, "Kue Kering Lebaran",             "Makanan",      30000},
        {118, "Madu Hutan Murni",               "Makanan",      26000},
        {119, "Keripik Pisang Cokelat",         "Makanan",      14000},
        {120, "Rendang Kemasan Vakum",          "Makanan",      28000}
    };
}
 
void warna(int kod) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), kod);
}
 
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
        if (cou % 3 == 0 && i > 0) has = "." + has;
    }
    return "Rp " + has;
}
 
void judul(string jud, string sub) {
    system("cls");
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
 

struct simpul {
    paket dat;
    simpul* nex;
};
 
class HashPaket {
public:
    static const int UKU = 23;
 
private:
    simpul* buc[UKU];
    int jum;
 
public:
    HashPaket() {
        for (int i = 0; i < UKU; i++) buc[i] = nullptr;
        jum = 0;
    }
 
    ~HashPaket() {
        for (int i = 0; i < UKU; i++) {
            simpul* cur = buc[i];
            while (cur != nullptr) {
                simpul* hap = cur;
                cur = cur->nex;
                delete hap;
            }
        }
    }

    HashPaket(const HashPaket&) = delete;
    HashPaket& operator=(const HashPaket&) = delete;
 
    int fungsiHash(int id) const {
        return id % UKU;
    }
 
    int banyak() const { return jum; }
 
    // return false jika ID sudah ada (duplikat)
    bool tambah(const paket& pak) {
        int idx = fungsiHash(pak.id);
 
        for (simpul* cur = buc[idx]; cur != nullptr; cur = cur->nex) {
            if (cur->dat.id == pak.id) return false;
        }
 
        simpul* baru = new simpul{pak, nullptr};
        if (buc[idx] == nullptr) {
            buc[idx] = baru;
        } else {
            simpul* cur = buc[idx];
            while (cur->nex != nullptr) cur = cur->nex;
            cur->nex = baru;
        }
        jum++;
        return true;
    }

        const paket* cari(int id, int& idx, int& pos) const {
        idx = fungsiHash(id);
        pos = 0;
        for (simpul* cur = buc[idx]; cur != nullptr; cur = cur->nex) {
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
            for (simpul* cur = buc[i]; cur != nullptr; cur = cur->nex) {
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
 
int muatData(vector<paket>& daf, HashPaket& tab) {
    daf = dataPaket();
 
    int gag = 0;
    for (const auto& pak : daf) {
        if (!tab.tambah(pak)) gag++;
    }
    return gag;
}

bool bacaID(string tek, int& has) {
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
 
void detailPaket(const paket& pak, int idx, int pos) {
    warna(15);
    cout << "Paket ditemukan" << endl;
    warna(8);
    cout << string(40, '-') << endl;
 
    warna(8);  cout << left << setw(12) << "ID";
    warna(7);  cout << pak.id << endl;
 
    warna(8);  cout << left << setw(12) << "Barang";
    warna(7);  cout << pak.bar << endl;
 
    warna(8);  cout << left << setw(12) << "Kategori";
    warna(warnaKat(pak.kat));
    cout << pak.kat << endl;
 
    warna(8);  cout << left << setw(12) << "Biaya";
    warna(7);  cout << rupiah(pak.bia) << endl;
 
    warna(8);
    cout << string(40, '-') << endl;
    cout << "hash(" << pak.id << ") = " << pak.id << " % "
         << HashPaket::UKU << " = bucket " << idx
         << ", urutan ke-" << pos << " di chain" << endl;
    warna(7);
}
 
void fitur2_Hash(const HashPaket& tab) {
    while (true) {
        judul("Cari paket by ID", "hash table");
        opsi('1', "Cari berdasarkan ID / nomor resi");
        opsi('2', "Lihat struktur hash table");
        opsi('0', "Kembali");
        cout << endl << "> ";
 
        char pil = getch();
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
                const paket* has = tab.cari(id, idx, pos);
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
        getch();
    }
}

void loading() {
    system("cls");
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
    cout << "  " << left << setw(6) << "ID" << setw(30) << "BARANG"
         << setw(13) << "KATEGORI" << right << setw(12) << "BIAYA" << endl;
    warna(8);
    cout << "  " << string(61, '-') << endl;
 
    for (const auto& pak : lis) {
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
    cout << right << setw(61 - 6 - to_string(lis.size()).length()) << rupiah(tot) << endl;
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
 
int partition(vector<paket>& daf, int low, int hig, int mod) {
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
 
void quickSort(vector<paket>& daf, int low, int hig, int mod) {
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
 
        char pil = getch();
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
        getch();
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
 
        char pil = getch();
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
                while (kir >= 0 && kapitil(daf[kir].bar).substr(0, car.length()) == car) {
                    kir--;
                }
                int kan = kir + 1;
                while (kan < daf.size() && kapitil(daf[kan].bar).substr(0, car.length()) == car) {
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
                while (kan < daf.size() && kapitil(daf[kan].kat) == car) {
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
 
            for (int i = pos; i < daf.size() && daf[i].bia <= ata; i++) {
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
        getch();
    }
}
 
void fiturKosong(string jud) {
    judul(jud, "belum tersedia");
    warna(8);
    cout << "tekan tombol apa saja...";
    warna(7);
    getch();
}
 
int main() {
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
 
        char pil = getch();
 
        if (pil == '1') fitur1_Sorting(daf);
        else if (pil == '2') fitur2_Hash(tab);
        else if (pil == '3') fitur3_Searching(daf);
        else if (pil == '4') fiturKosong("Manifest & riwayat transaksi");
        else if (pil == '5') fiturKosong("Penelusuran cabang");
        else if (pil == '6') fiturKosong("Rute terpendek & ongkos kirim");
        else if (pil == '7') fiturKosong("Jalur distribusi utama");
        else if (pil == '0') {
            system("cls");
            cout << "Terima kasih!" << endl;
            break;
        }
    }
}