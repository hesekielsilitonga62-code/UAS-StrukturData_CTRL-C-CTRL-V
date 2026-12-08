<img width="1920" height="1080" alt="Blue and White Gradient Modern Marketing Agency Profile Presentation" src="https://github.com/user-attachments/assets/f10c429b-87a4-41dd-9541-2fd883c9ddc7" />

Nama Kelompok: CTRL+C, CTRL+V                 

Anggota: 
1. Khalis Tofari (251401036)
2. Syahsabilli Fithra Nasution (251401051)
3. Willyam Nicholas Siahaan (251401057)
4. Hesekiel Silitonga (251401072)
5. Christian Isaac Wong (251401075)

Deskripsi Program:

FastTrack Logistics adalah aplikasi berbasis terminal yang dirancang untuk membantu admin gudang dalam mengelola operasional ekspedisi harian secara efisien. Aplikasi ini mencakup pengelolaan daftar paket, pelacakan status pengiriman, perencanaan rute kurir, hingga perancangan jaringan distribusi antarkota.

## Fitur - fitur

1. **Sorting by Quick Sort**
   Mengurutkan data paket yang masuk ke gudang berdasarkan kriteria tertentu
   agar data tersusun rapi dan siap diproses.

   Data dummy yang diberikan tergolong sedikit, tetapi kenyataan di ekspedisi pasti menggunakan banyak data. Jadi, kami memutuskan menggunakan Quick sort.

   Quick Sort dipilih karena memiliki kompleksitas waktu rata-rata yang sangat cepat untuk mengurutkan data berskala besar,
   serta bekerja dengan tidak membutuhkan alokasi memori tambahan yang besar sehingga aplikasi terminal tetap ringan dan responsif.

2. Pencarian by ID dengan Hash Table 
   Mencari detail suatu paket di dalam sistem secara cepat hanya dengan memasukkan ID atau nomor resinya, seperti nama barang, kategori, dan biaya pengiriman.

   Hash Table dapat mencari data secara instan tanpa harus terurut datanya terlebih dahulu. Struktur ini mengubah ID langsung menjadi nomor bucket lewat fungsi hash, jauh       lebih efisien dibandingkan pencarian berurutan satu per satu (Linear Search yang memakan waktu). Juga stepnya lebih sedikit, rata-rata hanya satu langkah (O(1)), sehingga    pencarian tetap cepat meskipun datanya bertambah banyak. Jika terjadi collision, data disimpan berurutan dalam satu bucket dengan metode separate chaining (linked list).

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

5. **Simulasi Penelusuran Jaringan Cabang (Traversal Graf: BFS & DFS)**
   Menampilkan urutan kunjungan ke seluruh cabang/kota yang terhubung (`Titik 0` sampai `Titik 9`) mulai dari `Titik 0 (Gudang Pusat)` menggunakan dua metode penelusuran graf, serta menyediakan tampilan peta koneksi antar cabang.

   Jaringan cabang direpresentasikan menggunakan **Adjacency List (`vector<vector<Edge>>`)** yang diurutkan menaik berdasarkan ID titik tujuan.

   - **Breadth-First Search (BFS)** menggunakan struktur data **Queue (`std::queue`)** untuk mengunjungi cabang berdasarkan jangkauan terdekat per tahap (*level-by-level*), sehingga cocok untuk memetakan cabang berdasarkan jarak lompatan (*hop*) dari Gudang Pusat (`0 -> 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9`).
   - **Depth-First Search (DFS)** menggunakan pendekatan **rekursif** untuk menelusuri satu jalur hingga cabang terdalam sebelum melakukan *backtrack* (`0 -> 1 -> 4 -> 7 -> 5 -> 3 -> 2 -> 6 -> 9 -> 8`).

6. **Hitung Rute Terpendek & Ongkos Kirim (Shortest Path: Dijkstra)**
   Menghitung jalur dengan total jarak terpendek beserta total biaya pengiriman (tarif **Rp 4.000/km**) dari `Titik 0 (Gudang Pusat)` menuju kota tujuan (`Titik 1` sampai `Titik 9`) yang dipilih pengguna, maupun menampilkan tabel rute terpendek ke seluruh kota sekaligus.

   Fitur ini menggunakan **Algoritma Dijkstra** dengan **Min-Heap Priority Queue (`priority_queue` dengan `greater`)** karena seluruh bobot jarak antar kota bernilai non-negatif. Dengan min-heap, pengambilan titik dengan jarak akumulasi terkecil berjalan dalam **O((V + E) log V)**—jauh lebih efisien dibanding memeriksa semua kemungkinan jalur secara *brute force*.

7. TBA

Link Youtube : TBA
