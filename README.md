<img width="1920" height="1080" alt="Blue and White Gradient Modern Marketing Agency Profile Presentation" src="https://github.com/user-attachments/assets/f10c429b-87a4-41dd-9541-2fd883c9ddc7" />

FastTrack Logistics adalah aplikasi berbasis terminal yang dirancang untuk membantu admin gudang dalam mengelola operasional ekspedisi harian secara efisien. Aplikasi ini mencakup pengelolaan daftar paket, pelacakan status pengiriman, perencanaan rute kurir, hingga perancangan jaringan distribusi antarkota.

## Fitur - fitur

1. **Sorting by Quick Sort**
   Mengurutkan data paket yang masuk ke gudang berdasarkan kriteria tertentu
   agar data tersusun rapi dan siap diproses.

   Data dummy yang diberikan tergolong sedikit, tetapi kenyataan di ekspedisi pasti menggunakan banyak data. Jadi, kami memutuskan menggunakan Quick sort.

   Quick Sort dipilih karena memiliki kompleksitas waktu rata-rata yang sangat cepat untuk mengurutkan data berskala besar,
   serta bekerja dengan tidak membutuhkan alokasi memori tambahan yang besar sehingga aplikasi terminal tetap ringan dan responsif.

2. TBA

3. **Searching by Binary Search**
   Melacak dan menemukan informasi spesifik suatu paket di dalam sistem secara
   cepat seperti mencari nama, kategori, dan lainnya.

   Sama seperti alasan nomer satu karena skala yang besar kami memiliki algoritma yang bisa menjangkau dengan baik.

   Binary Search dapat mencari data secara instan walau harus terurut datanya terlebih dahulu.
   Algoritma ini membagi ruang pencarian menjadi dua bagian secara berulang, jauh lebih efisien dibandingkan pencarian berurutan satu per satu (Linear Search yang memakan waktu).
   Juga stepnya lebih sedikiti sehingga memori lebih efisien.

4. **Manajemen Daftar Pengiriman & Riwayat Transaksi (Array & Hash)**
   Pengguna dapat memilih paket untuk dimasukkan ke daftar muatan kurir (manifest), menghapus paket dari muatan, memproses pengiriman, serta melihat detail riwayat pengiriman berdasarkan ID Transaksi.

   Fitur ini menggunakan dua struktur data berbeda sesuai karakteristik operasinya:

   - **Array (`vector<paket>`) untuk Manifest.**
     Manifest adalah daftar muatan yang akan dibawa kurir. Jumlah paket dalam satu muatan relatif kecil dan operasi utamanya adalah append (tambah), traversal untuk ditampilkan, serta hapus berdasarkan ID.
     Array/vector sangat cocok karena `push_back` memiliki kompleksitas O(1) amortized, akses elemen bersifat sekuensial sehingga cache-friendly saat ditampilkan, dan tidak membutuhkan struktur tambahan atau key unik. Penghapusan via `vector::erase` berkompleksitas O(n), tetapi wajar karena n (jumlah paket dalam satu muatan) kecil.

   - **Hash Table (`unordered_map<string, transaksi>`) untuk Riwayat.**
     Riwayat transaksi perlu dicari berdasarkan ID Transaksi (misalnya `"TRX-0001"`) secara cepat. Hash table memberikan kompleksitas rata-rata O(1) untuk operasi `insert`, `find`, dan `lookup`.
     Hash table dipilih karena ID transaksi unik dan tidak berurutan secara natural (transaksi diproses kapan saja), sehingga struktur terurut seperti `std::map` (O(log n)) atau `vector` (O(n) untuk lookup) tidak memberi keuntungan. Untuk fitur "Detail transaksi by ID", lookup O(1) langsung menuju transaksi yang diminta tanpa perlu iterasi.
     Penyimpanan snapshot transaksi (`vector<paket>` di dalam struct `transaksi`) menjamin riwayat tetap utuh walaupun manifest sudah di-`clear()` setelah diproses.

   Kombinasi keduanya menunjukkan pemahaman bahwa struktur data harus dipilih sesuai karakteristik operasi: array untuk data linear berukuran kecil yang sering di-traverse, dan hash untuk lookup unik yang membutuhkan kecepatan maksimal.

5. TBA

6. TBA

7. TBA

Link Youtube : TBA
