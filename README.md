<div align="center">

# NETFLIX STREAMING SIMULATOR
### Tugas Responsi — Konsep Pemrograman (Bahasa C)
**Kelompok 2**

</div>

---

## Anggota Kelompok & Pembagian Tugas

| No | Nama Lengkap | NIM | Pembagian Tugas |
| :---: | :--- | :---: | :--- |
| 1 | **Aditia Nirwana Putra** | `21114022610001` | Laporan Praktikum (Laprak), Rancang Kode |
| 2 | **Akhmad Nur Faozan** | `21114022610003` | Laporan Praktikum (Laprak), Rancang Kode |
| 3 | **Amanda Artha Mulia Anugrah** | `21114022610005` | Tulis Kode, Rancang Kode |
| 4 | **Riska Amelia Hapsari** | `21114022610045` | Tulis Kode, Rancang Kode |
| 5 | **Muhammad Al Fahri** | `21114022610029` | Ide Konsep, Rancang Kode, Dokumentasi |

---

## Daftar Isi
1. [Deskripsi Program](#deskripsi-program)
2. [Fitur Utama](#fitur-utama)
3. [Struktur File Proyek](#struktur-file-proyek)
4. [Arsitektur Modular Program](#arsitektur-modular-program)
5. [Penjelasan Lengkap Kodingan (`netflix_simulator.c`)](#penjelasan-lengkap-kodingan-netflix_simulatorc)
   - [Bagian 0: Header, Makro Lintas Platform & Konstanta](#bagian-0-header-makro-lintas-platform--konstanta)
   - [Bagian 1: Struktur Data (`struct` & Nested Struct)](#bagian-1-struktur-data-struct--nested-struct)
   - [Bagian 2: Data Memori Global & Status Pemutaran](#bagian-2-data-memori-global--status-pemutaran)
   - [Bagian 3: Fungsi Kontrol Terminal & Utility](#bagian-3-fungsi-kontrol-terminal--utility)
   - [Bagian 4: Manajemen Penyimpanan File (`File I/O`)](#bagian-4-manajemen-penyimpanan-file-file-io)
   - [Bagian 5: Header & Animasi Pemutaran Real-Time](#bagian-5-header--animasi-pemutaran-real-time)
   - [Bagian 6: Fitur Wajib (CRUD Katalog & Watchlist)](#bagian-6-fitur-wajib-crud-katalog--watchlist)
   - [Bagian 7: Fitur Tambahan (Riwayat, Pencarian, Rating)](#bagian-7-fitur-tambahan-riwayat-pencarian-rating)
   - [Bagian 8: Program Utama (`main`)](#bagian-8-program-utama-main)
6. [Ringkasan Output CLI Interaktif & Penelusuran Alur Program](#ringkasan-output-cli-interaktif--penelusuran-alur-program)
7. [Format Database File (`.txt`)](#format-database-file-txt)
8. [Cara Kompilasi & Menjalankan](#cara-kompilasi--menjalankan)

---

## Deskripsi Program
**Netflix Streaming Simulator** adalah aplikasi simulasi layanan *streaming* film berbasis konsol (*Command Line Interface*) yang dibangun menggunakan bahasa pemrograman C. Program ini mengimplementasikan konsep struktur data (`struct` & *nested struct*), array 1D dan 2D, manipulasi string, kontrol terminal Windows API, serta penyimpanan data permanen berbasis file teks (`File I/O`).

---

## Fitur Utama
* **Katalog Film:** Menampilkan daftar film lengkap beserta ID, judul, genre, durasi asli (menit), dan skor rating.
* **Tambah Film Baru:** Menambahkan film baru ke katalog dengan validasi input dan penyimpanan otomatis ke `videos.txt`.
* **Manajemen Watchlist:** Membuat daftar tontonan baru, menambahkan film ke dalam daftar (anti-duplikat), mengubah nama daftar, menghapus satu film dari daftar, hingga menghapus seluruh daftar.
* **Simulasi Pemutaran Interaktif:** Menampilkan animasi diagram batang (*bar equalizer*) dan *progress bar* durasi film lengkap dengan kontrol tombol langsung (`[P]` Pause/Resume, `[S]` Stop, `[B]` Kembali ke menu sambil tetap memutar di latar belakang).
* **Riwayat Tontonan:** Mencatat otomatis setiap film yang diputar dan menampilkannya dari urutan terbaru ke terlama.
* **Pencarian Film (*Case-Insensitive*):** Mencari film berdasarkan potongan kata pada judul maupun kategori tanpa membedakan huruf besar/kecil.
* **Sistem Rating Kumulatif:** Pengguna dapat memberi nilai `1.0 - 10.0` pada film yang pernah ditonton, dan skor rating diperbarui menggunakan rata-rata tertimbang.
* **Penyimpanan Persisten (`File I/O`):** Semua perubahan otomatis ditulis ke file teks lokal sehingga tetap tersimpan meski program ditutup.

---

## Struktur File Proyek

```text
simulasi netflix kelompok 2/
├── netflix_simulator.c     # Kode sumber utama aplikasi
├── netflix_simulator.exe   # File hasil kompilasi (Windows)
├── videos.txt              # Database katalog film (dibuat otomatis)
├── watchlists.txt          # Database daftar tontonan (dibuat otomatis)
├── riwayat.txt             # Database riwayat pemutaran (dibuat otomatis)
└── README.md               # Dokumentasi struktur & penjelasan kodingan
```

---

## Arsitektur Modular Program
Kode `netflix_simulator.c` disusun secara terstruktur menjadi **8 bagian utama** dari atas ke bawah agar setiap fungsi memiliki tanggung jawab yang jelas dan tidak memerlukan *function prototype* terpisah:

| Bagian | Nama Modul | Fungsi Utama |
| :---: | :--- | :--- |
| **0** | Header & Makro | Library standar C, deteksi OS Windows, konstanta kapasitas, warna, dan nama file. |
| **1** | Struktur Data | Definisi tipe data bentukan `Video` dan `Watchlist`. |
| **2** | Memori Global | Penyimpanan sementara di RAM dan variabel status pemutar media. |
| **3** | Terminal & Utility | Pewarnaan teks, posisi kursor, pembersihan buffer input, dan sinkronisasi data. |
| **4** | File I/O | Simpan (`fprintf`) dan muat (`fgets`, `sscanf`, `strtok`) data `.txt`. |
| **5** | Header & Player | Tampilan status `[NOW PLAYING]` dan animasi diagram batang interaktif. |
| **6** | Fitur Wajib | Menu 1–7: tampilkan katalog, tambah film, buat/isi/putar/hentikan/kelola watchlist. |
| **7** | Fitur Tambahan | Menu 8–10: riwayat tontonan, pencarian film, dan pemberian rating kumulatif. |
| **8** | Program Utama | Fungsi `main()` dengan perulangan menu `do-while` dan percabangan `switch-case`. |

---

## Penjelasan Lengkap Kodingan (`netflix_simulator.c`)

### Bagian 0: Header, Makro Lintas Platform & Konstanta
Program memanfaatkan preprocessor `#ifdef _WIN32` untuk mendeteksi apakah kode dikompilasi di Windows:

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
    #include <windows.h>
    #define TIDUR_MS(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define TIDUR_MS(ms) usleep((ms) * 1000)
#endif
```

* **Penjelasan Kodingan:**
  * `<stdio.h>` menangani `printf`, `scanf`, `fgets`, `fopen`, `fprintf`, dan `sscanf`.
  * `<string.h>` menyediakan `strlen`, `strcpy`, `strncpy`, `strstr`, dan `strtok`.
  * `<ctype.h>` menyediakan fungsi `tolower()` untuk pencarian huruf kecil.
  * Pada Windows, `<windows.h>` dipakai untuk mengatur warna teks konsol (`WARNA_MERAH = 12`, `WARNA_HIJAU = 10`, dll.), menggerakkan kursor, dan membaca penekanan tombol keyboard secara langsung.
  * Konstanta batas memori didefinisikan lewat makro `#define` (`MAX_VIDEO = 100`, `MAX_WATCHLIST = 20`, `MAX_KOLEKSI = 30`, `MAX_RIWAYAT = 100`) agar ukuran array konsisten di seluruh kode.

### Bagian 1: Struktur Data (`struct` & Nested Struct)
Entitas film dan daftar tontonan dimodelkan dengan dua struktur data:

```c
typedef struct {
    int id;
    char judul[100];
    char kategori[50];
    int durasi;          // durasi asli film dalam menit
    float rating;        // skala 1.0 - 10.0
    int jumlahRating;    // jumlah pemberi rating untuk rata-rata kumulatif
} Video;

typedef struct {
    char namaDaftar[50];
    Video koleksiVideo[MAX_KOLEKSI]; // Nested struct: array Video di dalam Watchlist
    int jumlahVideo;
} Watchlist;
```

* **Penjelasan Kodingan:**
  * `Video` menyimpan seluruh metadata satu judul film, termasuk `jumlahRating` yang diperlukan agar perhitungan rating baru tetap akurat secara proporsional.
  * `Watchlist` menggunakan konsep **nested struct**, yaitu menyimpan array `koleksiVideo[]` bertipe `Video` di dalam struktur `Watchlist`, lengkap dengan penghitung `jumlahVideo`.

### Bagian 2: Data Memori Global & Status Pemutaran
```c
Video katalogVideo[MAX_VIDEO];
int totalVideo = 0;

Watchlist daftarWatchlist[MAX_WATCHLIST];
int totalWatchlist = 0;

Video riwayatTontonan[MAX_RIWAYAT];
int totalRiwayat = 0;

Video videoSedangDiputar;
int statusMemutar = 0; // 0 = Berhenti, 1 = Sedang Diputar
```

* **Penjelasan Kodingan:**
  * Ketiga array global (`katalogVideo`, `daftarWatchlist`, `riwayatTontonan`) bertindak sebagai penyimpanan aktif di RAM selama aplikasi berjalan.
  * `statusMemutar` berfungsi sebagai *flag* boolean (`0` atau `1`) untuk memberi tahu fungsi `cetakHeader()` apakah harus menampilkan banner hijau `[NOW PLAYING]` di bagian atas layar.

### Bagian 3: Fungsi Kontrol Terminal & Utility
Bagian ini berisi fungsi-fungsi pembantu (*helper functions*) untuk antarmuka konsol dan keamanan input:

* **Manipulasi Konsol Windows (`aturWarna`, `aturPosisiKursor`, `bersihkanLayar`):**
  * `SetConsoleTextAttribute()` mengubah warna teks terminal tanpa karakter ANSI yang terkadang tidak terbaca di CMD lama.
  * `SetConsoleCursorPosition()` memindahkan kursor kembali ke titik `(0, 0)` saat animasi berjalan agar layar tidak berkedip (*flicker-free*).
  * `FillConsoleOutputCharacter()` membersihkan seluruh layar konsol dengan cepat.
* **Pembersihan Buffer Input (`bersihkanBuffer`, `bacaString`, `buangSisaTombolConsole`):**

```c
void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void bacaString(char *tujuan, int ukuran) {
    if (fgets(tujuan, ukuran, stdin) != NULL) {
        size_t len = strlen(tujuan);
        if (len > 0 && tujuan[len - 1] == '\n') {
            tujuan[len - 1] = '\0';
        }
    }
}
```

  * Dalam bahasa C, `scanf("%d", ...)` menyisakan karakter enter (`\n`) di *stdin*. Tanpa `bersihkanBuffer()`, pemanggilan `fgets()` berikutnya akan langsung terbaca kosong.
  * `bacaString()` memakai `fgets()` agar judul film berspasi (misalnya `"Spider-Man: Across the Spider-Verse"`) terbaca penuh, lalu menghapus `\n` di akhir string.
  * `FlushConsoleInputBuffer()` pada `buangSisaTombolConsole()` menghapus antrean tombol `P`/`S`/`B` setelah pemutaran video selesai agar huruf tersebut tidak bocor ke menu utama.
* **Pencarian Indeks & Sinkronisasi (`cariIndeksKatalog`, `keHurufKecil`, `sinkronkanDataVideo`):**
  * `cariIndeksKatalog(int id)` melakukan *linear search* untuk menemukan posisi indeks film di `katalogVideo[]`.
  * `sinkronkanDataVideo(Video vBaru)` menyalin pembaruan data film (ketika rating berubah) ke semua watchlist, riwayat tontonan, dan `videoSedangDiputar` agar data di seluruh tampilan selalu seragam.

### Bagian 4: Manajemen Penyimpanan File (`File I/O`)
Seluruh data disimpan secara permanen dalam file teks menggunakan pemisah karakter pipa (`|`):

* **Menulis Data ke File (`simpanSemuaVideo`, `simpanSemuaWatchlist`, `simpanSemuaRiwayat`):**

```c
fprintf(fp, "%d|%s|%s|%d|%.2f|%d\n",
        katalogVideo[i].id, katalogVideo[i].judul,
        katalogVideo[i].kategori, katalogVideo[i].durasi,
        katalogVideo[i].rating, katalogVideo[i].jumlahRating);
fflush(fp);
fclose(fp);
```

  * Mode `"w"` menulis ulang isi file dengan data terbaru dari memori. Pemanggilan `fflush(fp)` memaksa data langsung ditulis dari *buffer* ke penyimpanan fisik sebelum file ditutup.
* **Membaca Data dari File (`muatSemuaVideo`, `muatSemuaWatchlist`, `muatSemuaRiwayat`):**
  * `muatSemuaVideo()` membaca tiap baris dengan `fgets()`, lalu mem-parsing 6 kolom menggunakan `sscanf(baris, "%d|%99[^|]|%49[^|]|%d|%f|%d", ...)`. Simbol `%[^|]` berarti *"baca semua karakter termasuk spasi sampai bertemu tanda `|`"* .
  * `muatSemuaWatchlist()` menggunakan `strtok(baris, "|")` untuk mengambil nama watchlist, jumlah film, dan daftar ID film, lalu memecah daftar ID yang dipisah tanda koma (`,`) dengan `strtok(tIds, ",")` dan mencocokkannya ke katalog.
* **Inisialisasi Awal (`inisialisasiProgram`):**
  * Mengecek keberadaan `videos.txt` lewat `muatSemuaVideo()`. Jika file belum ada, program otomatis mengisi 6 film layar lebar bawaan dan 1 watchlist awal (`"Favorit Akhir Pekan"`), lalu menyimpannya ke file `.txt`.

### Bagian 5: Header & Animasi Pemutaran Real-Time
Fungsi `animasiPemutaranVideo(Video v)` menjalankan simulasi pemutar video interaktif di terminal:

```c
int polaBatang[4][10] = {
    {2, 5, 3, 4, 1, 5, 2, 4, 3, 2},
    {4, 2, 5, 2, 4, 3, 5, 1, 4, 3},
    {1, 4, 2, 5, 3, 2, 4, 5, 2, 4},
    {3, 1, 4, 3, 5, 4, 1, 3, 5, 2}
};
```

* **Penjelasan Kodingan:**
  * **Logging Riwayat Otomatis:** Begitu video diputar, data film langsung ditambahkan ke `riwayatTontonan[]` dan disimpan ke `riwayat.txt`.
  * **Render Diagram Batang (Array 2D):** Matriks `polaBatang[4][10]` menyimpan tinggi 10 kolom batang untuk 4 frame animasi. Perulangan bersarang mencetak simbol `||` dari baris atas (`5`) ke bawah (`1`) apabila `tinggi >= baris`.
  * **Progress Bar & Waktu Berjalan:** Menghitung persentase `(langkah * 100) / totalLangkah` dan menampilkan estimasi menit berjalan (`menitBerjalan`) dengan bar `#` dan `-`.
  * **Kontrol Keyboard Real-Time (`GetAsyncKeyState`):** Dalam setiap langkah animasi, program mengecek status tombol secara *non-blocking* sebanyak 5 kali jeda 50 ms:
    * `[P]`: Membalik status `dijeda = !dijeda` (dilengkapi variabel `tombolPTertahan` sebagai *debounce* agar satu kali tekan tidak terbaca berkali-kali).
    * `[S]`: Menghentikan video (`statusMemutar = 0`) dan keluar dari pemutar.
    * `[B]`: Keluar ke menu utama dengan tetap mempertahankan `statusMemutar = 1` sehingga pemutaran tetap aktif di header menu.

### Bagian 6: Fitur Wajib (CRUD Katalog & Watchlist)
* `tampilkanSemuaVideo()` (Menu 1): Mencetak seluruh isi `katalogVideo[]` dalam format kolom rapi menggunakan *format specifier* lebar tetap (`%-4d`, `%-36s`, `%-12s`).
* `tambahVideoBaru()` (Menu 2): Membuat ID otomatis (`id terakhir + 1`), memvalidasi agar `durasi > 0` dan `rating` berada pada rentang `1.0 - 10.0`, lalu langsung memanggil `simpanSemuaVideo()`.
* `buatWatchlistBaru()` (Menu 3): Menambahkan struktur `Watchlist` baru ke `daftarWatchlist[]` dengan `jumlahVideo = 0` dan menyimpannya ke `watchlists.txt`.
* `tambahVideoKeWatchlist()` (Menu 4): Menampilkan daftar watchlist dan katalog film, melakukan pengecekan perulangan agar ID film yang sama tidak masuk dua kali ke satu watchlist, lalu menyimpannya.
* `putarVideoDariWatchlist()` (Menu 5): Memilih watchlist dan nomor urut film di dalamnya untuk dikirim ke `animasiPemutaranVideo()`.
* `hentikanPemutaranVideo()` (Menu 6): Mengubah `statusMemutar` menjadi `0` jika ada film yang berjalan di latar belakang.
* `kelolaWatchlist()` (Menu 7): Menyediakan 3 aksi pengelolaan:
  * **Edit Nama Watchlist:** Menimpa `namaDaftar` dengan string baru.
  * **Hapus Satu Film:** Menggeser elemen array `koleksiVideo[i] = koleksiVideo[i + 1]` mulai dari indeks yang dihapus lalu mengurangi `jumlahVideo--`.
  * **Hapus Seluruh Watchlist:** Menggeser elemen array `daftarWatchlist[i] = daftarWatchlist[i + 1]` dan mengurangi `totalWatchlist--`.

### Bagian 7: Fitur Tambahan (Riwayat, Pencarian, Rating)
* `lihatRiwayatTontonan()` (Menu 8): Melakukan iterasi mundur dari `totalRiwayat - 1` menuju `0` agar tontonan paling baru tampil di urutan nomor 1.
* `cariVideo()` (Menu 9): Mengubah kata kunci input maupun `judul` dan `kategori` di katalog ke huruf kecil menggunakan `keHurufKecil()`, lalu mencari kecocokan substring dengan `strstr()`.
* `beriRatingVideo()` (Menu 10):
  * Memvalidasi apakah `idTarget` pernah ditonton dengan mencarinya di `riwayatTontonan[]`.
  * Menghitung rata-rata rating kumulatif baru:
    ```c
    float totalSkor = katalogVideo[idx].rating * katalogVideo[idx].jumlahRating;
    katalogVideo[idx].jumlahRating++;
    katalogVideo[idx].rating = (totalSkor + ratingBaru) / katalogVideo[idx].jumlahRating;
    ```
  * Memanggil `sinkronkanDataVideo()` dan `simpanSemuaVideo()` agar skor baru langsung tersimpan permanen.

### Bagian 8: Program Utama (`main`)
```c
int main() {
    int pilihan;
    inisialisasiProgram();

    do {
        buangSisaTombolConsole();
        cetakHeader("MENU UTAMA");
        // ... tampilan menu 0-10 ...
        switch (pilihan) {
            case 1: tampilkanSemuaVideo(); break;
            // ... case 2 sampai 10 ...
            case 0:
                simpanSemuaVideo();
                simpanSemuaWatchlist();
                simpanSemuaRiwayat();
                break;
        }
    } while (pilihan != 0);

    return 0;
}
```

* **Penjelasan Kodingan:**
  * `inisialisasiProgram()` dijalankan satu kali di awal untuk memuat seluruh database `.txt`.
  * Perulangan `do-while` menjaga program tetap berjalan sampai pengguna memilih angka `0`.
  * Jika pengguna memasukkan huruf pada input angka pilihan, `scanf("%d", &pilihan) != 1` akan menangkap kesalahan tersebut, membersihkan buffer input, dan mengulang menu tanpa membuat program *infinite loop*.
  * Saat memilih `0`, program melakukan penyimpanan akhir untuk ketiga file `.txt` sebelum keluar.

---

## Ringkasan Output CLI Interaktif & Penelusuran Alur Program

Saat menjalankan program (`.\netflix_simulator.exe`), CLI menampilkan panel berbingkai rapi dari **Menu Utama** hingga simulasi pemutar media dan pembaruan rating:

```text
 ┌────────────────────────────────────────────────────────────────────────────┐
 │               N E T F L I X   S T R E A M I N G   S I M U L A T O R          │
 │                 Sistem Manajemen Katalog, Watchlist & Player               │
 ├────────────────────────────────────────────────────────────────────────────┤
 │ [NOW PLAYING] Inception                 | Sci-Fi     | 148 mnt | 8.8/10    │
 └────────────────────────────────────────────────────────────────────────────┘

 [MODUL 1] Katalog Film       -> Muat videos.txt & cetak tabel seluruh film
 [MODUL 2] Tambah Film Baru   -> Validasi durasi & rating -> simpan ke videos.txt
 [MODUL 3] Manajemen List     -> Buat/edit/hapus Watchlist -> simpan ke watchlists.txt
 [MODUL 4] Streaming Player   -> Equalizer 2D + kontrol [P] Pause, [S] Stop, [B] Menu
 [MODUL 5] Riwayat & Rating   -> Log riwayat.txt + hitung rata-rata kumulatif baru

 ┌─ [MENU UTAMA] NAVIGASI FITUR APLIKASI ──────────────────── [Status: Aktif] ┐
 │  Menu Utama Aplikasi                                                       │
 │  [1] Tampilkan Semua Film (Katalog)      [6] Hentikan Pemutaran Film       │
 │  [2] Tambah Film Baru ke Katalog         [7] Kelola Watchlist (Edit/Hapus) │
 │  [3] Buat Watchlist Baru                 [8] Lihat Riwayat Tontonan        │
 │  [4] Tambahkan Film ke Watchlist         [9] Cari Film (Judul / Kategori)  │
 │  [5] Putar Film dari Watchlist (Animasi)[10] Beri Rating Film Ditonton     │
 │  [0] Simpan & Keluar dari Aplikasi                                         │
 │                                                                            │
 │  Tabel Katalog Film Tersedia (videos.txt)                                  │
 │  ┌──────┬────────────────────────────────────┬──────────────┬──────────┬─────────┐
 │  │  ID  │            Judul Film              │   Kategori   │  Durasi  │ Rating  │
 │  ├──────┼────────────────────────────────────┼──────────────┼──────────┼─────────┤
 │  │ 1    │ Inception                          │ Sci-Fi       │  148 mnt │  8.8/10 │
 │  │ 2    │ Interstellar                       │ Sci-Fi       │  169 mnt │  9.2/10 │
 │  │ 3    │ The Dark Knight                    │ Action       │  152 mnt │  9.0/10 │
 │  │ 4    │ Parasite                           │ Drama        │  132 mnt │  8.5/10 │
 │  │ 5    │ Spider-Man: Across the Spider-Vers │ Animation    │  140 mnt │  8.9/10 │
 │  │ 6    │ Avengers: Doomsday                 │ Sci-Fi       │  150 mnt │  9.0/10 │
 │  └──────┴────────────────────────────────────┴──────────────┴──────────┴─────────┘
 │                                                                            │
 │  Simulasi Pemutar Media Interaktif (Menu 5 - Watchlist: Favorit Akhir Pekan)
 │  ┌────────────────────────────────────────────────────────────────────────┐
 │  │ NETFLIX STREAMING PLAYER - STATUS: [PLAYING]                           │
 │  │ Judul: Inception | Kategori: Sci-Fi | Durasi: 148 mnt | Rating: 8.8/10 │
 │  │                             ||       ||       ||                       │
 │  │                     ||      ||    || ||    || ||    ||                 │
 │  │                  || || ||   || || || || || || || || ||                 │
 │  │                  || || || || || || || || || || || || ||                 │
 │  │                  -- -- -- -- -- -- -- -- -- --                         │
 │  │ 074:00 [#####################---------------------] 148:00 ( 50%)      │
 │  │ Kontrol: [P] Pause/Resume  |  [S] Stop  |  [B] Kembali ke Menu Utama   │
 │  └────────────────────────────────────────────────────────────────────────┘
 └────────────────────────────────────────────────────────────────────────────┘
```

---

## Format Database File (`.txt`)

* **`videos.txt`** — Format: `ID|Judul|Kategori|Durasi|Rating|JumlahRating`
  ```text
  1|Inception|Sci-Fi|148|8.80|14
  2|Interstellar|Sci-Fi|169|9.20|15
  ```
* **`watchlists.txt`** — Format: `NamaWatchlist|JumlahVideo|ID1,ID2,...`
  ```text
  Favorit Akhir Pekan|2|1,2
  ```
* **`riwayat.txt`** — Format: `ID|Judul|Kategori|Durasi`
  ```text
  1|Inception|Sci-Fi|148
  6|Avengers: Doomsday|Sci-Fi|150
  ```

---

## Cara Kompilasi & Menjalankan

1. Buka terminal PowerShell di folder tempat file `netflix_simulator.c` berada.
2. Kompilasi kode sumber menggunakan compiler **GCC**:
   ```powershell
   gcc netflix_simulator.c -o netflix_simulator.exe
   ```
3. Jalankan program:
   ```powershell
   .\netflix_simulator.exe
   ```
